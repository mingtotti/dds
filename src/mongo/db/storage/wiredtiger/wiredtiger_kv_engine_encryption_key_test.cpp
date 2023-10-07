/*======
This file is part of Percona Server for MongoDB.

Copyright (C) 2022-present Percona and/or its affiliates. All rights reserved.

    This program is free software: you can redistribute it and/or modify
    it under the terms of the Server Side Public License, version 1,
    as published by MongoDB, Inc.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    Server Side Public License for more details.

    You should have received a copy of the Server Side Public License
    along with this program. If not, see
    <http://www.mongodb.com/licensing/server-side-public-license>.

    As a special exception, the copyright holders give permission to link the
    code of portions of this program with the OpenSSL library under certain
    conditions as described in each individual source file and distribute
    linked combinations including the program with the OpenSSL library. You
    must comply with the Server Side Public License in all respects for
    all of the code used other than as permitted herein. If you modify file(s)
    with this exception, you may extend this exception to your version of the
    file(s), but you are not obligated to do so. If you do not wish to do so,
    delete this exception statement from your version. If you delete this
    exception statement from all source files in the program, then also delete
    it in the license file.
======= */

#include <string.h>    // for `::strerror`
#include <sys/stat.h>  // for `::chmod`

#include <cstdint>
#include <fstream>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "mongo/base/string_data.h"
#include "mongo/db/encryption/encryption_options.h"
#include "mongo/db/encryption/error.h"
#include "mongo/db/encryption/key.h"
#include "mongo/db/encryption/key_id.h"
#include "mongo/db/encryption/key_operations.h"
#include "mongo/db/encryption/master_key_provider.h"
#include "mongo/db/service_context_test_fixture.h"
#include "mongo/db/storage/master_key_rotation_completed.h"
#include "mongo/db/storage/wiredtiger/wiredtiger_kv_engine.h"
#include "mongo/logv2/log_component.h"
#include "mongo/unittest/temp_dir.h"
#include "mongo/unittest/unittest.h"
#include "mongo/util/assert_util_core.h"
#include "mongo/util/clock_source_mock.h"

namespace mongo {
namespace encryption {
std::ostream& operator<<(std::ostream& os, const Key& key) {
    os << key.base64();
    return os;
}
}  // namespace encryption
namespace {
using namespace encryption;

EncryptionGlobalParams encryptionParamsKeyFile(const std::string& keyFilePath) {
    EncryptionGlobalParams params;
    params.enableEncryption = true;
    params.encryptionKeyFile = keyFilePath;
    return params;
}

EncryptionGlobalParams encryptionParamsKeyFile(const KeyFilePath& keyFilePath) {
    return encryptionParamsKeyFile(keyFilePath.toString());
}

std::unique_ptr<WiredTigerKVEngine> createWiredTigerKVEngine(
    const std::string& dbpath,
    ClockSource* cs,
    const MasterKeyProviderFactory& keyProviderFactory) {
    auto engine = std::make_unique<WiredTigerKVEngine>("wiredTiger",
                                                       dbpath,
                                                       cs,
                                                       "log=(file_max=1m,prealloc=false)",
                                                       1,
                                                       1,
                                                       true,
                                                       false,
                                                       false,
                                                       false,
                                                       keyProviderFactory);
    engine->notifyStartupComplete();
    return engine;
}

class FakeVaultServer {
public:
    std::pair<std::string, std::uint64_t> readRawKey(const VaultSecretId& id) const noexcept {
        auto engine = _keys.find(id.path());
        if (engine == _keys.end() || engine->second.empty() ||
            engine->second.size() < id.version()) {
            return {std::string(), 0};
        }
        if (id.version() == 0) {
            return {*engine->second.rbegin(), engine->second.size()};
        }
        return {engine->second.at(id.version() - 1), id.version()};
    }

