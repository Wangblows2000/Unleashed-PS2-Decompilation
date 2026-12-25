#!/bin/sh
# Host check of src/platform/dc_cast.c (0x5826C0 linear cast,
# 0x54A410 / 0x54A4D0 lock, 0x59AF10 / 0x595A50 capsule points and box,
# 0x594AF0 box of a box, 0x631CE0 / 0x592350 / 0x5924C0 box queries on a tree; the walk 0x630FE0 is a stand-in,
# 0x5D97D0 / 0x5DAAB0 the proxy's phantom)
# against the original binary: tools/bin2asm.py + tools/mips2c.py of SLUS_218.46, with their leaf callees; the shapes, the
# closest-point functions and the collectors are recording stand-ins (tests/asm_c/test_cast.cpp).
# usage (from ports/dreamcast): sh tests/asm_c/test_cast.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_cast: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_cast.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -O1 -w -fno-pie -no-pie -ffp-contract=off -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
for a in 005826C0 0054A410 0055A1D0 0054A4D0 0059AF10 00595A50 00594AF0 00631CE0 00592350 005924C0 005D97D0 005DAAB0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_cast.cpp
S=src/platform/dc_cast.c; CN="gcc -O2 -Wall -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -fno-pie -ffp-contract=off -fno-strict-aliasing -frounding-math -c"
$CN -o $T/n.o $S; $CXX -o $T/t $T/*.o; $T/t
mv $T/n.o $T/n.keep
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_cast: negative control ($1) did not apply"; exit 1; fi
  $CN -w -o $T/mut.o $T/mut.c; $CXX -o $T/m $T/*.o
  if timeout 60 $T/m > $T/mut.out; then echo "test_cast: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_cast: negative control ($1) FAILs as required"
}
neg "step" 's/t = t + kc_div(d, v)/t = t + kc_div(d, v) * 0.5f/'
neg "number of steps" 's/+ 4) - 1; n >= 0/+ 4) - 1; n > 0/'
neg "end of the steps" 's/if (d <= PF(W(in + 0x68))\[0\]) break;//'
neg "extra tolerance" 's/PF(in)\[25\]/PF(in)[24]/'
neg "early out" 's/if (!(t <= PF(coll)\[1\])) return 0;//'
neg "side of the capsule" 's/c \& 0x80 ? 8 : 12/c \& 0x80 ? 12 : 8/'
neg "lock's entries" 's/h\[3\] << 1 | 1/h[3] << 1/'
neg "capsule box, upper side" 's/a <= b ? b : a/a <= b ? a : b/'
neg "box of a box" 's/+ (fabsf(z \* m\[8\]) + r)/+ fabsf(z * m[8]) + r/'
neg "tree's cut" 's/hi < h ? hi : h/h/'
neg "tree's first byte" 's/== 13 ? -1/== 12 ? -1/'
neg "body that left" 's/ev.was = i >= 0/ev.was = 1/'
neg "pair's second body" 's/k < 8; k += 4/k < 4; k += 4/'
echo "test_cast: PASS"
