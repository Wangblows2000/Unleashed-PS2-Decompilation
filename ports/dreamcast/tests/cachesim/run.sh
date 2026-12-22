#!/bin/sh
# cachesim self test: tests/cachesim/run.sh FLYCAST_DIR [OUTDIR]   (FLYCAST_DIR = flycast-headless + the cachesim core)
set -e
cd "$(dirname "$0")/../.."; . ./env.sh; F=$(cd "$1" && pwd); O=${2:-build-cachesim/selftest}; rm -rf "$O"; mkdir -p "$O/system/dc"; O=$(cd "$O" && pwd)
sh-elf-gcc -m4-single -ml -nostdlib -nostartfiles -Wl,-Ttext=0x8c010000 -Wl,-e,_start tests/cachesim/ctest.S -o "$O/ctest.elf"
echo "field 0 mark go" > "$O/input.log"
(cd "$O" && FLYCAST_CACHESIM="mark=go@30;updates=20;trace=1;updaddr=ac100000" "$F/flycast-headless" --core "$F/flycast_libretro.so" \
  --content "$O/ctest.elf" --out "$O" --system "$O/system" --fields 400 --wall-limit 100 --png-every 100000 \
  --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled > stdout.txt 2> stderr.txt) || true
grep CACHESIM "$O/stderr.txt"
python3 tests/cachesim/check.py "$O"
