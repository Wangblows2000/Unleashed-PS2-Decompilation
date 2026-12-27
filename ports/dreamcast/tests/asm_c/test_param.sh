#!/bin/sh
# Host equality run of the parameter natives 0x00167510 and 0x00167660 (src/game/asm_c/param*) against the translation of the original
# binary with its real type test and type function. Wrong versions must fail.  usage (from ports/dreamcast): sh tests/asm_c/test_param.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_param: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_param.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['00167510', '00167660', '00192690']; stub = {'00681230', '000D15C0'}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    s = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(s); todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', s)
EOF
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}; MIPS2C_TRACE=0 python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  sed -i 's/func_00167510/orig_00167510/g; s/func_00167660/orig_00167660/g' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
$CXX -c -o $T/h.o tests/asm_c/test_param.cpp
for f in $T/m_*.cpp; do $CXX -c -o ${f%.cpp}.o $f; done
run() { $CXX -I$1 -o $T/x $T/h.o $T/m_*.o $1/param_float_00167510.cpp $1/any_float_00167660.cpp && timeout 60 $T/x; }
run src/game/asm_c
neg() {   # NAME FILE SED
  rm -rf $T/n; mkdir $T/n; cp src/game/asm_c/param.h src/game/asm_c/param_float_00167510.cpp src/game/asm_c/any_float_00167660.cpp $T/n; sed -i "$3" $T/n/$2
  if cmp -s $T/n/$2 src/game/asm_c/$2; then echo "test_param: wrong version ($1) did not apply"; exit 1; fi
  if run $T/n > /dev/null 2>&1; then echo "test_param: the wrong version ($1) passed"; exit 1; else echo "test_param: wrong version ($1) seen"; fi
}
neg "first of equal keys" param.h 's/W(n + 0xC) < key/W(n + 0xC) <= key/'
neg "factor from the first set" param_float_00167510.cpp 's/set_find(at + 0x14, key)/set_find(set + 0x14, key)/'
neg "factor searched from the set that has the key" param_float_00167510.cpp 's/up_find(set, by, &at)/up_find(at, by, \&at)/'
neg "type not looked at" param.h 's/!h || W(h) != 0x0084C4A0u/!h/'
