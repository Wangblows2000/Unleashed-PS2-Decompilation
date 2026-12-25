#!/bin/sh
# Host check of animation replacements against the original binary, as test_phys2.sh: 0x00542890 (src/game/asm_c/anim_control_00542890.cpp; the
# listeners recorded), 0x00545270 (pose_bone_00545270.cpp), 0x0054F640 (mat_apply_0054F640.cpp). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_anim.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_anim: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_anim.XXXXXX); trap 'rm -rf $T' EXIT
printf '%s\n' 'func_00542890 8 8 0 -' 'func_00545270 4 0 0 -' 'func_0054F640 3 0 0 - k' > $T/masks.txt   # rows of build/game/argmask_eff.txt
L="00542890 00545270 0054F640"
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_$a/orig_$a/g" -e 's/s32 t = (s32)\(f[0-9]*\);/s32 t = h_ftrc(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned); extern "C" int h_ftrc(float);' $T/m_$a.cpp
done
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math"
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
$CXX -c -o $T/h.o tests/asm_c/test_anim.cpp; for a in $L; do $CXX -c -o $T/m_$a.o $T/m_$a.cpp; done
A=src/game/asm_c/anim_control_00542890.cpp B=src/game/asm_c/pose_bone_00545270.cpp M=src/game/asm_c/mat_apply_0054F640.cpp
run() { $CXX -o $T/x $T/*.o $1 $2 $3 -lm && timeout 100 $T/x $4; }
run $A $B $M 200000
neg() {   # neg NAME FILE SED-EXPR
  sed "$3" $2 > $T/mut.cpp; if cmp -s $2 $T/mut.cpp; then echo "test_anim: negative control ($1) did not apply"; exit 1; fi
  a=$A b=$B m=$M; case $2 in $A) a=$T/mut.cpp;; $B) b=$T/mut.cpp;; *) m=$T/mut.cpp;; esac
  if run $a $b $m 30000 > $T/mut.out; then echo "test_anim: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  [ -s $T/mut.out ] || { echo "test_anim: negative control ($1) did not run"; exit 1; }
  echo "test_anim: negative control ($1) FAILs as required"
}
neg "endless length" $A 's/FFFFDCp127/FFFFFEp127/'
neg "crop" $A 's/ - c->tail - head/ - head/'
neg "length below 0" $A 's/if (!(0.0f <= len)) len = 0.0f;//'
neg "time below 0" $A 's/if (t < 0.0f) t = 0.0f;//'
neg "loop at the end" $A 's/if (len < t)/if (len <= t)/'
neg "rest of a loop" $A 's/if (t <= 0.0f) t = 0.0f;/if (t <= 0.0f) t = len;/'
neg "backward loop" $A 's/whole(-t \/ len) + 1/whole(-t \/ len)/'
neg "loops down" $A 's/loops = -n;/loops = n;/'
neg "limit" $A 's/(u32)lim + 1/(u32)lim/'
neg "limit's speed" $A 's/{ t = len; c->speed = 0.0f; }/t = len;/'
neg "ease's rate" $A 's/__builtin_fabsf(dt)/dt/'
neg "ease's end" $A 's/c->state ? 3 : 1/1/'
neg "curve" $A 's/c->state < 2 ? 0 : 1/0/'
neg "sum of the curve" $A 's/k0 + (q3 + q2 + u/k0 + q3 + q2 + (u/'
neg "listener's slot" $A 's/< 2 ? 0x10 : 0x14/== 1 ? 0x10 : 0x14/'
neg "time a listener sets" $A 's/t = c->time;$/;/'
neg "root" $B 's/fl\[i\] &= ~2;//'
neg "marks" $B 's/fl\[i\] &= ~10;/fl[i] \&= ~8;/'
neg "way down" $B 's/fl\[i\] |= 8;//'
neg "fourth lane" $B 's/ + 0.0f \* w;/;/'
neg "rotation order" $B 's/w \* bx + bw \* x/bw * x + w * bx/'
neg "w's sum" $B 's/w \* bw - (x \* bx + y \* by + z \* bz)/w * bw - x * bx - y * by - z * bz/'
neg "scale" $B 's/k < 12/k < 11/'
neg "sum order" $M 's/a += z \* \*m++; b/a = a + 0.0f + z * m[-7]; m++; b/'
neg "in place" $M 's/f32 a = \*m++,/d[3] = 0; f32 a = *m++,/'
