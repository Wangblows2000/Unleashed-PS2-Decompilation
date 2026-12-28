#!/bin/sh
# Host check of 0x5838C0 (src/platform/dc_island.c: pairs lost and made at once) against bin2asm + mips2c of the original.  Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_pairs.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_pairs: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_pairs.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
echo 'func_005838C0 2 0 0 -' > $T/masks.txt; echo 'func_005483E0 3 0 0 -' >> $T/masks.txt
for a in 00549170:1 00549080:3 00549380:2 005497C0:2 005491B0:2 00552A30:3 00552AF0:4 00552630:3; do echo "func_${a%:*} ${a#*:} 0 0 -"; done >> $T/masks.txt
printf '%s\n' 'func_005495C0 2 0 0 a1' 'func_005496A0 3 0 0 a1,a2' 'func_00686360 2 0 0 a0,a1' >> $T/masks.txt
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing"
for a in 005838C0 005495C0 005496A0 00549380 00549080 00549170 005491B0 005497C0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m.cpp
  $CXX -c -o $T/m_$a.o $T/m.cpp
done
ld -r -o $T/m.o $T/m_*.o
nm -u $T/m.o | grep -o 'func_[0-9A-F]*' | grep -v '005483E0\|00552A30\|00552AF0\|00552630\|00686360' | sort -u | sed 's/.*/NO(&)/' > $T/stubs.h
$CXX -I$T -c -o $T/h.o tests/asm_c/test_pairs.cpp
build() { $CXX -x c -O2 -ffunction-sections -c -o $T/n.o $1; $CXX -Wl,--gc-sections -o $2 $T/h.o $T/m.o $T/n.o; }
S=src/platform/dc_island.c
build $S $T/t; $T/t ${N:-20000}
neg() {
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_pairs: negative control ($1) did not apply"; exit 1; fi
  build $T/mut.c $T/x
  if $T/x 3000 > $T/mut.out; then echo "test_pairs: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_pairs: negative control ($1) FAILs as required"
}
neg "turned pair" 's/ || (q == x \&\& p == y)) \&\& left/) \&\& left/'
neg "pair used twice" 's/ \&\& left >> c \& 1) break/) break/'
neg "first equal one" 's/for (uint32_t i = ns; i-- > 0;) {/for (uint32_t i = 0; i < ns; i++) {/'
neg "room" 's/keep < 2 \* cap ? 2 \* cap : keep, 8/keep, 8/'
neg "number of equal ones" 's/num\[c\]++; a\[2/a[2/'
neg "last one takes the made pair" 's/ < 2) { num\[c\] = 0; a\[2 \* (v >> 8)\] = 0; }/ < 2) { num[c] = 0; }/'
neg "used up" 's/if (num\[c\] \&\& a\[2/if (a[2/'
neg "limit" 's/if ((int32_t)ns >= 32) {/if ((int32_t)ns >= 33) {/'
