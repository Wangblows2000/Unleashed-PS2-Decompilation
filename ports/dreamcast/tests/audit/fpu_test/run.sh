#!/bin/sh
# Build and run the standalone EE float detector test (tests/audit/fpu_test/fpu_test.c) in flycast-headless.
# Run from ports/dreamcast after `. ./env.sh`. Output: build-abi/fpu_test.elf, build-abi/fpu_run/serial.txt
set -e
mkdir -p build-abi/fpu_run/system
tools/memguard.sh 600 kos-cc $KOS_CFLAGS -O2 -Isrc -o build-abi/fpu_test.elf tests/audit/fpu_test/fpu_test.c src/fpu/dc_fpu_ee.c
F=${FLYCAST:-$HOME/Downloads/saturncast-linux-x64/flycast}
FLYCAST_SERIAL_CONSOLE=1 tools/memguard.sh 1000 "$F/flycast-headless" --core "$F/flycast_libretro.so" \
  --content build-abi/fpu_test.elf --out build-abi/fpu_run --system build-abi/fpu_run/system --fields 120 --wall-limit 30 \
  --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled \
  > build-abi/fpu_run/flycast.log 2>&1 || true
grep FPUTEST build-abi/fpu_run/serial.txt
grep -q "FPUTEST DONE 0 failures" build-abi/fpu_run/serial.txt
