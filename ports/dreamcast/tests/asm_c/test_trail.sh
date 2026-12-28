#!/bin/sh
# Host check of the native trail builder (src/platform/dc_trail.c, func_003F96B0) against bin2asm + mips2c of the original (tests/asm_c/test_trail.cpp).
# Negative controls must FAIL. usage (from ports/dreamcast): sh tests/asm_c/test_trail.sh [CASES]
set -e
cd "$(dirname "$0")/../.."; N=${1:-3000}
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_trail: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_trail.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['003F96B0']
stub = {'00525EF0', '00509170', '00539F80', '00509500', '005096A0', '005256E0', '00528130', '00527EB0', '00525660', '00526050', '005265A0', '005267A0', '0067EB10'}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
printf 'func_001F94D0 1 1 0 - k\nfunc_00517FD0 2 1 0 - k\nfunc_001F9510 3 1 0 - k\nfunc_0016F6E0 2 1 0 - k\nfunc_001F9670 2 1 0 - k\nfunc_003F96B0 8 8 0 -\n' > $T/masks.txt
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_trail.cpp
build() { $CXX -x c -O2 -c -o $T/n.o $1; $CXX -Wl,-Ttext-segment=0x58000000 -o $2 $T/h.o $T/m_*.o $T/n.o; }
S=src/platform/dc_trail.c
build $S $T/t; $T/t $N
for m in 's/if (i == 1) d\[j\]/if (i == 2) d[j]/' 's/i || runs ? w/i ? w/' 's/if (runs) way = way + own;//' 's/i \&\& i == n - 1 ? c/i == n - 1 ? c/' 's/(at - 1) \& 0x3F) {/(at - 1) \& 0x7F) {/'; do
  sed "$m" $S > $T/mut.c; cmp -s $S $T/mut.c && { echo "test_trail: control not applied: $m"; exit 1; }
  build $T/mut.c $T/m; if $T/m $N > $T/mut.out; then echo "test_trail: control passes: $m"; exit 1; fi
done
echo "test_trail: PASS"
