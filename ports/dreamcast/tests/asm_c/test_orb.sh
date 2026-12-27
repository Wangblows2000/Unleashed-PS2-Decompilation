#!/bin/sh
# Host check of the native experience orbs (src/platform/dc_orb.c) against bin2asm + mips2c of the originals 003D32F0 / 003D2BD0 and all they call
# (tests/asm_c/test_orb.cpp).  Negative controls must FAIL.   usage (from ports/dreamcast): sh tests/asm_c/test_orb.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_orb: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_orb.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['003D32F0', '003D2BD0']
stub = {'000DAB50', '00525660', '00525710', '00527F50', '00528130', '00527EB0', '000DA6D0', '000DA3B0', '005256E0', '00526050', '005267A0',
        '0051E4E0', '00536840', '0024EFD0', '0024F030', '002C5C30', '001F2790', '00539F80'}
dsrc = {'005188A0': 's171_func_005188A0', '005182E0': 's171_func_005182E0', '005184C0': 'Matrix4_Multiply_005184C0',
        '00518310': 't87_func_00518310', '00520C30': 't35_func_00520C30'}   # VU0 macro code: bin2asm prints it without masks
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    if a in dsrc: src = open(f'../../src/gameplay/{dsrc[a]}.cpp').read()
    else: src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
print('test_orb: originals', ' '.join(sorted(seen)))
EOF
python3 - $T <<'EOF'
import sys
n = {'003D32F0': (1, 0), '003D2BD0': (1, 1), '00518310': (2, 0), '005182E0': (2, 0), '00520C30': (1, 0), '000DAB50': (1, 0), '00525660': (1, 0), '00525710': (4, 0), '00527F50': (4, 0),
     '00528130': (1, 0), '00527EB0': (1, 0), '000DA6D0': (4, 0), '000DA3B0': (1, 0), '005256E0': (2, 0), '00526050': (4, 0), '005267A0': (0, 0), '00525F00': (1, 0),
     '0024EFD0': (0, 1), '0024F030': (0, 1), '002C5C30': (4, 0), '001F2790': (6, 0), '00537F00': (5, 0), '00537B60': (2, 0), '00516E00': (0, 1)}
open(sys.argv[1] + '/masks.txt', 'w').write(''.join(f'func_{a} {i} {f} 0 -\n' for a, (i, f) in n.items()))
EOF
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_orb.cpp
# the packet writer of dc_particle.c; its other functions are not reached
$CXX -x c -O2 -Isrc -Isrc/platform -ffunction-sections -c -o $T/p.o src/platform/dc_particle.c
build() {
  $CXX -x c -O2 -Isrc -Isrc/platform -c -o $T/n.o $1
  $CXX -Wl,-Ttext-segment=0x58000000 -Wl,--gc-sections -o $2 $T/h.o $T/m_*.o $T/n.o $T/p.o
}
build src/platform/dc_orb.c $T/t; $T/t ${N:-6000} picture
# every point of the trail by itself: the original's packets to the bit
S=$T/all.c
sed -e 's/^#define SMALL 1.0f /#define SMALL -9.0f /' -e 's/^#define EDGE 1.25f /#define EDGE 1e30f /' -e 's/^#define NEAR 6$/#define NEAR 99/' -e 's/u->top <= 128.0f \* u->one/u->top <= -1.0f/' src/platform/dc_orb.c > $S
[ $(diff src/platform/dc_orb.c $S | grep -c '^>') = 4 ] || { echo "test_orb: the thinning is not off"; exit 1; }
build $S $T/t; $T/t ${N:-6000}
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_orb: negative control ($1) did not apply"; exit 1; fi
  build $T/mut.c $T/m
  if ! $T/m 3000 > $T/mut.out; then echo "test_orb: negative control ($1) FAILs as required"
  else echo "test_orb: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "product order" 's/((p\[0\] \* C\[l\] + p\[1\] \* C\[4 + l\]) + p\[2\] \* C\[8 + l\])/(p[0] * C[l] + (p[1] * C[4 + l] + p[2] * C[8 + l]))/'
neg "eye plane" 's/wide + q\[3\] <= 0.0f/wide + q[3] <= 1.0f/'
neg "fade" 's/F(e + 0x180) < tenth/F(e + 0x180) < 0.05f/'
neg "colour" 's/((b + 1) >> 1) << 16/(b >> 1) << 16/'
neg "tag left open" 's/^        pt_many_close(&run.many);//'
neg "ray left out" 's/if (hit \&\& !(v\[1\] < 0.0f)) continue;/if (hit) continue;/'
neg "trail" 's/j > 0; j--/j > 1; j--/'
neg "early return" 's/b\[0x1C9\] = 3; return 0; }/b[0x1C9] = 3; continue; }/'
neg "homing" 's/if (hit \&\& !(t < 1.25f))/if (hit \&\& !(t < 1.5f))/'
