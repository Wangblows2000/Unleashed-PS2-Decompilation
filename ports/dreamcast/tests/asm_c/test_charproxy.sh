#!/bin/sh
# Host equality run of the character proxy natives (src/game/asm_c/proxy_*.cpp: 0x2100B0, 0x2103B0, 0x20FDF0, 0x20F630, 0x2106B0, 0x211A00) against the
# translation of the original. The collision queries, the solver, the listeners and the heap are stand-ins that record what they get.
# usage (from ports/dreamcast): sh tests/asm_c/test_charproxy.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_charproxy: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_charproxy.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
O='002100B0 002103B0 0020FDF0 0020F630 002106B0 00211A00 00210010 002105C0'
$PY - $T $O <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; todo = sys.argv[2:]
stub = '002130D0 00213140 002131D0 00213050 005483E0 005484A0 00552AF0 00552630 00587870 005B1620 002125B0 001FDD40 00212420 005F38B0 005F38C0 0054A410 0054A4D0 00211550 001FDBB0 00688688 00539590'.split()
M = {}
for l in '''002100B0 3 1 0 -
002103B0 4 1 0 -
0020FDF0 3 0 0 -
0020FEE0 3 0 0 -
0020FF60 3 0 0 - k
00210000 1 0 0 -
00210010 2 0 0 -
002105C0 5 0 0 -
0020F630 3 0 0 -
002106B0 4 1 0 -
00211A00 4 1 0 -
001F1180 2 0 0 -
001F11E0 2 0 0 -
001F12D0 1 0 0 -
001F17F0 1 0 0 -
001F94C0 1 0 0 -
001F9670 2 1 0 -
001F9760 2 0 0 -
0016F6D0 2 1 0 -
00517FD0 2 1 0 -
000DB420 3 0 0 -
001FACF0 1 0 0 -
00213020 1 0 0 -
002113D0 2 0 0 -
002113F0 3 0 0 -
00211480 1 1 0 -
002114A0 2 0 0 -
002114E0 3 0 0 -
00211530 2 0 0 -
00211390 1 0 0 -
00211290 1 0 0 -
002123E0 1 0 0 -
0020FDB0 1 0 0 -
001FDC70 2 0 0 -
002112D0 2 0 0 -
002111D0 2 0 0 -
00212320 2 0 0 -
00539590 2 0 0 a0,a1
00688688 0 1 0 - w
002130D0 2 0 0 -
00213140 2 0 0 -
002131D0 2 0 0 -
00213050 3 0 0 -
005483E0 3 0 0 -
005484A0 2 0 0 -
00552AF0 4 0 0 -
00552630 3 0 0 -
00587870 1 0 0 -
005B1620 2 0 0 -
002125B0 2 1 0 -
001FDD40 2 0 0 -
00212420 2 0 0 -
005F38B0 0 0 0 -
005F38C0 0 0 0 -
0054A410 1 0 0 -
0054A4D0 1 0 0 -'''.split('\n'): a, n = l.split(' ', 1); M[a] = f'func_{a} {n}'
M['c2'] = 'func_00211550 1 0 0 -'; M['c3'] = 'func_001FDBB0 2 0 0 -'
seen = set()
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    s = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(s); todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', s)
print('functions:', len(seen), 'without a mask:', sorted(seen - set(M)))
open(f'{T}/masks.txt', 'w').write('\n'.join(M.values()) + '\n')
EOF
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  for a in $O; do sed -i "s/func_$a/orig_$a/g" $o; done
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
for f in src/game/asm_c/proxy_*.cpp; do sed -E 's/^( +)(Collector|Solver|Solved|Arr|CastIn) /\1static \2 /' $f > $T/n_${f##*/}; done   # their addresses go out in 32 bits
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
$CXX -o $T/x tests/asm_c/test_charproxy.cpp $T/m_*.cpp $T/n_*.cpp src/game/asm_c/softfp_extendsfdf2_00688688.cpp -lm
timeout 60 $T/x
