## SequoiaDB-DDS 镜像构建

### Dockerfile 介绍

- Dockerfile.dds-builder-base: dds 编译时环境基础镜像
- Dockerfile.dds-base: dds 运行时环境基础镜像
- Dockerfile: dds 镜像
- Dockerfile.dds-test-base：dds 测试环境镜像

### 镜像构建

1. 构建 dds 编译时环境基础镜像（需要外网环境）

```bash
docker build -f docker/Dockerfile.dds-builder-base -t sequoiadb/ubuntu:jammy-dds-builder-base .
```

2. 构建 dds 运行时环境基础镜像（需要外网环境）

```bash
docker build -f docker/Dockerfile.dds-base -t sequoiadb/ubuntu:jammy-dds-base .
```

3. 构建 dds 镜像（依赖前两个镜像）

> dds 编译时和运行时环境镜像基本固定不变不需要每次都构建，可直接从内网镜像仓库拉取到本地即可：
> ```bash
> docker pull <仓库地址>/sequoiadb/ubuntu:jammy-dds-builder-base
> docker tag <仓库地址>/sequoiadb/ubuntu:jammy-dds-builder-base sequoiadb/ubuntu:jammy-dds-builder-base
> docker pull <仓库地址>/sequoiadb/ubuntu:jammy-dds-base
> docker tag <仓库地址>/sequoiadb/ubuntu:jammy-dds-base sequoiadb/ubuntu:jammy-dds-base
> ```

```bash
docker build --build-arg JOBS=20 -f docker/Dockerfile -t sequoiadb/sequoiadb-dds:latest .
```

镜像构建参数说明:
- `JOBS`: dds 编译的线程数，不能超过CPU核数，默认值 20

4. 构建 dds 测试环境镜像

```bash
# x86
docker build --build-arg "LOCAL_REGISTRY=192.168.20.106" --platform=linux/amd64 -f docker/Dockerfile.dds-test-base -t dds-test:jammy-dds-test-amd64 .
# arm
docker build --build-arg "LOCAL_REGISTRY=192.168.20.106" --platform=linux/arm64 -f docker/Dockerfile.dds-test-base -t dds-test:jammy-dds-test-arm64 .
```
