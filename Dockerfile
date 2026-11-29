FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
ENV LANG=C.UTF-8

RUN apt-get update && apt-get install -y \
    build-essential \
    git wget curl ca-certificates \
    cpio unzip rsync file bc \
    bzip2 gzip xz-utils patch \
    perl python3 \
    libncurses-dev \
    && rm -rf /var/lib/apt/lists/*

RUN useradd -m -s /bin/bash builder \
    && mkdir /work \
    && chown builder:builder /work

USER builder
WORKDIR /work

RUN wget https://buildroot.net/downloads/buildroot-2026.08.2.tar.xz && tar -xf buildroot-2026.08.2.tar.xz && rm buildroot-2026.08.2.tar.xz

CMD ["/bin/bash"]