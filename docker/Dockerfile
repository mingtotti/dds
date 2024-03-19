FROM sequoiadb/ubuntu:jammy-dds-builder-base as builder

SHELL ["/bin/bash", "-c"]

ARG JOBS=20

COPY . /usr/src/dds
WORKDIR /usr/src/dds

RUN set -eux; \
    ARCH=$(uname -m); \
    rm -rf dds-tools-archive && mkdir dds-tools-archive; \
    curl -o dds-tools-archive/dds-tools-linux_${ARCH}.tar.gz http://gitlab.sequoiadb.com/sequoiadb/dds-tools-archive/-/raw/main/dds-tools-linux_${ARCH}.tar.gz

RUN . /opt/mongodbtoolchain/pyv3venv/bin/activate; \
    python3 build.py install-devcore -j ${JOBS} --separate-debug
RUN . /opt/mongodbtoolchain/pyv3venv/bin/activate; \
    python3 package.py --tools-path dds-tools-archive --output-path pkg


FROM sequoiadb/ubuntu:jammy-dds-base

RUN useradd -u 1001 -r -g 0 -m -s /sbin/nologin \
            -c "Default Application User" sdbadmin; \
    mkdir -p /data/db /data/configdb /var/log/sequoiadb-dds; \
    chown -R 1001:0 /data/db /data/configdb /var/log/sequoiadb-dds; \
    chmod g+rwx /var/log/sequoiadb-dds

ENV PATH "/opt/sequoiadb-dds/bin:$PATH"
ENV ICU_DATA "/opt/sequoiadb-dds/dict"
ENV LD_LIBRARY_PATH "/opt/sequoiadb-dds/lib:$LD_LIBRARY_PATH"

COPY --from=builder /usr/src/dds/pkg/sequoiadb-dds.tar.gz /opt/
RUN set -eux; \
    tar -xzvf /opt/sequoiadb-dds.tar.gz -C /opt/; \
    rm -rf /opt/sequoiadb-dds.tar.gz; \
    chown -R 1001:0 /opt/sequoiadb-dds

VOLUME ["/data/db", "/data/configdb"]

EXPOSE 27017

USER 1001

COPY docker/docker-entrypoint.sh /docker-entrypoint.sh

ENTRYPOINT ["/docker-entrypoint.sh"]

CMD ["mongod"]