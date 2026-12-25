#!/bin/sh
# Host check of the GSK closest-feature native (src/platform/dc_gskfeat.c, 0x61EFE0) against the original binary:
# the original and its callees (and a triangle's support 0x59E4D0) 0x61E250, 0x61E550, 0x61E8A0, 0x634760 = tools/bin2asm.py + tools/mips2c.py of
# SLUS_218.46 (needs ../../orig and the rabbitizer venv, as gamelink), with the game's data; support points and 0x620D10
# are recording stand-ins. Both run on the same states (tests/asm_c/test_gskfeat.cpp). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_gskfeat.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_gskfeat: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_gskfeat.XXXXXX); trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, struct, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['0061EFE0', '0059E4D0']
while todo:
    a = todo.pop()
    if a in seen or a == '00620D10': continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
print('test_gskfeat: originals', ' '.join(sorted(seen)))
e = open('../../orig/SLUS_218.46', 'rb').read(); lo, hi = 0x760000, 0x830000; d = bytearray(hi - lo)
po, = struct.unpack_from('<I', e, 28); n, = struct.unpack_from('<H', e, 44)
for i in range(n):
    ty, off, va, _, fs = struct.unpack_from('<5I', e, po + 32 * i)
    for x in ([max(lo, va)] if ty == 1 else []):
        y = min(hi, va + fs)
        if y > x: d[x - lo:y - lo] = e[off + x - va:off + y - va]
open(f'{T}/data.bin', 'wb').write(d)
EOF
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -ffp-contract=off -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for f in tests/asm_c/test_gskfeat.cpp $T/m_*.cpp; do b=${f##*/}; $CXX -c -o $T/${b%.cpp}.o $f; done
S=src/platform/dc_gskfeat.c; CN="gcc -O2 -Wall -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -fno-pie -ffp-contract=off -c"
$CN -o $T/n.o $S; $CXX -o $T/t $T/*.o; $T/t $T/data.bin
mv $T/n.o $T/n.keep
neg() {   # neg NAME SED-EXPR: the mutant must fail (a hung mutant times out: caught)
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_gskfeat: negative control ($1) did not apply"; exit 1; fi
  $CN -w -o $T/mut.o $T/mut.c; $CXX -o $T/m $T/*.o
  if timeout 60 $T/m $T/data.bin > $T/mut.out; then echo "test_gskfeat: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_gskfeat: negative control ($1) FAILs as required"
}
neg "order of the edge's last cross product" 's/if (sg) {/if (!sg) {/'
neg "near end of an edge" 's/return nb ? 2 : 0;/return nb ? 0 : 2;/'
neg "face corner table" 's/j = tb\[2\]/j = tb[1]/'
neg "face, second corner" 's/if (j == 2) j = i;/;/'
neg "local point of b" 's/cp4(PW(d), PW(q)); cp4(PL(d), PL(q));/cp4(PW(d), PW(q));/'
neg "second word pair of a" 's/cp4(PF(s + 0x60), PF(s + 0x70));//'
neg "third support test" 's/if (n == 3) { d/if (n == 9) { d/'
neg "second support test" 's/pdot(a, p + 4, q)/pdot(a, p + 8, q)/'
neg "feature code of a" 's/\[0\] == 8) return 0/[0] == 9) return 0/'
neg "feature code of b" 's/\[0\] == -8) return 0/[0] == 9) return 0/'
neg "order of the support points" 's/if (it \& 1)/if (!(it \& 1))/'
neg "tolerance growth" 's/tol = tol \* 2.0f/tol = tol * 1.0f/'
neg "changed flag" 's/PI(s)\[5\] |= N1 + N2 - was;/PI(s)[5] |= N1 - was;/'
neg "last size of b" 's/if (!bad) PI(s + 0x170)/if (0) PI(s + 0x170)/'
neg "full simplex split" 's/const int k = N2 < N1;/const int k = N2 <= N1;/'
neg "sign of zero in the turned normal" 's/n\[3\] = -0.0f;/n[3] = 0.0f;/'
neg "edge-edge end of b" 's/if (r \& 4) { cpw(s, 0, 1);/if (r \& 4) {/'
neg "corner chosen below the table" 's/if (k >= 4) k = 1;/if (k >= 4) k = 0;/'
neg "direction in b's space" 's/z \* t\[4 \* i + 2\]/z * t[4 * i + 1]/'
neg "small normal" 's/ || nn < tol) {/) {/'
echo "test_gskfeat: PASS"
