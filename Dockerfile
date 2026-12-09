FROM --platform=linux/amd64 debian:bookworm

ENV DEBIAN_FRONTEND=noninteractive
ENV PATH=/opt/venv/bin:$PATH

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        binutils \
        ca-certificates \
        file \
        gcc \
        gcc-multilib \
        g++ \
        gdb \
        libc6-dev-i386 \
        make \
        python3 \
        python3-pip \
        python3-venv \
    && python3 -m venv /opt/venv \
    && /opt/venv/bin/pip install --no-cache-dir --upgrade pip \
    && /opt/venv/bin/pip install --no-cache-dir pwntools==4.14.1 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work
CMD ["bash"]

