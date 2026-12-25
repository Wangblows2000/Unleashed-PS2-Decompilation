#!/bin/sh
# Host check of the Havok pose natives (src/platform/dc_hkpose.c) against the original binary: tools/bin2asm.py +
# tools/mips2c.py of SLUS_218.46 (needs ../../orig and the rabbitizer venv, as gamelink) side by side with the native code
# (tests/asm_c/test_hkpose.cpp).  usage (from ports/dreamcast): sh tests/asm_c/test_hkpose.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkpose: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
T=$(mktemp -d ${TMPDIR:-/tmp}/test_hkpose.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['00543E90', '00542890', '00545270', '0054D6C0', '0025E800', '0025E3F0', '002602E0', '005432C0', '0054D3C0', '005436F0', '00260250', '005447E0']
stub = {'005184C0', '0051E430', '000D94E0', '0051D960', '0052CA90', '005239A0', '0054DA20', '0067B488', '00681890'}   # recording stubs in the harness
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -Wl,-Ttext-segment=0x58000000 \
    -Wl,--defsym=__real_func_0025E3F0=func_0025E3F0 -Wl,--defsym=__real_func_005447E0=func_005447E0 -o $T/t tests/asm_c/test_hkpose.cpp $T/m_*.cpp -x c src/platform/dc_hkpose.c -lpthread
$T/t
