#!/bin/sh
# Host check of small hot-function replacements against the original binary (tools/bin2asm.py + tools/mips2c.py of SLUS_218.46; needs
# ../../orig and the rabbitizer venv, as gamelink): 0x001788D0 (src/game/asm_c/bitset_test_001788D0.cpp), 0x00520C60 (quat_matrix_00520C60.cpp), 0x00392320 (quad_visible_00392320.cpp),
# 0x00521B10 / 0x00528C40 (dc_gfx_policy.c). The memo of
# 0x00521160 (__wrap in src/pvr/dc_gfx_policy.c) runs against a stand-in with the original's inputs (angle halved first, aspect, near, far) and outputs (16 words). Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_hot.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hot: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_hot.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['001788D0', '00521B10', '00392320', '001F9600', '001F9590', '001F9670', '001FA590', '001FA620', '00523180', '00517F30', '0058E2B0']; stub = {'00392A00', '001DA790', '003D5460', '00392730', '00392B20', '003929D0', '00536A40', '00536A10', '00536460', '005395E0'} | {x for x in '00688688 00688AB0 00688A58 00688D68 00688B18 00689188'.split()}   # recording stubs; the software doubles are src/game/asm_c's (run_softfp.sh)
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
printf '%s\n' 'func_001788D0 2 0 0 -' 'func_005182E0 2 0 0 - k' 'func_00521B10 8 0 0 -' 'func_00528C40 0 0 0 -' 'func_00536460 0 1 0 -' 'func_00536A10 1 0 0 -' 'func_00536A40 1 0 0 - k' 'func_00688688 8 1 0 - w' \
  'func_00688A58 8 0 0 a0,a1 w' 'func_00688AB0 8 0 0 a0,a1 w' 'func_00688B18 8 0 0 a0,a1 w' 'func_00688D68 8 0 0 a0,a1 w' 'func_00689188 7 0 0 a0 k' 'func_00516E00 0 1 0 -' 'func_00520C60 2 0 0 - k' 'func_00392320 8 8 0 -' 'func_00392A00 2 0 0 -' 'func_001DA790 3 0 0 -' 'func_003D5460 7 0 0 -' 'func_001F9600 3 0 0 -' 'func_001F9590 3 0 0 -' 'func_001F9670 2 1 0 -' 'func_001FA590 3 0 0 -' 'func_001FA620 3 0 0 -' 'func_00517FD0 2 1 0 - k' 'func_00518000 3 0 0 - k' 'func_00517DB0 3 0 0 - k' 'func_00518040 3 0 0 - k' 'func_005180C0 3 0 0 - k' 'func_00523180 3 0 0 - k' 'func_00517F30 2 0 0 -' 'func_00516E20 0 1 0 - k' 'func_0058E2B0 3 1 0 -' 'func_0054F640 3 0 0 - k' 'func_001F9760 2 0 0 - k' 'func_001F94C0 1 0 0 - k' 'func_00392730 8 8 0 -' 'func_00392B20 2 0 0 -' 'func_003929D0 8 8 0 -' > $T/masks.txt   # rows of build/game/argmask_eff.txt
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
sed -i 's/func_001788D0/orig_001788D0/g' $T/m_001788D0.cpp
sed -i 's/func_00392320/orig_00392320/g' $T/m_00392320.cpp
sed -e 's/func_00521B10/__real_func_00521B10/g' -e 's/func_00528C40/__wrap_func_00528C40/g' $T/m_00521B10.cpp > $T/m_real.cpp   # as linked with --wrap
MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py ../../src/gameplay/s53_func_00520C60.cpp $T/m_q.cpp   # the decomp has the lane masks
sed -i 's/func_00520C60/orig_00520C60/g' $T/m_q.cpp
for a in 001F9600 001F9590 001F9670 001FA590 001FA620 00523180 00517F30 0058E2B0; do sed -i "s/func_$a/orig_$a/g" $T/m_$a.cpp; done
CXX="g++ -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000 -Wl,--unresolved-symbols=report-all"
{ sed -n '/^uint32_t __wrap_func_00521160(/,/^}/p' src/pvr/dc_gfx_policy.c; sed -n '/^#define PW(a)/,/^extern void __real_func_005290F0/p' src/pvr/dc_gfx_policy.c | sed -e '$d' -e 's/^    func_00528C40();/    __wrap_func_00528C40();/'; } > $T/pj.inc
run() {   # run POLICY-PART BITSET OUT [QUAT [QUAD [VEC [GEO]]]]
  { echo '#include <stdint.h>
static int view_2d; static inline float far_cut(float f) { return view_2d ? f : f * 0.6f; }
extern uint32_t __real_func_00521160(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float);'; cat $1; } > $T/pj.c
  sed 's/^    struct { u32 m/    static struct { u32 m/' ${5:-$R} > $T/r.cpp   # its addresses go out in 32 bits: not on the host's stack
  gcc -O2 -w -fno-pie -frounding-math -ffp-contract=off -c -o $T/pj.o $T/pj.c && $CXX -o $T/x tests/asm_c/test_hot.cpp $T/m_*.cpp $SF $2 ${4:-$Q} $T/r.cpp ${6:-$VE} ${7:-$GE} $T/pj.o -lm && $T/x > $3
}
SF="-Isrc/game/asm_c -I$T $(ls src/game/asm_c/softfp_[ademt]*df*.cpp src/game/asm_c/softfp_subdf3*.cpp | grep -v 'fixdf\|cmpdf\|float' | tr '\n' ' ')"
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
Q=src/game/asm_c/quat_matrix_00520C60.cpp
cat src/game/asm_c/vec3_sub_001F9600.cpp src/game/asm_c/vec3_add_001F9590.cpp src/game/asm_c/vec3_scale_001F9670.cpp src/game/asm_c/mat_point_001FA590.cpp src/game/asm_c/mat_dir_001FA620.cpp |
  awk '!/^(#|typedef|struct V)/ || !s[$0]++' > $T/vec.cpp   # the five vector units, their common lines once
VE=$T/vec.cpp
cat src/game/asm_c/normal_matrix_00523180.cpp src/game/asm_c/vec3_normalize_00517F30.cpp src/game/asm_c/points_box_0058E2B0.cpp > $T/geo.cpp   # three more
GE=$T/geo.cpp
R=src/game/asm_c/quad_visible_00392320.cpp
B=src/game/asm_c/bitset_test_001788D0.cpp
if ! run $T/pj.inc $B $T/out; then cat $T/out; exit 1; fi
cat $T/out
neg() {   # neg NAME FILE SED-EXPR
  sed "$3" $2 > $T/mut.cpp
  if cmp -s $2 $T/mut.cpp; then echo "test_hot: negative control ($1) did not apply"; exit 1; fi
  if [ $2 = $GE ]; then set -- "$1" $T/pj.inc $B $Q $R $VE $T/mut.cpp; elif [ $2 = $VE ]; then set -- "$1" $T/pj.inc $B $Q $R $T/mut.cpp; elif [ $2 = $R ]; then set -- "$1" $T/pj.inc $B $Q $T/mut.cpp; elif [ $2 = $Q ]; then set -- "$1" $T/pj.inc $B $T/mut.cpp; elif [ $2 = $B ]; then set -- "$1" $T/pj.inc $T/mut.cpp; else set -- "$1" $T/mut.cpp $B; fi
  rm -f $T/mut.out   # else a mutant that does not build counts as failed on the file of the one before
  if run $2 $3 $T/mut.out $4 $5 $6 $7; then echo "test_hot: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  [ -s $T/mut.out ] || { echo "test_hot: negative control ($1) did not run"; exit 1; }
  echo "test_hot: negative control ($1) FAILs as required"
}
neg "bit number" $B 's/i & 31/i \& 15/'
neg "words pointer" $B 's/t + 8/t + 4/'
neg "projection without the aspect in its key" $T/pj.inc 's/(pj\[i\].k\[0\] ^ k.u\[0\]) | //'
neg "projection without the near plane in its key" $T/pj.inc 's/(pj\[i\].k\[1\] ^ k.u\[1\]) | //'
neg "projection without the far plane in its key" $T/pj.inc 's/(pj\[i\].k\[2\] ^ k.u\[2\]) | //'
neg "projection without the angle in its key" $T/pj.inc 's/ | (pj\[i\].k\[3\] ^ k.u\[3\])//'
neg "projection far plane uncut" $T/pj.inc 's/far_cut(f14)/f14/'
neg "projection 15 words" $T/pj.inc 's/o\[j\] = pj\[i\].m\[j\];/if (j != 15) o[j] = pj[i].m[j];/'
for i in 0 1 2 3 4 5 6 7 8 9 10; do neg "clip planes without input $i in the key" $T/pj.inc "s/j < 11 \&\& cp\[i\].k\[j\] == k\[j\]; j++/j < 11 \&\& (cp[i].k[j] == k[j] || j == $i); j++/"; done
neg "clip planes 15 words" $T/pj.inc 's/for (j = 0; j < 16; j++) PW(0x0089C0A0u + 4u \* j) = cp/for (j = 0; j < 15; j++) PW(0x0089C0A0u + 4u * j) = cp/'
for i in 0 1 2 3; do neg "depth constants without word $i in the key" $T/pj.inc "s/dk\[i\].k\[$i\] == k\[$i\]/1/"; done
neg "depth constant sign" $T/pj.inc 's/nb = db ^ 0x8000000000000000ull/nb = db/'
neg "matrix words left" $T/pj.inc 's/PW(0x0089C718u) = 0x3F800000u;//'
neg "mode not stored" $T/pj.inc 's/PW(0x00873CD0u) = mode;//'
neg "quaternion sign" $Q 's/D2(w \* z, nx \* y)/D2(w * z, px * y)/'
neg "quaternion zero sign" $Q 's/D2(zz, zy)/0.0f/'
neg "quaternion diagonal" $Q 's/D2(nx \* x, pz \* z) + 1.0f/1.0f + D2(nx * x, pz * z) * 1.0000001f/'
neg "quaternion w sign of zero" $Q 's/w = 0.0f + s\[3\]/w = s[3]/'
neg "corner order" $R 's/i == 1 || i == 2 ? -h : h/i == 1 || i == 3 ? -h : h/'
neg "width sign" $R 's/i < 2 ? -w : w/i < 1 ? -w : w/'
neg "player points" $R 's/i ? 0xF0 : 0x100/i ? 0x100 : 0xF0/'
neg "state 1 answer" $R 's/0x00890DD8u) == 1)/0x00890DD8u))/'
neg "corner matrix" $R 's/func_001DA790(P(&s.c\[i\]), P(s.m)/func_001DA790(P(\&s.c[i]), P(\&s.a)/'
neg "vector difference" $VE 's/a->y - b->y/b->y - a->y/'
neg "vector sum" $VE 's/a->z + b->z/a->z + b->y/'
neg "vector scale" $VE 's/a->x \* f/a->x/'
neg "point sum order" $VE 's/m\[13\] + (m\[5\] \* q + m\[1\] \* p + m\[9\] \* r)/m[13] + m[5] * q + m[1] * p + m[9] * r/'
neg "direction sum order" $VE 's/x = m\[4\] \* q + m\[0\] \* p/x = m[4] * q + m[8] * p/'
neg "vector table word" $VE 's/0x0084A2C0u/0x0084A2D0u/'
neg "cofactor sign" $GE 's/c\[7\] = ay \* cx - cy \* ax/c[7] = cy * ax - ay * cx/'
neg "transposition" $GE 's/o\[i\] = r \* q; o\[3 + i\] = s \* q/o[i] = s * q; o[3 + i] = r * q/'
neg "row of length 0" $GE 's/0x7F7FFFFFu/0x7F800000u/'
neg "normal matrix fourth row" $GE 's/d\[13\] = w\[1\]/d[13] = 0.0f/'
neg "length sum order" $GE 's/s = y \* y + x \* x + z \* z/s = z * z + x * x + y * y/'
neg "null vector answer" $GE 's/d\[2\] = 0.0f; return 0;/d[2] = 0.0f; return 1;/'
neg "box upper bound" $GE 's/if (hy <= y) hy = y;/if (hx <= y) hy = y;/'
neg "empty box" $GE 's/0x7F7FFFEEu/0x7F7FFFFFu/'
neg "box growth" $GE 's/b\[3\] = 0.0f - g/b[3] = 0.0f/'
