#!/bin/sh
# Host equality run of the course model's update (src/game/asm_c/chip_update_00112BF0.cpp) against the translations of 0x112BF0, 0x112C90,
# 0x112D70 and 0x115D70.   usage (from ports/dreamcast): sh tests/asm_c/test_chipupdate.sh   (NEG=1: with the controls)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_chipupdate: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_chipupdate.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
cat > $T/masks.txt <<'M'
func_00112BF0 1 1 0 -
func_00112C90 1 1 0 -
func_00112D70 1 0 0 -
func_00115D70 4 0 0 -
func_000DAA30 1 0 0 -
func_002F60D0 2 0 0 -
func_000DAB40 1 1 0 -
func_00114ED0 3 1 0 -
func_001140B0 1 0 0 -
func_00114120 1 0 0 -
func_0020EF40 2 1 0 -
func_000EFED0 1 0 0 -
M
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
N=src/game/asm_c/chip_update_00112BF0.cpp
for f in 00112BF0 00112C90 00112D70 00115D70; do
  $PY tools/bin2asm.py $f > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m$f.cpp func_002F60D0
  sed -i 's/func_00112BF0/orig_00112BF0/g' $T/m$f.cpp; $CXX -c -o $T/m$f.o $T/m$f.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_chipupdate.cpp; $CXX -o $T/x $T/h.o $T/m*.o $N; timeout 60 $T/x
[ -z "$NEG" ] || for s in 's/0x12 : area/area : area/' 's/f \& ~once/f/' 's/W(p) == 1/W(p) != 0/' 's/if (!once) return 1;//' 's/ && !W(func_000EFED0(W(STAGE)) + 0x1E4)//' 's/if (out) //' 's/(int)W(c + 0x40) < 0/1/'; do
  sed "$s" $N > $T/n.cpp; cmp -s $N $T/n.cpp && { echo "control does not apply: $s"; exit 1; }
  $CXX -o $T/n $T/h.o $T/m*.o $T/n.cpp; if timeout 60 $T/n > $T/n.out 2>&1; then echo "control passed: $s"; exit 1; else echo "control fails as required: $s"; fi
done
