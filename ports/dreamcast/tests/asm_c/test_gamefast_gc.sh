#!/bin/sh
# Host check of the gamecut stream's native exact replacements (src/platform/dc_gamefast_gc.c) against the original
# binary: each original and its call closure = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and
# the rabbitizer venv, as gamelink), run side by side with the native code (tests/asm_c/test_gamefast_gc.cpp).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_gamefast_gc.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_gamefast_gc: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_gamefast_gc.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['00167170']; stub = {'00681230'}   # sprintf: the harness records the calls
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
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
H="tests/asm_c/test_gamefast_gc.cpp $T/m_*.cpp -x c"
$CXX -o $T/t $H src/platform/dc_gamefast_gc.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_gamefast_gc.c > $T/mut.c
  if cmp -s src/platform/dc_gamefast_gc.c $T/mut.c; then echo "test_gamefast_gc: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c && ! $T/m > $T/mut.out; then echo "test_gamefast_gc: negative control ($1) FAILs as required"
  else echo "test_gamefast_gc: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "167170 walk on <=" 's/        if (GC_R32(n + 0xC) < key) n = GC_R32(n + 4);/        if (GC_R32(n + 0xC) <= key) n = GC_R32(n + 4);/'
neg "167170 no end test on the bound" 's/    return r == hdr || key < GC_R32(r + 0xC) ? hdr : r;/    return r;/'
neg "167170 absent index 0" 's/ ? 0xFFFFFFFFu : GC_R32(ix + 0x10);/ ? 0u : GC_R32(ix + 0x10);/'
neg "167170 parent offset" 's/        if (!(o = GC_R32(o + 0x20))) break;/        if (!(o = GC_R32(o + 0x24))) break;/'
neg "167170 val written before index" 's/^            if (a1) GC_R32(a1) = it + 0x10u;$//;s/^            if (a2) {$/            if (a1) GC_R32(a1) = it + 0x10u;\n            if (a2) {/'
