#!/bin/bash
# Runs INSIDE the easybuild image. Mounts: /src (repo, ro), /game (user's PS2 disc, ro), /out, /work (named volume, persists between runs).
set -e
kind=$1
dev=$2   # 'dev' = developer debug tools (dev profile); empty = release (dist)
unset PROF
mkdir -p /work/repo /out
# refresh sources; keep /work/repo/ports/dreamcast/build* so reruns are incremental
tar -C /src --exclude=./.git --exclude=./.claude --exclude='./ports/dreamcast/build*' \
    --exclude=./ports/dreamcast/assets/extracted --exclude=./ports/dreamcast/assets/converted -cf - . | tar -C /work/repo -xf -
cd /work/repo/ports/dreamcast
. ./env.sh
export CDI4DC=/usr/local/bin/cdi4dc
if [ "$kind" = gdi ]; then
  if [ "$dev" = dev ]; then make -j"${JOBS:-2}" GAME=/game gdi; src=build/gdi; else make -j"${JOBS:-2}" GAME=/game PROF=0 dist; src=build/dist; fi
  rm -rf /out/gdi && mkdir -p /out && cp -r $src/. /out/
else
  if [ "$dev" = dev ]; then make -j"${JOBS:-2}" GAME=/game MOVIES=0 cdi; else make -j"${JOBS:-2}" GAME=/game PROF=0 dist-cdi; fi
  cp build/unleashed.cdi /out/
fi
[ -n "$HOST_UID" ] && [ "$HOST_UID" != 0 ] && chown -R "$HOST_UID" /out || true
echo "Build finished."
