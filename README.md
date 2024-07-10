# SequoiaDB DDS README

Welcome to SequoiaDB DDS!

## Components

  - `mongod` - The database server.
  - `mongos` - Sharding router.
  - `mongo`  - The database shell (uses interactive javascript).

## Building

  编译示例:

  ```bash
    python3 build.py install-devcore compiledb -j 20
  ```

  参数说明
  | Parameter | Description |
  | --------- | :---------: |
  | install-devcore | 仅编译mongod/mongos/mongo |
  | compiledb | 生成compile_commands.json供vscode clangd使用 |
  | -j | 线程数，不能超过CPU核数 |
  | DDS_VERSION=x.y.z[-extra] | 手动指定DDS版本号 |

  More Details see [Building](docs/building.md).

## DDS version
  DDS版本号即为`git describe --abbrev=7`所输出的内容，其原理是找到距离当前提交最近的tag，确保拉取远程仓库的tags请使用命令:

  ```bash
    git fetch --tags
  ```

  也可在编译参数中指定`DDS_VERSION=x.y.z[-extra]`来手动指定DDS版本号

## Running

  For command line options invoke:

  ```bash
  $ ./mongod --help
  ```

  To run a single server database:

  ```bash
    $ sudo mkdir -p /data/db
    $ ./mongod
    $
    $ # The mongo javascript shell connects to localhost and test database by default:
    $ ./mongo
    > help
  ```

## Drivers

  Client drivers for most programming languages are available at
  https://docs.mongodb.com/manual/applications/drivers/. Use the shell
  (`mongo`) for administrative tasks.

## Bug Reports

  See https://github.com/mongodb/mongo/wiki/Submit-Bug-Reports.

## Packaging

  Packages are created dynamically by the [buildscripts/packager.py](buildscripts/packager.py) script.
  This will generate RPM and Debian packages.

## Documentation

  https://docs.mongodb.com/manual/


## LICENSE

  SequoiaDB DDS is free and the source is available. Versions released prior to
  October 16, 2018 are published under the AGPL. All versions released after
  October 16, 2018, including patch fixes for prior versions, are published
  under the [Server Side Public License (SSPL) v1](LICENSE-Community.txt).
  See individual files for details which will specify the license applicable
  to each file. Files subject to the SSPL will be noted in their headers.

