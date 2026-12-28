#!/bin/sh
# Host check of the draw-submission native exact replacements (src/platform/dc_drawsub.c) against the original binary:
# each original and its call closure = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the
# rabbitizer venv, as gamelink), run side by side with the native code (tests/asm_c/test_drawsub.cpp). The node walk's
# non-inlined callees are recording stubs that also perturb memory and node flags. The VU0 register file is not compared: nobody's result depends on it (dc_mat4.c;
# 0x5364D0 with two values of the register it reads first, here).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_drawsub.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_drawsub: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_drawsub.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['0051D960', '00527500', '00518B00', '005189D0', '00518750', '00518650', '005186D0', '00518450', '00518310', '0051D6D0', '005182E0', '005188A0', '00518850', '00518590', '0051CD00', '0051CD20', '0051CD90']
stub = {'0051DE70', '0051E0E0', '00518AB0', '0051A470', '00516C70', '005165D0', '00520C30', '005182D0', '00518230', '00518910', '005294F0', '00529650'}   # recording stubs in the harness
# VU0 macro code from the matched decomp sources: bin2asm (rabbitizer) prints VU0 ops without their dest masks
dsrc = {'00518750': 't60_func_00518750', '00518650': 't45_func_00518650', '005186D0': 't60_func_005186D0', '00518450': 't43_func_00518450',
        '00518310': 't87_func_00518310', '005188A0': 's171_func_005188A0', '00518850': 's171_func_00518850', '00518590': 't65_func_00518590',
        '005182E0': 's171_func_005182E0', '005184C0': 'Matrix4_Multiply_005184C0', '005364D0': 't75_func_005364D0'}
todo += ['005184C0', '005364D0']   # 0x5364D0: the one reader of a register it has not written
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    if a in dsrc: src = open(f'../../src/gameplay/{dsrc[a]}.cpp').read()
    else: src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
# the sine tables of the original: 0x768BB0 (16 floats), 0x816C10 (1025)
d = open('../../orig/SLUS_218.46', 'rb').read()
open(f'{T}/sine.bin', 'wb').write(d[0x200 + 0x768BB0 - 0xD0000:][:64] + d[0x200 + 0x816C10 - 0xD0000:][:4100])
EOF
# wide_rows.txt: the rows of argmask_eff.txt with 64-bit arguments / results (their upper halves would be lost without)
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Isrc/platform -Wl,-Ttext-segment=0x58000000 -Wl,--defsym=__real_func_00527500=func_00527500"
H=""; for f in tests/asm_c/test_drawsub.cpp $T/m_*.cpp; do o=$T/${f##*/}.o; $CXX -c -o $o $f; H="$H $o"; done   # once; a mutant compiles only the native and links
H="$H -x c"
$CXX -o $T/t $H src/platform/dc_drawsub.c
export SINE=$T/sine.bin
if [ -n "$ONLY" ]; then KEPT=8000 $T/t; else $T/t; fi
[ "$NEG" = 0 ] && exit 0
neg() {   # neg NAME SED-EXPR: the mutant must fail
  case "$1" in "$ONLY"*) ;; *) return 0;; esac   # ONLY="kept pose" runs those controls alone
  sed "$2" src/platform/dc_drawsub.c > $T/mut.c
  if cmp -s src/platform/dc_drawsub.c $T/mut.c; then echo "test_drawsub: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c && ! $T/m > $T/mut.out; then echo "test_drawsub: negative control ($1) FAILs as required"
  else echo "test_drawsub: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "translate w term" 's/D\[3\] = 1.0f;/D[3] = 0.0f;/'
