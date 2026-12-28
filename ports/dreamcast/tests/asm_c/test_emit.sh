#!/bin/sh
# Host equality run of the emission set-up 0x00102DC0 (src/game/asm_c/emit_00102DC0.cpp) against the translation of the original.
# usage (from ports/dreamcast): sh tests/asm_c/test_emit.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_emit: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_emit.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
printf '%s\n' 'func_00102DC0 4 0 0 -' 'func_00108500 1 0 0 -' 'func_000FF060 0 0 0 -' 'func_000FF050 0 0 0 -' 'func_000FEE10 1 0 0 -' \
  'func_001020D0 3 0 0 -' 'func_001025C0 4 0 0 -' 'func_0067B358 0 1 0 -' 'func_0067B090 0 1 0 - k' 'func_00680488 0 0 0 -' > $T/masks.txt
$PY tools/bin2asm.py 00102DC0 > $T/a.cpp
MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m.cpp
sed -i -e 's/func_00102DC0/orig_00102DC0/g; s/dummy; u8 frame/dummy; static u8 frame/' $T/m.cpp
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
$CXX -o $T/x tests/asm_c/test_emit.cpp $T/m.cpp src/game/asm_c/emit_00102DC0.cpp -lm
timeout 60 $T/x
sed 's/if (b.a != a || !b.made)/if (!b.made)/' src/game/asm_c/emit_00102DC0.cpp > $T/bad.cpp   # an angle taken for another one: must fail
if cmp -s $T/bad.cpp src/game/asm_c/emit_00102DC0.cpp; then echo "test_emit: the negative control did not apply"; exit 1; fi
$CXX -o $T/y tests/asm_c/test_emit.cpp $T/m.cpp $T/bad.cpp -lm
if timeout 60 $T/y > $T/bad.out; then echo "test_emit: negative control passed: the test cannot see a wrong angle"; exit 1; fi
echo "test_emit: negative control (kept angle) FAILs as required"
