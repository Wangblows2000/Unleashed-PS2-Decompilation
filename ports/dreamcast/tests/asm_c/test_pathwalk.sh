#!/bin/sh
# Host equality run of the paths and the walkers on them (src/game/asm_c/path_*.cpp, cursor_move_*.cpp, walker_*.cpp) against the
# translations of the originals and their callees.
# usage (from ports/dreamcast): sh tests/asm_c/test_pathwalk.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_pathwalk: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_pathwalk.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
NEW='002276F0|002277B0|00229A20|00238F60|00238F00|00238770|002385B0|00238880'
cat > $T/masks.txt <<'M'
func_002276F0 1 1 0 -
func_002277B0 4 1 0 -
func_00227A70 1 0 0 -
func_00229620 2 1 0 -
func_002297F0 2 0 0 -
func_00229820 1 0 0 -
func_00229910 4 0 0 -
func_002299E0 2 0 0 -
func_00229A20 1 1 0 -
func_00229CA0 2 1 0 -
func_00238770 4 0 0 -
func_00238880 2 2 0 -
func_002385B0 3 1 0 -
func_00238F00 2 0 0 -
func_00238F60 2 0 0 -
func_002BD600 1 0 0 -
func_000DB420 3 0 0 -
func_000ED2F0 3 0 0 -
func_000ED300 3 0 0 -
func_0016F6E0 2 1 0 -
func_001F9300 2 0 0 -
func_001F93A0 1 0 0 -
func_001F9440 1 0 0 -
func_001F94C0 1 0 0 -
func_001F9510 3 1 0 -
func_001F9590 3 0 0 -
func_001F9600 3 0 0 -
func_001F9670 2 1 0 -
func_001F96E0 2 0 0 -
func_001F9760 2 0 0 -
func_001FA590 3 0 0 -
func_001FA620 3 0 0 -
func_00516E00 0 1 0 -
func_00517DB0 3 0 0 -
func_00517E40 2 0 0 -
func_00517E70 1 0 0 -
func_00517FD0 2 1 0 -
func_00518000 3 0 0 -
func_00518040 3 0 0 -
func_005180C0 3 0 0 -
func_00539590 2 0 0 a0,a1
func_00688688 8 1 0 - w
func_00688FB8 2 0 0 a0,a1
func_0067B4D0 0 2 0 -
Vec3_Normalize 1 0 0 -
M
SRC=; OBJ=
for f in $(sed -n 's/^func_\([0-9A-F]*\) .*/\1/p' $T/masks.txt | grep -v "00688688\|00688FB8\|0067B4D0\|00516E00"); do
  $PY tools/bin2asm.py $f > $T/a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m$f.cpp func_002276F0   # returns a float (decomp source in the game)
  # only the bodies that are replaced get other names; calls between originals stay among originals
  sed -i -E "s/func_($NEW)/orig_\1/g" $T/m$f.cpp; SRC="$SRC $T/m$f.cpp"
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
# stacks below 4 GiB: the originals pass addresses of locals in 32 bits
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -pthread -Wl,-Ttext-segment=0x58000000"
for f in $SRC tests/asm_c/test_pathwalk.cpp; do o=$T/$(basename $f).o; $CXX -c -o $o $f; OBJ="$OBJ $o"; done
N=src/game/asm_c/walker_nearest_00238880.cpp; NAT=$(ls src/game/asm_c/*.cpp | grep -E "_($NEW|00688688|00688FB8)\.cpp" | grep -v $N)
$CXX -o $T/x $OBJ $NAT $N
timeout 100 $T/x
neg() {   # neg NAME SED-EXPR: a wrong nearest point must be seen
  sed "$2" $N > $T/mut.cpp
  if cmp -s $N $T/mut.cpp; then echo "test_pathwalk: negative control ($1) did not apply"; exit 1; fi
  $CXX -o $T/m $OBJ $NAT $T/mut.cpp
  if ! timeout 100 $T/m > $T/mut.out; then echo "test_pathwalk: negative control ($1) FAILs as required"
  else echo "test_pathwalk: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "limit" 's/d = d \* 1.002f + 0.06f;/d = d * 0.5f;/'
neg "step over a node" 's/if (l < low) low = l; }/}/'
neg "end of the path" 's/ || !(raw <= sure)//; s/len < raw ? len : raw;/raw;/'
neg "foot beyond the step" 's/t = s.foot < a ? a - s.foot : b < s.foot ? s.foot - b : 0.0f/t = a - s.foot/'
neg "first of two equal ones" 's/if (d < near_) {/if (d <= near_) {/'
neg "closed path" 's/ \&\& W(p + 8) == 1 \&\&/ \&\&/'
neg "debug list" 's/(s32)W(0x0087325Cu) >= 0x40 \&\& step/step/'