    std::optional<Key> readKey(const VaultSecretId& id) const noexcept {
        auto [encryptedKey, version] = readRawKey(id);
        return encryptedKey.empty() ? std::nullopt : std::optional<Key>(Key(encryptedKey));
    }

    VaultSecretId saveKey(const std::string& path, const Key& key) {
        auto& v = _keys[path];
        v.push_back(key.base64());
        return VaultSecretId(path, v.size());
    }

    void clear() noexcept {
        _keys.clear();
    }

private:
    std::map<std::string, std::vector<std::string>> _keys;
};

class FakeReadVaultSecret : public ReadVaultSecret {
public:
    explicit FakeReadVaultSecret(FakeVaultServer& server, const VaultSecretId& id)
        : ReadVaultSecret(id), _server(server) {}


    std::pair<std::string, std::uint64_t> _read(const VaultSecretId& id) const override {
        return _server.readRawKey(id);
    }

private:
    FakeVaultServer& _server;
};

class FakeSaveVaultSecret : public SaveVaultSecret {
public:
    explicit FakeSaveVaultSecret(FakeVaultServer& server, const std::string& secretPath)
        : SaveVaultSecret(secretPath), _server(server) {}

    std::unique_ptr<KeyId> operator()(const Key& key) const override {
        return std::make_unique<VaultSecretId>(_server.saveKey(secretPath(), key));
    }

private:
    FakeVaultServer& _server;
};

class FakeVaultSecretOperationFactory : public VaultSecretOperationFactory {
public:
    FakeVaultSecretOperationFactory(FakeVaultServer& server,
                                    bool rotateMasterKey,
                                    const std::string& providedSecretPath,
                                    const std::optional<std::uint64_t>& providedSecretVersion)
        : VaultSecretOperationFactory(rotateMasterKey, providedSecretPath, providedSecretVersion),
          _server(server) {}

private:
    std::unique_ptr<ReadKey> _doCreateRead(const VaultSecretId& id) const override {
        return std::make_unique<FakeReadVaultSecret>(_server, id);
    }

    std::unique_ptr<SaveKey> _doCreateSave(const std::string& secretPath) const override {
        return std::make_unique<FakeSaveVaultSecret>(_server, secretPath);
    }

    FakeVaultServer& _server;
};

class FakeKmipServer {
public:
    std::optional<Key> readKey(const KmipKeyId& id) const {
        std::size_t i = std::stoull(id.toString());
        invariant(i > 0);
        return _keys.at(i - 1);
    }

    KmipKeyId saveKey(const Key& key) {
        _keys.push_back(key);
        return KmipKeyId(std::to_string(_keys.size()));
    }

    void clear() noexcept {
        _keys.clear();
    }

private:
    std::vector<Key> _keys;
};

class FakeReadKmipKey : public ReadKmipKey {
public:
    FakeReadKmipKey(FakeKmipServer& server, const KmipKeyId& id)
        : ReadKmipKey(id), _server(server) {}

    std::optional<KeyKeyIdPair> operator()() const override {
        if (auto key = _server.readKey(kmipKeyId()); key) {
            return KeyKeyIdPair{*key, kmipKeyId().clone()};
        }
        return std::nullopt;
    }

private:
    FakeKmipServer& _server;
};

class FakeSaveKmipKey : public SaveKmipKey {
public:
    FakeSaveKmipKey(FakeKmipServer& server) : _server(server) {}

    std::unique_ptr<KeyId> operator()(const Key& key) const override {
        return std::make_unique<KmipKeyId>(_server.saveKey(key));
    }

private:
    FakeKmipServer& _server;
};

class FakeKmipKeyOperationFactory : public KmipKeyOperationFactory {
public:
    FakeKmipKeyOperationFactory(FakeKmipServer& server,
                                bool rotateMasterKey,
                                const std::string& providedKeyId)
        : KmipKeyOperationFactory(rotateMasterKey, providedKeyId), _server(server) {}

private:
    std::unique_ptr<ReadKey> _doCreateRead(const KmipKeyId& id) const override {
        return std::make_unique<FakeReadKmipKey>(_server, id);
    }
    std::unique_ptr<SaveKey> _doCreateSave() const override {
        return std::make_unique<FakeSaveKmipKey>(_server);
    }

