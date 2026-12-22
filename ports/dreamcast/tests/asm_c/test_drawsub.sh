#!/bin/sh
# Host check of the draw-submission native exact replacements (src/platform/dc_drawsub.c) against the original binary:
# each original and its call closure = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the
# rabbitizer venv, as gamelink), run side by side with the native code (tests/asm_c/test_drawsub.cpp). The node walk's
# non-inlined callees are recording stubs that also perturb memory, node flags and the VU0 file.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_drawsub.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_drawsub: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_drawsub.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['0051D6D0', '005182E0', '005188A0', '00518850', '00518590', '0051CD00', '0051CD20', '0051CD90']
stub = {'0051DE70', '0051E0E0', '00518AB0', '0051A470', '00516C70', '005165D0'}   # recording stubs in the harness
# VU0 macro code from the matched decomp sources: bin2asm (rabbitizer) prints VU0 ops without their dest masks
dsrc = {'005188A0': 's171_func_005188A0', '00518850': 's171_func_00518850', '00518590': 't65_func_00518590',
        '005182E0': 's171_func_005182E0', '005184C0': 'Matrix4_Multiply_005184C0'}
todo.append('005184C0')
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    if a in dsrc: src = open(f'../../src/gameplay/{dsrc[a]}.cpp').read()
    else: src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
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
H="tests/asm_c/test_drawsub.cpp $T/m_*.cpp -x c"
$CXX -o $T/t $H src/platform/dc_drawsub.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_drawsub.c > $T/mut.c
  if cmp -s src/platform/dc_drawsub.c $T/mut.c; then echo "test_drawsub: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c && ! $T/m > $T/mut.out; then echo "test_drawsub: negative control ($1) FAILs as required"
  else echo "test_drawsub: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "qmtc2 sign lane" 's/u\[1\] = (uint32_t)((int32_t)u\[0\] >> 31);/u[1] = 0;/'
neg "translate w term" 's/V\[8\]\[l\] = A\[l\] + V\[4\]\[l\] \* V\[0\]\[3\];/V[8][l] = A[l] + V[4][l];/'
neg "scale row 3" 's/ds_sq(d + 48, V\[4\]);/ds_sq(d + 48, V[3]);/'
neg "quaternion zero sign (0 + w)" 's/V\[5\]\[0\] = V\[0\]\[0\] + qw_;/V[5][0] = qw_;/'
neg "quaternion ACC state" 's/for (int l = 0; l < 4; l++) A\[l\] = A\[l\] + V\[6\]\[l\] \* y;/for (int l = 0; l < 4; l++) V[9][l] = A[l] + V[6][l] * y;/'
neg "quaternion unaligned bytes" 's/\*(volatile uint8_t \*)(uintptr_t)(q + k);/*(volatile uint8_t *)(uintptr_t)((q \& ~3u) + k);/'
neg "stack push bound" 's/if (DS_W32(s + 4) < DS_W32(s)) {/if (DS_W32(s + 4) <= DS_W32(s)) {/'
neg "stack push signed bound" 's/if (DS_W32(s + 4) < DS_W32(s)) {/if ((int32_t)DS_W32(s + 4) < (int32_t)DS_W32(s)) {/'
neg "node rotation entry" 's/t = pw \* z - nx \* y; k\[4\]/t = pw * z + nx * y; k[4]/'
neg "node rotation sign" 's/ny = o - y,/ny = y - o,/'
neg "node w column scale" 's/if (l < 3) { r0 \*= k\[12\];/r0 *= k[12]; if (l < 3) {/'
neg "node product order" 's/float r0 = (a \* k\[0\] + b \* k\[4\]) + c \* k\[8\]/float r0 = a * k[0] + (b * k[4] + c * k[8])/'
neg "node translate row" 's/+ c \* k\[11\]) + e;/+ c * k[11]);/'
neg "product term order" 's/((A\[l\] \* B\[4 \* j\] + A\[4 + l\] \* B\[4 \* j + 1\]) + A\[8 + l\] \* B\[4 \* j + 2\])/(A[l] * B[4 * j] + (A[4 + l] * B[4 * j + 1] + A[8 + l] * B[4 * j + 2]))/'
neg "VU0 file at the end of the walk" 's/const int keep = up == -1 || /const int keep = /'
neg "VU0 file before a delegated node" 's/ \& 0xC000u);/ \& 0x8000u);/'
neg "following node after a subtree" 's/ds_tree((uint32_t)child, then);/ds_tree((uint32_t)child, -2 + 0 * then);/'
neg "walk flags not re-read" 's/if (DS_W32(nd) \& 0x80000u)/if (f2 \& 0x80000u)/'
neg "walk palette copy flag" 's/if (DS_W32(nd) \& 8) ds_copy/if (fl \& 8) ds_copy/'
neg "walk root-only scale" 's/if (!n \&\& DS_W32(NN_CBARG))/if (DS_W32(NN_CBARG))/'
neg "walk 0x8000 ends the walk" 's/func_0051E0E0(n); ds_pop(DS_W32(NN_STACK)); return; }/func_0051E0E0(n); ds_pop(DS_W32(NN_STACK)); }/'
neg "walk billboard excludes normalise" 's/        else if (f2 \& 0x1C0000u) {/        if (f2 \& 0x1C0000u) {/'
