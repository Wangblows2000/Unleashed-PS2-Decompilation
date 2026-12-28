#!/bin/sh
# Host check of the scene camera's set-up 0xF60E0 (src/platform/dc_matobj.c) against the original binary (tools/bin2asm.py + tools/mips2c.py), as
# tests/asm_c/test_matobj.sh.  Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_camset.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_camset: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_camset.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
for a in 000F60E0 0029D780 0029D950 0029E010; do $PY tools/bin2asm.py $a > $T/a_$a.cpp; done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
# wide_rows.txt: the rows of argmask_eff.txt with 64-bit arguments / results (their upper halves would be lost without)
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_camset.cpp
part() { sed -n '1,/^#define MO_A /p' $1; sed -n '/^\/\* func_000F60E0/,$p' $1; }   # the rest of the file has its own test
part src/platform/dc_matobj.c > $T/n.c
link() { $CXX -Isrc/platform -Wl,-Ttext-segment=0x58000000 -o $1 $T/h.o $T/m_*.o -x c $2; }
link $T/t $T/n.c
$T/t
[ "$NEG" = 0 ] && exit 0
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" $T/n.c > $T/mut.c
  if cmp -s $T/n.c $T/mut.c; then echo "test_camset: negative control ($1) did not apply"; exit 1; fi
  if link $T/m $T/mut.c && ! $T/m > $T/mut.out; then echo "test_camset: negative control ($1) FAILs as required"
  else echo "test_camset: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "half angle -1" 's/if (MO_W(s + 0x170) != 0xFFFFFFFFu) //'
neg "near and far of last time" 's/MO_W(c + 0xA4) = MO_W(c + 0xD4);//'
neg "last fields" 's/i < 0x30; i += 4/i < 0x2C; i += 4/'
neg "turn" 's/MO_W(s + 0x180 + i)/MO_W(s + 0x17C + i)/'
neg "kept: a word of the target" 's/for (i = 0; i < 9; i++) k\[i\]/k[8] = 0; for (i = 0; i < 8; i++) k[i]/'
neg "kept: far" 's/for (i = 0; i < 4; i++) k\[9 + i\]/k[12] = 0; for (i = 0; i < 3; i++) k[9 + i]/'
neg "kept: the inverse" 's/MO_W(MO_INV + 4 \* j) = cs_kept\[i\].inv\[j\];/;/'
neg "kept: the last plane" 's/CS_OUT = 36/CS_OUT = 35/'
neg "up and target" 's/buf\[8 + i\] = k\[6 + i\]; buf\[11 + i\] = k\[3 + i\]/buf[8 + i] = k[3 + i]; buf[11 + i] = k[6 + i]/'
neg "order: fog before the view" 's/^    cs_view(s, c);//; s/^    const uint32_t v = MO_W(0x00872CACu);/    cs_view(s, c); const uint32_t v = MO_W(0x00872CACu);/'
neg "clip distances" 's/func_005290F0(MO_F(c + 0xA4), MO_F(c + 0xA8));//'
