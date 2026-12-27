#!/bin/sh
# Host check of the capsule natives src/game/asm_c/capsule_{tri_006331D0,tri_00566950,gap_00632E60,pair_00564CC0}.cpp against the original
# binary (bin2asm + mips2c, callees 0x632370, 0x634760, 0x634C50 translated too). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_capsule.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_capsule: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_capsule.XXXXXX); trap 'rm -rf $T' EXIT
L="006331D0 00566950 00632E60 00564CC0 00632370 00634760 00634C50"
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_00\(6331D0\|566950\|632E60\|564CC0\|632370\|634760\|634C50\)/orig_00\1/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
done
CXX="g++ -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math"
$CXX -c -o $T/h.o tests/asm_c/test_capsule.cpp; for a in $L; do $CXX -c -o $T/m_$a.o $T/m_$a.cpp; done
N="capsule_tri_006331D0 capsule_tri_00566950 capsule_gap_00632E60 capsule_pair_00564CC0"
for n in $N; do $CXX -Wall -c -o $T/n_$n.o src/game/asm_c/$n.cpp; done
$CXX -o $T/x $T/*.o -lm; $T/x ${1:-400000}
neg() {   # neg NAME UNIT SED-EXPR
  sed "$3" src/game/asm_c/$2.cpp > $T/mut.cpp; if cmp -s src/game/asm_c/$2.cpp $T/mut.cpp; then echo "test_capsule: negative control ($1) did not apply"; exit 1; fi
  mkdir -p $T/k; mv $T/n_$2.o $T/k/; $CXX -c -o $T/mut.o $T/mut.cpp; $CXX -o $T/y $T/*.o -lm; mv $T/k/n_$2.o $T/; rm $T/mut.o
  if timeout 60 $T/y 200000 > $T/mut.out; then echo "test_capsule: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_capsule: negative control ($1) FAILs as required"
}
neg "end of an edge" capsule_tri_006331D0 's/ct_from\[3\] = {4, 8, 0}/ct_from[3] = {4, 0, 8}/'
neg "end met" capsule_tri_006331D0 's/if (!one \&\& (ends/if (one \&\& (ends/'
neg "way over an edge" capsule_tri_006331D0 's/e3 < 0.0f ? ei : -ei/e3 < 0.0f ? -ei : ei/'
neg "nearest of the edges" capsule_tri_006331D0 's/o\[7\] <= keep\[7\]/o[7] >= keep[7]/'
neg "side of the face" capsule_tri_006331D0 's/(up ? rb : -rb) - g/(up ? -rb : rb) - g/'
neg "plane test" capsule_tri_00566950 's/lim < g \&\& lim < h/lim < g || lim < h/'
neg "nearer contact" capsule_tri_00566950 's/w.o\[7\] < w.o\[15\]/w.o[7] > w.o[15]/'
neg "kept answer: tolerance" capsule_tri_00566950 's/if (e->none ? tol <= e->tol : .*) {$/{/'
neg "kept answer: larger tolerance, none before" capsule_tri_00566950 's/e->none ? tol <= e->tol :/e->none ? 1 :/'
neg "kept answer: triangle" capsule_tri_00566950 's/ MEMO_W(v\[4\]);//'
neg "kept answer: place of the body" capsule_tri_00566950 's/i < 4; i++, m += 4/i < 3; i++, m += 4/'
neg "kept answer: radii" capsule_tri_00566950 's/ MEMO_W(r\[0\]);//'
neg "kept answer: segment" capsule_tri_00566950 's/ MEMO_W(p\[4\]);//'
neg "normal across" capsule_gap_00632E60 's/k = least/k = 0/'
neg "bodies" capsule_pair_00564CC0 's/w.ab\[0\] = a; w.ab\[1\] = b;/w.ab[0] = b; w.ab[1] = a;/'
echo "test_capsule: PASS"
