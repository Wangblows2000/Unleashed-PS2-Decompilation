# Build image for the Sonic Unleashed Dreamcast port. UNTESTED: written from the local layout, never built.
# Provides /opt/toolchains/{kos,sh-elf}, kos-ports, python3 (+numpy, Pillow, rabbitizer), mkisofs, cdi4dc, ffmpeg, vgmstream, pvrtex
# at the paths the Makefile / asset tools expect (~/src/..., HOME=/root).
# First build downloads and compiles the toolchain: several hours. Only sources/tools are fetched, never game data.
FROM debian:12
ENV DEBIAN_FRONTEND=noninteractive HOME=/root
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential git ca-certificates curl wget texinfo bzip2 xz-utils unzip patch gawk bison flex \
    libgmp-dev libmpfr-dev libmpc-dev libisl-dev libelf-dev libpng-dev libjpeg-dev python3 python3-pip python3-venv \
    python3-numpy python3-pil cmake ninja-build pkg-config genisoimage ffmpeg libvorbis-dev libmpg123-dev libspeex-dev \
    libavcodec-dev libavformat-dev libavutil-dev libswresample-dev libswscale-dev rsync \
    && rm -rf /var/lib/apt/lists/* && ln -sf /usr/bin/genisoimage /usr/local/bin/mkisofs

# --- KallistiOS + toolchain (sh-elf, arm-eabi) + kos-ports. Prefix layout matches env.sh (SATURNCAST_HOME=/opt).
ARG KOS_REPO=https://github.com/KallistiOS/KallistiOS.git
ARG KOS_PORTS_REPO=https://github.com/KallistiOS/kos-ports.git
RUN mkdir -p /opt/toolchains && git clone --depth 1 ${KOS_REPO} /opt/toolchains/kos \
    && git clone --depth 1 --recurse-submodules ${KOS_PORTS_REPO} /opt/toolchains/kos-ports
RUN cd /opt/toolchains/kos/utils/dc-chain && cp config.mk.stable.sample config.mk \
    && sed -i 's|^toolchains_base=.*|toolchains_base=/opt/toolchains|' config.mk \
    && make -j"$(nproc)" && make clean
RUN cd /opt/toolchains/kos && cp doc/environ.sh.sample environ.sh \
    && sed -i 's|^export KOS_BASE=.*|export KOS_BASE="/opt/toolchains/kos"|; s|^export KOS_CC_BASE=.*|export KOS_CC_BASE="/opt/toolchains/sh-elf"|' environ.sh \
    && sed -i 's|^export DC_ARM_BASE=.*|export DC_ARM_BASE="/opt/toolchains/arm-eabi"|' environ.sh \
    && bash -c '. ./environ.sh && make -j"$(nproc)" && make -C utils -j"$(nproc)"' \
    && bash -c '. ./environ.sh && cd /opt/toolchains/kos-ports && ./utils/build-all.sh || true'

# --- cdi4dc (img4dc, Nold360 fork)
ARG IMG4DC_REPO=https://github.com/Nold360/img4dc.git
RUN git clone --depth 1 ${IMG4DC_REPO} /tmp/img4dc && cd /tmp/img4dc && (make -C CDI4DC || make -C cdi4dc || make) \
    && cp "$(find /tmp/img4dc -name cdi4dc -type f | head -1)" /usr/local/bin/cdi4dc && rm -rf /tmp/img4dc

# --- the tools the asset scripts look for under ~/src
ARG VGMSTREAM_REPO=https://github.com/vgmstream/vgmstream.git
RUN mkdir -p /root/src/ffmpeg/inst/bin /root/src && ln -s /usr/bin/ffmpeg /root/src/ffmpeg/inst/bin/ffmpeg \
    && git clone --depth 1 ${VGMSTREAM_REPO} /root/src/vgmstream && cd /root/src/vgmstream \
    && cmake -S . -B build -DBUILD_AUDACIOUS=OFF -DBUILD_V123=OFF -DBUILD_STATIC=ON -DUSE_FFMPEG=OFF -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build -j"$(nproc)" --target vgmstream_cli
# pvrtex (TapamN) ships with KallistiOS: utils/pvrtex (the same tool as ~/src/pvrtex on the dev machine).
RUN cp -a /opt/toolchains/kos/utils/pvrtex /root/src/pvrtex && cd /root/src/pvrtex && make -j"$(nproc)" && test -x pvrtex
RUN python3 -m venv /root/src/venv && /root/src/venv/bin/pip install --no-cache-dir rabbitizer numpy pillow capstone

COPY docker-inner.sh /usr/local/bin/easybuild-inner.sh
RUN chmod +x /usr/local/bin/easybuild-inner.sh
WORKDIR /work
