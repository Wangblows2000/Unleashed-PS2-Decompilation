#!/bin/sh
# Host check of 0x0054F640 (src/game/asm_c/mat_apply_0054F640.cpp) against the original binary, as test_phys2.sh. Negative controls must FAIL.
# (0x00542890 and 0x00545270: src/platform/dc_hkpose.c, tests/asm_c/test_hkpose.sh)
# usage (from ports/dreamcast): sh tests/asm_c/test_anim.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_anim: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_anim.XXXXXX); trap 'rm -rf $T' EXIT
printf '%s\n' 'func_0054F640 3 0 0 - k' > $T/masks.txt   # rows of build/game/argmask_eff.txt
L="0054F640"
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_$a/orig_$a/g" -e 's/s32 t = (s32)\(f[0-9]*\);/s32 t = h_ftrc(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned); extern "C" int h_ftrc(float);' $T/m_$a.cpp
done
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math"
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
$CXX -c -o $T/h.o tests/asm_c/test_anim.cpp; for a in $L; do $CXX -c -o $T/m_$a.o $T/m_$a.cpp; done
M=src/game/asm_c/mat_apply_0054F640.cpp
run() { $CXX -o $T/x $T/*.o $1 -lm && timeout 100 $T/x $2; }
run $M 200000
neg() {   # neg NAME FILE SED-EXPR
  sed "$3" $2 > $T/mut.cpp; if cmp -s $2 $T/mut.cpp; then echo "test_anim: negative control ($1) did not apply"; exit 1; fi
  if run $T/mut.cpp 30000 > $T/mut.out; then echo "test_anim: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  [ -s $T/mut.out ] || { echo "test_anim: negative control ($1) did not run"; exit 1; }
  echo "test_anim: negative control ($1) FAILs as required"
}
neg "sum order" $M 's/a += z \* \*m++; b/a = a + 0.0f + z * m[-7]; m++; b/'
