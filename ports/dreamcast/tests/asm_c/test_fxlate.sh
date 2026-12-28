#!/bin/sh
# Host check of the effects whose nodes are set up and stepped only when drawn (src/platform/dc_particle.c, dc_emit_late / dc_emit_now in
# src/game/asm_c/emit_00102DC0.cpp) against bin2asm + mips2c of the original update, which does everything at once.  Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_fxlate.sh [effects]   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_fxlate: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_fxlate.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOP'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['001054A0']
stub = {'000D6BD0', '000D6C10', '00108500', '00680488', '0067B358', '0067B4B8', '00516E00'}
dsrc = {'005188A0': 's171_func_005188A0', '00518850': 's171_func_00518850', '005182E0': 's171_func_005182E0', '00518750': 't60_func_00518750',
        '00518650': 't45_func_00518650', '005186D0': 't60_func_005186D0'}   # VU0 macro code: bin2asm prints it without masks
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    if a in dsrc: src = open(f'../../src/gameplay/{dsrc[a]}.cpp').read()
    else: src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
print('test_fxlate: originals', ' '.join(sorted(seen)))
EOP
cat > $T/masks.txt <<'EOF2'
func_000D6BD0 1 0 0 -
func_000D6C10 1 0 0 -
func_00108500 1 0 0 -
func_00680488 0 0 0 -
func_0067B358 0 1 0 - k
func_0067B4B8 0 2 0 - k
func_0067B090 0 1 0 - k
func_00516E00 0 1 0 - k
func_00516E20 0 1 0 -
func_00102DC0 4 0 0 -
func_00104DB0 1 0 0 -
func_00104E30 2 0 0 -
func_001053F0 2 0 0 - k
func_001054A0 4 0 0 -
func_00520C30 1 0 0 -
func_005187D0 5 0 0 - k
func_005189D0 3 0 0 - k
func_00518850 2 3 0 - k
EOF2
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
CXX="g++ -I$T -Isrc/game/asm_c -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_fxlate.cpp
P=src/platform/dc_particle.c; E=src/game/asm_c/emit_00102DC0.cpp
build() {   # build PARTICLE EMIT OUT
  $CXX -x c -O2 -Isrc/platform -c -o $T/p.o $1
  $CXX -O2 -Dfunc_00102DC0=nat_00102DC0 -c -o $T/e.o $2
  $CXX -Wl,-Ttext-segment=0x58000000 -o $3 $T/h.o $T/m_*.o $T/p.o $T/e.o -lm
}
build $P $E $T/t; $T/t "$@"
neg() {   # neg NAME p|e SED-EXPR
  cp $P $T/mp.c; cp $E $T/me.cpp
  if [ $2 = p ]; then sed -i "$3" $T/mp.c; else sed -i "$3" $T/me.cpp; fi
  if cmp -s $P $T/mp.c && cmp -s $E $T/me.cpp; then echo "test_fxlate: negative control ($1) did not apply"; exit 1; fi
  build $T/mp.c $T/me.cpp $T/m
  if ! timeout 60 $T/m 300 > $T/mut.out 2>&1; then echo "test_fxlate: negative control ($1) FAILs as required"
  else echo "test_fxlate: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "first age" p 's/int32_t age = now - (int32_t)(late \& ~UNBORN)/int32_t age = now - (int32_t)(late \& ~UNBORN) + 1/'
neg "set-up at the end of the emitters" p 's/if (LATE(n) \& UNBORN) pt_settle(fx, n);/;/'
neg "emitter of the node" p 's/W(fx + 0x10) + W(n + 0x144) \* 0xBE0u/W(fx + 0x10)/'
neg "count of a new node" p 's/ ? UNBORN : 0;/ ? UNBORN + 1 : 0;/'
neg "word of a node set up at once" p 's/LATE(n) = dc_emit_late(n, W(fx + 0x10) + off, a1, a2) ? UNBORN : 0;/if (dc_emit_late(n, W(fx + 0x10) + off, a1, a2)) LATE(n) = UNBORN;/'
neg "matrix" e 's/W(top + 4 \* i) = k.m\[i\];//'
neg "matrix put back" e 's/W(top + 4 \* i) = m\[i\];/;/'
neg "first vector" e 's/k->a2\[i\] = F(a2 + 4 \* i)/k->a2[i] = F(a3 + 4 * i)/'
neg "second vector" e 's/k->a3\[i\] = F(a3 + 4 \* i)/k->a3[i] = F(a2 + 4 * i)/'
neg "rate" e 's/W(0x00870A24u + 4 \* i) = k.rate\[i\];//'
neg "rate put back" e 's/W(0x00870A24u + 4 \* i) = r\[i\];/;/'
neg "generator put back" e 's/^    \*STATE = v;$//'
neg "numbers on a circle" e 's/? 6 + one/? 7/'
neg "numbers of a cone" e 's/? 8 + one/? 9/'
neg "numbers before the lifetime" e 's/n \* each + 3/n * each + 2/'
neg "numbers of a stage" e 's/10 \* (u32)parts/9 * (u32)parts/'
neg "numbers of the texture" e 's/(W(p + 0x310) ? 1 : 2)/2/'
neg "generator steps" e 's/c = c \* a + c; a = a \* a;/a = a * a; c = c * a + c;/'
