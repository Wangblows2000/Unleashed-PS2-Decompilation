#!/bin/sh
# Host check of the rings' draws (0x41D8B0 and 0x41C2F0 in src/platform/dc_nncull.c) against bin2asm + mips2c of the originals; the originals'
# list goes through the same small-ring filter (__wrap_func_005339B0).  Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_rings.sh   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_rings: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_rings.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOP'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['0041D8B0', '0041C2F0']
stub = {'000D9530', '005339B0', '00518AB0', '0051A470', '005165D0', '005189D0', '00518650', '005186D0', '00518750'}
dsrc = {'005188A0': 's171_func_005188A0', '00518850': 's171_func_00518850', '005182E0': 's171_func_005182E0', '005184C0': 'Matrix4_Multiply_005184C0'}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    if a in dsrc: src = open(f'../../src/gameplay/{dsrc[a]}.cpp').read()   # VU0 macro code: bin2asm prints it without masks
    else: src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
print('test_rings: originals', ' '.join(sorted(seen)))
EOP
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -Isrc/platform -Wl,-Ttext-segment=0x58000000"
H=""
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o $o.o $o; H="$H $o.o"
done
$CXX -c -o $T/h.o tests/asm_c/test_rings.cpp
nat() { gcc -O2 -fstrict-aliasing -ffp-contract=off -w -fno-pie -Isrc/platform -c -o $2 $1; }
P=src/platform/dc_nncull.c; nat src/platform/dc_nnsphere.c $T/s.o; nat $P $T/n.o
$CXX -o $T/t $T/h.o $H $T/n.o $T/s.o -lm; $T/t
neg() {   # neg NAME SED-EXPR
  case "$1" in "$ONLY"*) ;; *) return 0;; esac   # ONLY="last ring" runs that control alone
  sed "$2" $P > $T/mut.c
  if cmp -s $P $T/mut.c; then echo "test_rings: negative control ($1) did not apply"; exit 1; fi
  nat $T/mut.c $T/mut.o; $CXX -o $T/m $T/h.o $H $T/mut.o $T/s.o -lm
  if ! timeout 60 $T/m 20000 > $T/mut.out 2>&1; then echo "test_rings: negative control ($1) FAILs as required"
  else echo "test_rings: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "hidden flag" 's/(ring + 4) \& 8) return 0/(ring + 4) \& 4) return 0/'
neg "ring without a radius" 's/if (!(rad == 0.0f) \&\& nc_test/if (nc_test/'
neg "full list" 's/if (n >= NC_S16(c + 2)) return 0;/if (n > NC_S16(c + 2)) return 0;/'
neg "w of a row" 's/w = a\[i + 3\];/w = 0.0f;/'
neg "scale of a ring" 's/s = NC_F(ring + 0x1A4)/s = NC_F(ring + 0x1A0)/'
neg "place of a kind" 's/{0xB874, 0xC8C0, 0xCCC0}/{0xB874, 0xC900, 0xCCC0}/'
neg "node with a transform" 's/\& 0x1C000Fu) == 0xFu/\& 0x1C000Eu) == 0xEu/'
neg "object with more nodes" 's/ \&\& NC_S16(nd + 8) == -1//'
neg "last ring's set-up" 's/^        func_00518E40(NC_W(ptr + 4 \* (n - 1))/        if (0) &/'
neg "material of the kind" 's/func_000D9530(o + 0x12C + 24 \* k)/func_000D9530(o + 0x12C + 32 * k)/'
neg "view on the matrix stack" 's/ \&\& top - NC_VIEW + 0x7F > 0xBE//'
neg "full matrix stack" 's/ \&\& NC_W(NC_STACK + 4) < NC_W(NC_STACK)//'
neg "ring behind the course" 's/ || dc_hid_ring(ring)//'
neg "size of a flat ring" 's/240.0f \/ NC_FLAT_PX/240.0f \/ 12.0f/'
neg "flat rings lost" 's/for (; end < (uint32_t)n; end++) l\[seen++\] = l\[end\];/for (; end + 1 < (uint32_t)n; end++) l[seen++] = l[end];/'
