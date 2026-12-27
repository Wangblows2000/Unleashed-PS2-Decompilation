#!/bin/sh
# Creation of particle emitters (src/game/asm_c/emit_new_00106E70.cpp) == the translated 0x106E70 with 0x106950 and all their helpers:
# calls, arguments, set, records and flags over random effect data; mutants.
# usage (from ports/dreamcast): sh tests/asm_c/test_emitnew.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_emitnew: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_emitnew.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
N="00106E70 00106950 00106DA0 00106000 00105F70 00105ED0 00106090 00106390 001081F0 00107E40 00107DC0 00107D40 00107CD0 00107C60 00107BB0"
while read -r a n; do echo "func_$a $n 0 0 -"; done > $T/masks.txt <<'M'
00106E70 2
00106950 4
00106DA0 2
00106000 3
00105F70 3
00105ED0 3
00106090 3
00106390 3
00106580 4
001081F0 1
00107E40 1
00107DC0 1
00107D40 1
00107CD0 1
00107C60 1
00107BB0 1
001084F0 1
000D6BE0 1
000D6C10 1
000FF120 4
000FF320 2
00100AD0 2
00680488 0
M
for a in $N; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' \
    -e 's/func_00106E70/orig_00106E70/g' $T/m_$a.cpp
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
$PY -c "import sys; sys.path.insert(0, 'tools'); import bin2asm as B; print('#define ELF_OFF %d' % (B.FOFF + 0x700000 - B.BASE))" > $T/elf.h
C="-I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -fno-strict-aliasing -frounding-math"; L="-no-pie -Wl,-Ttext-segment=0x58000000"
for f in $T/m_*.cpp; do g++ $C -c -o ${f%.cpp}.o $f; done
gcc $C -c -o $T/t.o tests/asm_c/test_emitnew.c
S=src/game/asm_c/emit_new_00106E70.cpp
one() { sed -E 's/^( +)struct \{(.*)\} (w|c);/\1static struct {\2} \3;/' $1 > $T/n.cpp; g++ $C -c -o $T/n.o $T/n.cpp && g++ $L -o $T/x $T/t.o $T/n.o $T/m_*.o; }   # locals below 4 GB
one $S; timeout 100 $T/x ../../orig/SLUS_218.46 ${RUNS:-3000}
bad=0; n=0
mut() { n=$((n+1)); sed "$2" $S > $T/mut.cpp; if cmp -s $S $T/mut.cpp; then echo "mutant did not apply: $1"; bad=1; return; fi
  one $T/mut.cpp; if timeout 100 $T/x ../../orig/SLUS_218.46 300 > $T/mut.log 2>&1; then echo "NOT CAUGHT: $1"; bad=1; fi; }
mut "preset value"        's/{ 0x264, 1, 0x42700000u }/{ 0x264, 1, ONE }/'
mut "preset row left out" 's/{ 0x32C, 2, 1 }, //'
mut "stack leftovers"     's/d <= r + 0xACC/d <= r + 0xABC/'
mut "record number"       's/W(p)++/W(p)/'
mut "end of a sub-list"   's/^        s += W(s + 8) + 0x10;.*//'
mut "nested up block"     's/s = blocks(p, d + W(s + 8), rec, s); continue;/s = blocks(p, d + W(s + 8), rec, up); continue;/'
mut "block 4 / 5"         's/words(r + 0x620, d, 168)/words(r + 0x620, d, 167)/'
mut "block 3"             's/words(r + 0xA3C, d + 0x1F0, 3)/words(r + 0xA3C, d + 0x1F0, 2)/'
mut "unsigned count"      's/if ((s32)u < 0)/if (0)/'
mut "flags"               's/f >> 24 \& 2/f >> 23 \& 2/'
mut "texture arguments"   's/W(d) >> 1 \& 1/W(d) \& 2/'
mut "time range"          's/frames(r + 0x25C, r + 0x260)/frames(r + 0x25C, r + 0x258)/'
mut "curve data"          's/c.a\[44\] = W(s + 0x1C)/c.a[44] = W(s + 0x18)/'
mut "flag 0x10"           's/- 3 < 2)/- 3 < 1)/'
mut "failed allocation"   's/func_000D6C10(b); W(p + 0x18) = 0;/func_000D6C10(b);/'
echo "$n mutants"; [ $bad = 0 ] && echo "test_emitnew: PASS" || { echo "test_emitnew: FAIL"; exit 1; }