neg "scale row 2" 's/D\[10\] = D\[10\] \* z;/D[10] = D[10] * y;/'
neg "quaternion zero sign (0 + w)" 's/t = pw \* z - nx \* y; r\[1\]/t = w * z - nx * y; r[1]/'
neg "quaternion unaligned bytes" 's/\*(volatile uint8_t \*)(uintptr_t)(q + k);/*(volatile uint8_t *)(uintptr_t)((q \& ~3u) + k);/'
neg "stack push bound" 's/if (DS_W32(s + 4) < DS_W32(s)) {/if (DS_W32(s + 4) <= DS_W32(s)) {/'
neg "stack push signed bound" 's/if (DS_W32(s + 4) < DS_W32(s)) {/if ((int32_t)DS_W32(s + 4) < (int32_t)DS_W32(s)) {/'
neg "translate without the copy" 's/^    if (d != s) ds_copy(d, s);$/    ;/'
neg "node rotation entry" 's/t = pw \* z - nx \* y; k\[4\]/t = pw * z + nx * y; k[4]/'
neg "node rotation sign" 's/ny = o - y,/ny = y - o,/'
neg "node w column scale" 's/if (l < 3) { r0 \*= k\[12\];/r0 *= k[12]; if (l < 3) {/'
neg "node product order" 's/float r0 = (a \* k\[0\] + b \* k\[4\]) + c \* k\[8\]/float r0 = a * k[0] + (b * k[4] + c * k[8])/'
neg "node translate row" 's/+ c \* k\[11\]) + e;/+ c * k[11]);/'
neg "subtree of a node" 's/if (child != -1) ds_tree((uint32_t)child);/;/'
neg "walk flags not re-read" '0,/if (DS_W32(nd) \& 0x80000u)/s//if (f2 \& 0x80000u)/'
neg "walk palette copy flag" 's/if (DS_W32(nd) \& 8) ds_copy/if (fl \& 8) ds_copy/'
neg "walk root-only scale" 's/if (!n \&\& DS_W32(NN_CBARG))/if (DS_W32(NN_CBARG))/'
neg "walk 0x8000 ends the walk" 's/func_0051E0E0(n); ds_pop(DS_W32(NN_STACK)); return; }/func_0051E0E0(n); ds_pop(DS_W32(NN_STACK)); }/'
neg "walk billboard excludes normalise" 's/        else if (f2 \& 0x1C0000u) {/        if (f2 \& 0x1C0000u) {/'
neg "turn about y: rows" 's/ds_turn(DS_P(d) + 8, DS_P(d), ang);/ds_turn(DS_P(d), DS_P(d) + 8, ang);/'
neg "inverse: zero determinant" 's/if (!(q.u \& 0x7F800000u)) {/if (!q.u) {/'
neg "inverse of a rotation: position" 's/D\[13\] = oy - /D[13] = oy + /'
neg "turn direction" 's/b\[1\] = b1 \* c - a1 \* s;/b[1] = b1 * c + a1 * s;/'
neg "order of the angles 0x400" 's/if (o == 0x400) {/if (o == 0x500) {/'
neg "order of the angles 0x100" 's/} else if (o == 0x100) {/} else if (o == 0x200) {/'
neg "node position from the base" 's/f \& 0x2000 ?/f \& 0x2001 \&\& 0 ?/'
neg "node scale w" 's/M\[7\] = 0.0f;/;/'
neg "node flags not read again" 's/^            f = DS_W32(nd);$/            ;/'
neg "one node: a pose left for later" 's/^    dc_pose_read(trs);   .. hits and.*$/    ;/'
neg "one node: parents from the base matrix" 's/s = DS_W32(NM_BASE) \& ~15u;/s = d;/'
neg "one node: more than 16 above it" 's/if (k == 16) { __wrap_func_00527500(m, obj, n, trs); break; }/if (k == 16) break;/'
neg "one node: bent arm or leg" 's/if (f \& 0x1E000u) { __real/if (f \& 0x1C000u) { __real/'
neg "one node: flags not read again" 's/if (DS_W32(nd) \& 0x100000u) func_0051A470(m, 2);/if (f \& 0x100000u) func_0051A470(m, 2);/'
export WAY=1     # only the test of the ways down to a node
sed 's/^\( *\)ds_node((uint32_t)(uintptr_t)nm_way/\1extern long nm_steps; nm_steps++; &/' src/platform/dc_drawsub.c > $T/cnt.c; $CXX -o $T/c $H $T/cnt.c -x none && $T/c
neg "way down: base matrix" 's/ | (nm_way.b\[j + 3\] ^ b\[j + 3\]);/;/'
neg "way down: position" 's/ | (k\[2\] ^ t\[2\])//'
neg "way down: turn" 's/ | (k\[6\] ^ t\[7\])//'
neg "way down: scale" 's/ | (k\[9\] ^ t\[10\])//'
neg "way down: word order" 's/q\[3\] = t\[4\];/q[3] = t[3];/; s/(k\[3\] ^ t\[4\])/(k[3] ^ t[3])/'
neg "way down: length" 's/i < k \&\& i < nm_way.n/i < k/'
neg "way down: levels left behind" 's/nm_way.n = k;/if (k > nm_way.n) nm_way.n = k;/'
neg "way down: flagged nodes" 's/if (any \& 0x1C1000u) break;/;/'
neg "way down: first level from the base" 's/i ? (uint32_t)(uintptr_t)nm_way.l\[i - 1\].m : /i > 1 ? (uint32_t)(uintptr_t)nm_way.l[i - 1].m : /'
unset WAY
export KEPT=1000   # only the test of the kept poses, so many seeds
neg "kept pose: node positions" 's/s = dk_add(s, trs, n \* 12);/;/'
neg "kept pose: last node" 's/s = dk_add(s, trs, n \* 12);/s = dk_add(s, trs, n * 12 - 12);/'
neg "kept pose: base matrix" 's/s = dk_add(s, base \& ~15u, 16);/;/'
neg "kept pose: node flags" 's/s.a = (s.a << 1 | s.a >> 31) + f; s.b += s.a;/;/'
neg "kept pose: status words read" 's/s = dk_add(s, st, n);/;/'
neg "kept pose: view planes" 's/s = dk_add(s, 0x0089C0A0u, 16);/;/'
neg "kept pose: near and far" 's/s = dk_add(s, 0x0089C790u, 2);/;/'
neg "kept pose: projection kind" 's/s = dk_add(s, 0x00873CD0u, 1);/;/'
neg "kept pose: a changed palette" 's/if (dk_kept\[k\].out.a == out.a \&\& dk_kept\[k\].out.b == out.b) {/{/'
neg "kept pose: status words written" 's/DS_W32(st + 4 \* i) = dk_kept\[k\].w\[i\];/;/'
neg "kept pose: scale" 's/if (opts) DS_W32(NN_SCALE) = dk_kept\[k\].scale;/;/'
neg "kept pose: options" 's/ \&\& dk_kept\[k\].opts == opts//'
neg "kept pose: delegated subtree" 's/if (f \& 0xC000u) { \*slots = 0; return s; }/;/'
neg "kept pose: stack top" 's/^    ds_copy(DS_W32(stack + 0xC), base);.*$/    ;/'
neg "kept pose: never kept" 's/dk_kept\[k\].pic == pic \&\& dk_kept/0 \&\& dk_kept/'
