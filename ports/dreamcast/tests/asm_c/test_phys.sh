#!/bin/sh
# Host check of physics replacements against the original binary, as test_hot.sh: 0x0054D210 (src/game/asm_c/rel_matrix_0054D210.cpp),
# 0x0059B4A0 (capsule_box_0059B4A0.cpp), 0x00630DD0 (tree_query_00630DD0.cpp; the walk 0x0062F5E0 is recorded), 0x0059AC20
# (capsule_code_0059AC20.cpp), 0x006220A0 (triangle_contact_006220A0.cpp; its callees recorded). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_phys.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_phys: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_phys.XXXXXX); trap 'rm -rf $T' EXIT
printf '%s\n' 'func_0054D210 3 0 0 - k' 'func_0059B4A0 3 1 0 - k' 'func_00630DD0 6 8 0 -' 'func_0062F5E0 5 0 0 -' 'func_0059AC20 3 0 0 - k' 'func_0059A9C0 0 0 0 - k' 'func_006220A0 8 8 0 -' 'func_00622470 4 0 0 -' > $T/masks.txt   # rows of build/game/argmask_eff.txt, the walk's 5 real arguments
for a in 0054D210 0059B4A0 00630DD0 0059AC20 006220A0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/^.*func_0059A9C0)()\{0,1\}.*;$//' -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_$a/orig_$a/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
done
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math"
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
$CXX -c -o $T/h.o tests/asm_c/test_phys.cpp; for a in 0054D210 0059B4A0 00630DD0 0059AC20 006220A0; do $CXX -c -o $T/m_$a.o $T/m_$a.cpp; done
M=src/game/asm_c/rel_matrix_0054D210.cpp C=src/game/asm_c/capsule_box_0059B4A0.cpp Q=src/game/asm_c/tree_query_00630DD0.cpp V=src/game/asm_c/capsule_code_0059AC20.cpp K=src/game/asm_c/triangle_contact_006220A0.cpp
run() { sed 's/^    struct { u32 off/    static struct { u32 off/' $3 > $T/q.cpp; sed 's/^    struct { union/    static struct { union/' $5 > $T/k.cpp; $CXX -o $T/x $T/*.o $1 $2 $T/q.cpp $4 $T/k.cpp -lm && $T/x; }   # static: its addresses go out in 32 bits
run $M $C $Q $V $K
neg() {   # neg NAME FILE SED-EXPR
  sed "$3" $2 > $T/mut.cpp; if cmp -s $2 $T/mut.cpp; then echo "test_phys: negative control ($1) did not apply"; exit 1; fi
  a=$M b=$C c=$Q v=$V k=$K; case $2 in $M) a=$T/mut.cpp;; $C) b=$T/mut.cpp;; $V) v=$T/mut.cpp;; $K) k=$T/mut.cpp;; *) c=$T/mut.cpp;; esac
  if run $a $b $c $v $k > $T/mut.out; then echo "test_phys: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  [ -s $T/mut.out ] || { echo "test_phys: negative control ($1) did not run"; exit 1; }
  echo "test_phys: negative control ($1) FAILs as required"
}
neg "sum order" $M 's/x \* a0 + y \* a1 + z \* a2/z * a2 + y * a1 + x * a0/'
neg "transposition" $M 's/x \* a4 + y \* a5/x * a1 + y * a5/'
neg "matrix in place" $M '/in place/d'
neg "fourth row" $M 's/d\[15\] = 0.0f;//'
neg "offset sign" $M 's/b\[13\] - a\[13\]/a[13] - b[13]/'
neg "capsule of length 0" $C 's/if (n != 0.0f) k/k/'
neg "constant 1.01" $C 's/1.01f/1.0f/'
neg "thickness" $C 's/r + __builtin_sqrtf(o - dy \* dy) \* t/r + __builtin_sqrtf(o - dy * dy)/'
neg "lower side" $C 's/py < qy ? py : qy/py < qy ? qy : py/'
neg "point sum order" $C 's/m\[13\] + (a \* m\[1\] + c \* m\[5\] + e \* m\[9\])/m[13] + a * m[1] + c * m[5] + e * m[9]/'
neg "box fourth lane" $C 's/b\[7\] = 0.0f + gw/b[7] = 0.0f/'
neg "ray scale" $Q 's/65536.0f/65535.0f/'
neg "root code" $Q 's/== 0xD/== 0xC/'
neg "ray copy" $Q 's/F(q + 0x30 + 4 \* i) = hi/F(q + 0x30 + 4 * i) = lo/'
neg "query byte" $Q '/q + 0x50/d'
neg "walk's scale" $Q 's/w.scale = k/w.scale = s/'
neg "end of the capsule" $V 's/p = s + 8;/p = s + 12;/'
neg "order of the components" $V 's/av <= au/av < au * 0.99f/'
neg "sign of a component" $V 's/cv = -cv/cv = cv/'
neg "steps" $V 's/+ 0.5f) \* back.f/+ 0.5f) * step.f/'
neg "direction along the axis" $V 's/v = 0.0f; u = 1.0f; }/v = 1.0f; u = 0.0f; }/'
neg "steps' rounding" $V 's/(0.05f + (lo \* step.f + 1.0f))/(0.06f + (lo * step.f + 1.0f))/'
neg "normal" $K 's/az \* bx - ax \* bz/ax * bz - az * bx/'
neg "corner sum order" $K 's/m\[13\] + (x \* m\[1\] + y \* m\[5\] + z \* m\[9\])/m[13] + x * m[1] + y * m[5] + z * m[9]/'
neg "side of the triangle" $K 's/d.u & 0x80000000u/0/'
neg "number of vertices" $K 's/n < 4 ? n/n < 5 ? n/'
neg "flagged triangle" $K 's/t_ + 0x17/t_ + 0x16/'
neg "vertex code" $K 's/w.s.u\[3\]/w.s.u[2]/'
