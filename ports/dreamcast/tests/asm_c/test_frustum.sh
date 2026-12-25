#!/bin/sh
# Host equality run of the camera's view planes 0x0029DA80 (src/game/asm_c/cam_frustum_0029DA80.cpp) against the translation of
# the original and its callees. usage (from ports/dreamcast): sh tests/asm_c/test_frustum.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_frustum: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_frustum.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
printf '%s\n' 'func_0029DA80 1 0 0 -' 'func_0029E110 2 0 0 - k' 'func_000D7AF0 1 0 0 -' 'func_000D7B90 2 0 0 -' 'func_000D8000 2 2 0 -' \
  'func_00518920 1 0 1 -' 'func_005189C0 1 0 1 -' 'func_00517F30 2 0 0 -' 'func_00516E20 0 1 1 -' 'func_0067B358 0 1 1 -' > $T/masks.txt
SRC=
for f in 0029DA80 0029E110 000D7AF0 000D7B90 000D8000 00517F30; do
  $PY tools/bin2asm.py $f > $T/a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m$f.cpp
  sed -i -e 's/func_0029DA80/orig_0029DA80/g; s/dummy; u8 frame/dummy; static u8 frame/' $T/m$f.cpp; SRC="$SRC $T/m$f.cpp"
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
$CXX -o $T/x tests/asm_c/test_frustum.cpp $SRC src/game/asm_c/cam_frustum_0029DA80.cpp -lm
timeout 60 $T/x