    FakeKmipServer& _server;
};

class FakeMasterKeyProviderFactory {
public:
    FakeMasterKeyProviderFactory(FakeVaultServer& vaultServer, FakeKmipServer& kmipServer)
        : _vaultServer(vaultServer), _kmipServer(kmipServer) {}

    std::unique_ptr<MasterKeyProvider> operator()(const EncryptionGlobalParams& params,
                                                  const logv2::LogComponent logComponent) {
        return std::make_unique<MasterKeyProvider>(
            createFakeKeyOperationFactory(_vaultServer, _kmipServer, params),
            WtKeyIds::instance(),
            logComponent);
    }

private:
    static std::unique_ptr<KeyOperationFactory> createFakeKeyOperationFactory(
        FakeVaultServer& vaultServer,
        FakeKmipServer& kmipServer,
        const EncryptionGlobalParams& params) {
        if (!params.encryptionKeyFile.empty()) {
            return std::make_unique<KeyFileOperationFactory>(params.encryptionKeyFile);
        }
        invariant(false && "Should not reach this point");
        return nullptr;
    }

    FakeVaultServer& _vaultServer;
    FakeKmipServer& _kmipServer;
};


std::string toJsonText(const KeyId& id) {
    BSONObjBuilder b;
    id.serialize(&b);
    return b.obj().jsonString();
}

class WiredTigerKVEngineEncryptionKeyTest : public ServiceContextTest {
public:
    void setUp() override {
        _tempDir = std::make_unique<unittest::TempDir>("wt_kv_key");

        _key = std::make_unique<Key>();
        _keyFilePath = std::make_unique<KeyFilePath>(_createKeyFile("key.txt", *_key));

        _vaultServer.saveKey("charlie/delta", Key());
        _vaultServer.saveKey("charlie/delta", Key());

        _kmipServer.saveKey(Key());
        _kmipServer.saveKey(Key());

        _clockSource = std::make_unique<ClockSourceMock>();

        _setUpPreconfiguredEngine();
    }

    void tearDown() override {
        _engine.reset();
        _clockSource.reset();
        _kmipServer.clear();
        _vaultServer.clear();
        _keyFilePath.reset();
        _key.reset();
        _tempDir.reset();

        WtKeyIds::instance().configured.reset();
        WtKeyIds::instance().decryption.reset();
        WtKeyIds::instance().futureConfigured.reset();

        encryptionGlobalParams = EncryptionGlobalParams();
    }

protected:
    virtual void _setUpPreconfiguredEngine() {
        _setUpEncryptionParams();
        _engine = _createWiredTigerKVEngine();
        WtKeyIds::instance().configured = std::move(WtKeyIds::instance().futureConfigured);
        _engine.reset();
    }

    virtual void _setUpEncryptionParams() {
        encryptionGlobalParams = EncryptionGlobalParams();
    }

    std::unique_ptr<WiredTigerKVEngine> _createWiredTigerKVEngine() {
        return createWiredTigerKVEngine(_tempDir->path(),
                                        _clockSource.get(),
                                        FakeMasterKeyProviderFactory(_vaultServer, _kmipServer));
    }

    std::string _createKeyFile(const std::string& path, const Key& key) {
        std::string fullpath = _tempDir->path() + "/" + path;
        std::ofstream f(fullpath);
        if (f) {
            f << key.base64();
        } else {
            FAIL("Can't create the encryption key file");
        }
        f.close();
        if (::chmod(fullpath.c_str(), S_IRUSR | S_IWUSR) != 0) {
            std::string msg = "Can't set permissions on the encryption key file: ";
            msg.append(::strerror(errno));
            FAIL(msg);
        }
        return fullpath;
    }

