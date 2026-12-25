#!/bin/sh
# Host check of physics replacements against the original binary, as test_phys.sh: 0x0059F660 (src/game/asm_c/triangle_ray_0059F660.cpp),
# 0x0058E520 (mesh_triangle_0058E520.cpp), 0x00592BF0 (tree_ray_00592BF0.cpp), 0x0055C830 (child_pairs_0055C830.cpp); callees and computed
# calls recorded, the original's 0x54F7E0 translated too. Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_phys2.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_phys2: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_phys2.XXXXXX); trap 'rm -rf $T' EXIT
printf '%s\n' 'func_0059F660 4 0 0 - k' 'func_0058E520 3 0 0 -' 'func_00592BF0 4 8 0 -' 'func_0055C830 8 8 0 -' 'func_0054F7E0 3 0 0 - k' 'func_0054D210 3 0 0 - k' 'func_00630DD0 6 8 0 -' 'func_00552AF0 8 8 0 -' > $T/masks.txt   # rows of build/game/argmask_eff.txt
L="0059F660 0058E520 00592BF0 0055C830 0054F7E0"
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_$a/orig_$a/g" -e 's/func_0054F7E0/orig_0054F7E0/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
done
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math"
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
$CXX -c -o $T/h.o tests/asm_c/test_phys2.cpp; for a in $L; do $CXX -c -o $T/m_$a.o $T/m_$a.cpp; done
R=src/game/asm_c/triangle_ray_0059F660.cpp S=src/game/asm_c/mesh_triangle_0058E520.cpp Q=src/game/asm_c/tree_ray_00592BF0.cpp K=src/game/asm_c/child_pairs_0055C830.cpp
run() { sed 's/^    struct { u32 c/    static struct { u32 c/' $3 > $T/q.cpp; sed 's/^    struct { f32 m/    static struct { f32 m/' $4 > $T/k.cpp; $CXX -o $T/x $T/*.o $1 $2 $T/q.cpp $T/k.cpp -lm && timeout 100 $T/x; }   # static: its addresses go out in 32 bits
run $R $S $Q $K
neg() {   # neg NAME FILE SED-EXPR
  sed "$3" $2 > $T/mut.cpp; if cmp -s $2 $T/mut.cpp; then echo "test_phys2: negative control ($1) did not apply"; exit 1; fi
  r=$R s=$S q=$Q k=$K; case $2 in $R) r=$T/mut.cpp;; $S) s=$T/mut.cpp;; $Q) q=$T/mut.cpp;; *) k=$T/mut.cpp;; esac
  if run $r $s $q $k > $T/mut.out; then echo "test_phys2: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  [ -s $T/mut.out ] || { echo "test_phys2: negative control ($1) did not run"; exit 1; }
  echo "test_phys2: negative control ($1) FAILs as required"
}
neg "ray from the plane" $R 's/ && (a != 0.0f || b == 0.0f)//'
neg "nearer hit kept" $R 's/if (!(k < o\[4\])) goto miss;//'
neg "tolerance" $R 's/-1e-4f/0.0f/'
neg "edge 1" $R 's/(ay \* bz - az \* by) \* nx/(ay * bz) * nx/'
neg "edge 2" $R 's/by \* cz - bz \* cy/by * cz + bz * cy/'
neg "edge 3" $R 's/cy \* az - cz \* ay/cy * az/'
neg "normal's side" $R 's/a <= 0.0f/a < 0.0f || a > 0.0f/'
neg "normal's fourth lane" $R 's/w = -w;//'
neg "length order" $R 's/ny \* ny + nx \* nx + nz \* nz;/nz * nz + ny * ny + nx * nx;/'
neg "key depth" $R 's/8 + ((u32/9 + ((u32/'
neg "material" $S 's/row + 0xC/row + 8/'
neg "type" $S 's/t\[3\] = 5/t[3] = 4/'
neg "corner size" $S 's/r\[k\] \* 16/r[k] * 12/'
neg "tail" $S 's/d\[0\] = d\[1\] = d\[2\] = d\[3\] = 0;//'
neg "container" $Q 's/c ? c + 0x10 : 0/c + 0x10/'
neg "input" $Q 's/w.c\[2\] = W(in + 8)/w.c[2] = in/'
neg "query start" $Q 's/w.q\[17\] = 0;//'
neg "sweep's sign" $K 's/if (0.0f <= d) hi = d;//'
neg "sweep's low side" $K 's/if (!(0.0f < d)) lo = d;//'
neg "sweep's matrix" $K 's/x \* m\[0\] + y \* m\[1\]/x * m[1] + y * m[0]/'
neg "box margin" $K 's/(in + 4))/(in + 8))/'
neg "filter" $K 's/if (!w.ok) continue;//'
neg "type row" $K 's/<< 5;/<< 4;/'
neg "body's parent" $K 's/w.body\[3\] = b;//'
neg "key" $K 's/w.body\[1\] = \*k;//'
neg "key memory" $K 's/& 0x3FFFFFFFu) << 2/\& 0x3FFFFFFFu)/'
neg "own key memory" $K 's/if (!(w.keys.cap & 0x80000000u))//'
