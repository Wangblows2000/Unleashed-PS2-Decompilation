#!/bin/sh
# Host equality run of the convex agents' linear cast (src/game/asm_c/convex_cast_00582040.cpp) against the translation of the original.
# usage (from ports/dreamcast): sh tests/asm_c/test_convexcast.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_convexcast: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_convexcast.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
echo 'func_00582040 6 0 0 -' > $T/masks.txt
$PY tools/bin2asm.py 00582040 > $T/a.cpp
MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m.cpp
sed -i 's/func_00582040/orig_00582040/g' $T/m.cpp
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
# stacks below 4 GiB: addresses of locals are passed in 32 bits
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -pthread -Wl,-Ttext-segment=0x58000000"
N=src/game/asm_c/convex_cast_00582040.cpp
$CXX -c -o $T/h.o tests/asm_c/test_convexcast.cpp; $CXX -c -o $T/m.o $T/m.cpp
$CXX -o $T/x $T/h.o $T/m.o $N
timeout 60 $T/x
[ -z "$NEG" ] || for s in 's/n >= 0; n--/n > 0; n--/' 's/^            if (!(t <= F(col + 4))) return 0;//' 's/t = ee_div(d, v) + t;/t = ee_div(d, v);/' 's/, 0xAC \/ 4)/, 0xA0 \/ 4)/' 's/d + v \* t <= v/d <= v/' 's/BODY + 4) = ~0u/BODY + 4) = 0/'; do
  sed "$s" $N > $T/n.cpp; cmp -s $N $T/n.cpp && { echo "control does not apply: $s"; exit 1; }
  $CXX -o $T/n $T/h.o $T/m.o $T/n.cpp; if timeout 60 $T/n > $T/n.out; then echo "control passed: $s"; exit 1; else echo "control fails as required: $s"; fi
done
