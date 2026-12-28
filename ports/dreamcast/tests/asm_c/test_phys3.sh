#!/bin/sh
# Host check of physics replacements against the original binary, as test_phys2.sh: 0x00568BE0 (src/game/asm_c/closest_pair_00568BE0.cpp),
# 0x005D9080 (phantom_cast_005D9080.cpp); callees and computed calls recorded, the original's 0x54F760 translated too. Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_phys3.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_phys3: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_phys3.XXXXXX); trap 'rm -rf $T' EXIT
printf '%s\n' 'func_00568BE0 8 8 0 -' 'func_005D9080 8 8 0 -' 'func_0054F760 3 0 0 - k' 'func_0054D210 3 0 0 - k' 'func_006220A0 8 8 0 -' 'func_00622470 4 0 0 -' 'func_0061EFE0 8 8 0 -' 'func_00620900 4 0 0 -' 'func_005DA130 8 8 0 -' > $T/masks.txt   # rows of build/game/argmask_eff.txt
L="00568BE0 005D9080 0054F760"
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_$a/orig_$a/g" -e 's/func_0054F760/orig_0054F760/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
done
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math"
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
$CXX -c -o $T/h.o tests/asm_c/test_phys3.cpp; for a in $L; do $CXX -c -o $T/m_$a.o $T/m_$a.cpp; done
R=src/game/asm_c/closest_pair_00568BE0.cpp S=src/game/asm_c/phantom_cast_005D9080.cpp
run() { sed 's/^    struct { u32 st/    static struct { u32 st/' $1 > $T/r.cpp; sed 's/^    struct { f32 box/    static struct { f32 box/' $2 > $T/s.cpp; $CXX -o $T/x $T/*.o $T/r.cpp $T/s.cpp -lm && timeout 100 $T/x; }   # static: its addresses go out in 32 bits
run $R $S
neg() {   # neg NAME FILE SED-EXPR
  sed "$3" $2 > $T/mut.cpp; if cmp -s $2 $T/mut.cpp; then echo "test_phys3: negative control ($1) did not apply"; exit 1; fi
  r=$R s=$S; case $2 in $R) r=$T/mut.cpp;; *) s=$T/mut.cpp;; esac
  if run $r $s > $T/mut.out; then echo "test_phys3: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  [ -s $T/mut.out ] || { echo "test_phys3: negative control ($1) did not run"; exit 1; }
  echo "test_phys3: negative control ($1) FAILs as required"
}
neg "matrix order" $R 's/W(a + 8), W(b + 8))/W(b + 8), W(a + 8))/'
neg "triangle type" $R 's/== 5/== 4/'
neg "feature nibble" $R 's/w.f\[10\] >> 4/w.f[10] >> 5/'
neg "second corners" $R 's/+ 2 \* w.st\[0\]/+ w.st[0]/'
neg "separated" $R 's/if (func_0061EFE0/if (!func_0061EFE0/'
neg "second radius" $R 's/ - F(sb + 0x10)//'
neg "distance limit" $R 's/if (!e \&\& !(d < F(in + 4))) return;//'
neg "point's sum" $R 's/w.p\[1\] + -ra \* y + -d \* y/w.p[1] + (-ra * y + -d * y)/'
neg "way through b" $R 's/dx \* r\[4\] + dy \* r\[5\]/dy * r[4] + dx * r[5]/'
neg "normal's matrix" $R 's/y \* q\[4 + i\]/y * m[4 + i]/'
neg "contact distance" $R 's/w.cn\[3\] = d;/w.cn[3] = 0.0f;/'
neg "bodies" $R 's/w.cb\[0\] = a; w.cb\[1\] = b;/w.cb[0] = b; w.cb[1] = a;/'
neg "kept answer: second matrix" $R 's/KW(W(mb + i)); KW(W(mb + i + 4))/KW(0); KW(0)/'
neg "kept answer: corner" $R 's/d = (e->v\[3 \* i\] ^ v\[4 \* i\]) |/d =/'
neg "kept answer: radius" $R 's/KW(W(sb + 0x10)); //'
neg "half margin" $S 's/0.5f \* F/F/'
neg "way's low side" $S 's/if (!(0.0f < e)) lo = e;//'
neg "way's high side" $S 's/if (0.0f <= e) hi = e;//'
neg "tolerance" $S 's/w.i.f\[1\] = F(in + 0x14)/w.i.u[1] = c[1]/'
neg "length" $S 's/d\[0\] \* d\[0\] + d\[1\] \* d\[1\] + d\[2\] \* d\[2\]/d[0] * d[0] + (d[1] * d[1] + d[2] * d[2])/'
neg "copied rows" $S 's/i < 20; i++/i < 19; i++/'
neg "last word" $S 's/c\[27\]/c[26]/'
neg "order of the pairs" $S 's/for (int i = (int)W(p + 0x154) - 1; i >= 0; i--)/for (int i = 0; i < (int)W(p + 0x154); i++)/'
