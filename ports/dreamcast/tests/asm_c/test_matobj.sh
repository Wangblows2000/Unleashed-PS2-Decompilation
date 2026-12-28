#!/bin/sh
# Host check of the matrix object wrappers (src/platform/dc_matobj.c) against the original binary: each original and its call closure =
# tools/bin2asm.py (the VU0 functions: the matched decomp sources) + tools/mips2c.py, as tests/asm_c/test_drawsub.sh.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_matobj.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_matobj: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-${TEST_TMP:-build}}; mkdir -p $TD; T=$(mktemp -d $TD/test_matobj.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import glob, re, subprocess, sys
T = sys.argv[1]; seen = {'0067EB10', '0067ECC8'}   # memcpy, memset: in the test
todo = '002DADB0 001EF2E0 001FA490 001FA500 001FA2C0 001F9F50 001FA1B0 001F8A30 001F9E80 000FEE10 000FEE50 000FEE90 000FF060 000FF040 0051CD10 005184C0'.split()
vu = {'005182E0', '005184C0', '00520C60', '00520D60'}   # bin2asm (rabbitizer) prints VU0 ops without their dest masks
while todo:
    a = todo.pop()
    if a in seen: continue
    seen.add(a)
    if a in vu: src = open(glob.glob(f'../../src/gameplay/*_{a}.cpp')[0]).read()
    else: src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
# wide_rows.txt: the rows of argmask_eff.txt with 64-bit arguments / results (their upper halves would be lost without)
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_matobj.cpp
link() { $CXX -Isrc/platform -Wl,--unresolved-symbols=ignore-all -Wl,-Ttext-segment=0x58000000 -o $1 $T/h.o $T/m_*.o -x c $2; }
link $T/t src/platform/dc_matobj.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_matobj.c > $T/mut.c
  if cmp -s src/platform/dc_matobj.c $T/mut.c; then echo "test_matobj: negative control ($1) did not apply"; exit 1; fi
  if link $T/m $T/mut.c && ! $T/m > $T/mut.out; then echo "test_matobj: negative control ($1) FAILs as required"
  else echo "test_matobj: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
[ "$NEG" = 0 ] && exit 0
neg "transform: sign of a zero" 's/__builtin_expect(v != 0.0f, 1)/1/'
neg "transform: scale of a row" 's/r\[k\] \* s\[j\]/r[k] * s[k]/'
neg "area sphere" 's/<= MO_F(a + 8)/<= MO_F(a + 0xC)/'
neg "area: flags cleared" 's/if (!hit) {/if (0) {/'
neg "order of a product" 's/dc_mat4_x(t, m, t);/dc_mat4_x(t, t, m);/'
neg "order of a turn" 's/return func_005184C0(m, m, MO_A);/return func_005184C0(m, MO_A, m);/'
neg "zero quaternion" 's/w \* w == 0.0f/w * w == 1.0f/'
neg "stack top" 's/func_005182E0(MO_W(st + 0xC), s)/func_005182E0(MO_W(st + 0xC) + 0x40, s)/'
neg "pushed unit matrix" 's/0x00759E40u); }/0); }/'