    std::unique_ptr<unittest::TempDir> _tempDir;
    std::unique_ptr<Key> _key;
    std::unique_ptr<KeyFilePath> _keyFilePath;
    FakeVaultServer _vaultServer;
    FakeKmipServer _kmipServer;
    std::unique_ptr<ClockSource> _clockSource;
    std::unique_ptr<WiredTigerKVEngine> _engine;
};

#define ASSERT_CREATE_ENGINE_THROWS_WHAT(EXPECTED_WHAT) \
    ASSERT_THROWS_WHAT(_createWiredTigerKVEngine(), encryption::Error, EXPECTED_WHAT)

#define ASSERT_CREATE_ENGINE_THROWS_REASON_CONTAINS(EXPECTED_REASON)                     \
    ASSERT_THROWS_WITH_CHECK(                                                            \
        _createWiredTigerKVEngine(), encryption::Error, [](const encryption::Error& e) { \
            ASSERT_STRING_CONTAINS(e.toBSON()["reason"]["reason"].valueStringData(),     \
                                   EXPECTED_REASON);                                     \
        });

#define ASSERT_CREATE_ENGINE_THROWS_REASON_REGEX(EXPECTED_REASON)                        \
    ASSERT_THROWS_WITH_CHECK(                                                            \
        _createWiredTigerKVEngine(), encryption::Error, [](const encryption::Error& e) { \
            ASSERT_STRING_SEARCH_REGEX(e.toBSON()["reason"]["reason"].valueStringData(), \
                                       EXPECTED_REASON);                                 \
        });

class WiredTigerKVEngineEncryptionKeyNewEngineTest : public WiredTigerKVEngineEncryptionKeyTest {
protected:
    void _setUpPreconfiguredEngine() override {}
};

TEST_F(WiredTigerKVEngineEncryptionKeyNewEngineTest, KeyFileIsUsedIfItIsInParams) {
    encryptionGlobalParams = encryptionParamsKeyFile(*_keyFilePath);
    _engine = _createWiredTigerKVEngine();

    ASSERT_EQ(_engine->getEncryptionKeyDB()->masterKey(), *_key);
    ASSERT_FALSE(WtKeyIds::instance().futureConfigured);
}

class WiredTigerKVEngineEncryptionKeyFileTest : public WiredTigerKVEngineEncryptionKeyTest {
protected:
    void _setUpEncryptionParams() override {
        encryptionGlobalParams = encryptionParamsKeyFile(*_keyFilePath);
    }
};

TEST_F(WiredTigerKVEngineEncryptionKeyFileTest, SameKeyFileIsOk) {
    encryptionGlobalParams = encryptionParamsKeyFile(*_keyFilePath);
    _engine = _createWiredTigerKVEngine();
    ASSERT_EQ(_engine->getEncryptionKeyDB()->masterKey(), *_key);
    ASSERT_EQ(toJsonText(*WtKeyIds::instance().decryption), toJsonText(*_keyFilePath));
}

TEST_F(WiredTigerKVEngineEncryptionKeyFileTest, SameKeyInAnotherFileIsOk) {
    KeyFilePath anotherKeyFilePath(_createKeyFile("another_key", *_key));
    encryptionGlobalParams = encryptionParamsKeyFile(anotherKeyFilePath);
    _engine = _createWiredTigerKVEngine();
    ASSERT_EQ(_engine->getEncryptionKeyDB()->masterKey(), *_key);
    ASSERT_EQ(toJsonText(*WtKeyIds::instance().decryption), toJsonText(anotherKeyFilePath));
}

#undef ASSERT_CREATE_ENGINE_THROWS_WHAT
#undef ASSERT_CREATE_ENGINE_THROWS_REASON_CONTAINS
#undef ASSERT_CREATE_ENGINE_THROWS_REASON_REGEX

}  // namespace
}  // namespace mongo
