#!/bin/sh
# Host check of the NN view culling native exact replacements (src/platform/dc_nncull.c) against the original binary:
# 0x516C70, 0x5160C0, 0x5157C0, 0x516800, 0x5165D0, 0x5169E0, 0x5325B0 and their leaves = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46
# (needs ../../orig and the rabbitizer venv, as gamelink), run side by side with the native code (test_nncull.cpp).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_nncull.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_nncull: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_nncull.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['0029E220', '00108680', '00516C70', '005160C0', '005157C0', '00516800', '005165D0', '005169E0', '005325B0']
stub = {'0051A0B0', '00519A10', '00519BD0', '00519D90', '00518450', '00518310', '005184C0'}   # in the harness
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
# wide_rows.txt: the rows of argmask_eff.txt with 64-bit arguments / results (their upper halves would be lost without)
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Isrc/platform -Wl,-Ttext-segment=0x58000000"
H=""; for f in tests/asm_c/test_nncull.cpp $T/m_*.cpp; do o=$T/${f##*/}.o; $CXX -c -o $o $f; H="$H $o"; done   # once; a mutant compiles only the native and links
nat() { gcc -O2 -fstrict-aliasing -ffp-contract=off -w -fno-pie -Isrc/platform -c -o $2 $1; }   # the native file with the target's aliasing rules
nat src/platform/dc_nncull.c $T/n.o; nat src/platform/dc_nnsphere.c $T/s.o
$CXX -o $T/t $H $T/n.o $T/s.o -lm
$T/t
neg() {   # neg NAME SED-EXPR [FILE]: the mutant must fail
  case "$1" in "$ONLY"*) ;; *) return 0;; esac   # ONLY="small objects" runs those controls alone
  F=${3:-src/platform/dc_nncull.c}; O=$T/s.o; [ -z "$3" ] || O=$T/n.o
  sed "$2" $F > $T/mut.c
  if cmp -s $F $T/mut.c; then echo "test_nncull: negative control ($1) did not apply"; exit 1; fi
  if nat $T/mut.c $T/mut.o && $CXX -o $T/m $H $O $T/mut.o -lm && ! CASES=300000 $T/m > $T/mut.out; then echo "test_nncull: negative control ($1) FAILs as required"
  else echo "test_nncull: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "near test equality" 's/!(z <= n + r)/!(z < n + r)/'
neg "far crossing bit" 's/(z < f + r ? 8 : 0)/(z < f + r ? 4 : 0)/'
neg "centre sum order" 's/^    return p;$/    p.x = m[12] + m[4] * c[1] + m[0] * c[0] + m[8] * c[2]; return p;/'
neg "box radius sum order" 's/fabsf(az \* B + k\[0\] \* A) + fabsf(bz \* B + k\[1\] \* A) + fabsf(cz \* B + k\[2\] \* A)/fabsf(az * B + k[0] * A) + (fabsf(bz * B + k[1] * A) + fabsf(cz * B + k[2] * A))/'
neg "scale row order" 's/return a\[1\] \* a\[1\] + a\[0\] \* a\[0\] + a\[2\] \* a\[2\];/return a[0] * a[0] + a[2] * a[2] + a[1] * a[1];/'
neg "scale 1.0 window" 's/0x1.fff2e4p-1f/0x1.fff2e6p-1f/'
neg "sphere plane axis switch" 's/if (i == 1) c = p.x;/if (i == 2) c = p.x;/'
neg "box row index" 's/if (j == 2) k += 4;/if (j == 1) k += 4;/'
neg "box outer planes" 's/if (outer) return v ? 0 : 0x20;/if (outer) return v == 2 ? 0 : 0x20;/'
neg "box: across an inner plane" 's/v = 1; if (outer) return 1;/if (outer) return 1;/'
neg "sphere outer planes" 's/if (pl == outer) return v ? 0 : 0x20;/if (pl == outer) return v ? 0x20 : 0;/'
neg "sphere: across taken for outside" 's/a = -fabsf(r), b = r;;/a = -r, b = -r;;/'
neg "parallel box outer x radius" 's/!(p.x - pl\[12\] - pl\[13\] <= ry)/!(p.x - pl[12] - pl[13] <= rx)/'
neg "crossing depth result" 's/if (dep) return dep;/;/'
neg "sibling link" 's/NC_S16(nd + 0xA)/NC_S16(nd + 0x8)/'
neg "word re-read after 0x10" 's/if (NC_W(nd) \& 0x10) NC_W(f) = w | 1;/;/'
neg "box flag test" 's/(t \& 0x600000u) == 0x200000u/(t \& 0x200000u)/'
neg "zero radius" 's/if (!(0.0f == r)) c =/c =/'
neg "opts 2 bit" 's/opts \& 2 ? 0x400 : 1/opts \& 2 ? 1 : 0x400/'
neg "child bits" 's/__wrap_func_00516800((uint32_t)child, c);/__wrap_func_00516800((uint32_t)child, 1);/'
neg "draw distance for every class" 's/if (dc_nncull_chip \&\& v/if (v/'
neg "draw distance on the chip's own sphere" 's/ \&\& a0 != dc_nncull_chip + 0x160u//'
neg "draw distance without the radius" 's/NC_DIST_A + (NC_DIST_B + 1.0f) \* r/NC_DIST_A/'
neg "draw distance along the view axis" 's/return p.x \* p.x + p.y \* p.y + p.z \* p.z/return p.z * p.z/'
neg "draw distance without the lens" 's/if (p11 > NC_DIST_P11) lim/if (0) lim/'
neg "draw distance in a parallel projection" 's/ \&\& NC_W(NC_MODE) != 1 \&\& nc_past/ \&\& nc_past/'
neg "small objects of every class" 's/ \&\& nc_small_class(dc_nncull_own)$//'
neg "small objects in every mode" 's/NC_W(NC_GMODE) != 4 || own < 0x00100000u/own < 0x00100000u/'
neg "small objects: class kept without its vtable" 's/if (nc_cls\[k\].vt != vt || /if (!nc_cls[k].vt || /'
neg "small objects: class kept over an overlay" 's/{ memset(nc_cls, 0, sizeof nc_cls); }/{ }/'
neg "small objects: class kept over a gap" 's/ || dc_nncull_pic - nc_cls\[k\].pic > 1) {/) {/'
neg "small objects without the hold" 's/lim = e->out ? in : in \* NC_IN/lim = in * NC_IN/'
neg "small objects near by" 's/return d < NC_SEEN ? NC_SEEN : d;/return d;/'
neg "small mesh sets" 's/if (nc_scope == a0 \&\& /if (/'
neg "small models one by one" 's/if (s > e->r) e->r = s;/;/'
neg "small objects by their first model" 's/if (d2 < e->d2) e->d2 = d2;/;/'
neg "small objects after a gap" 's/ \&\& age == 1) {/ \&\& age) {/'
neg "ring limit of another scale" 's|if (!b .. a.0. != b.0..*|if (!b) {|'
neg "ring cut in other game modes" 's/return NC_W(NC_GMODE) == 4 \&\&/return/'
neg "ring size" 's|(uintptr_t)m), NC_RING_PX|(uintptr_t)m) * 9.0f, NC_RING_PX|'
neg "object: skip flags" 's/(NC_W(t) \& 0xB) != 0xB/(NC_W(t) \& 0x3) != 0x3/'
neg "object: rotation order" 's/if (k == 0x400) func_00519D90/if (k == 0x800) func_00519D90/'
neg "object: zero radius" 's/    if (0.0f == sc) return 0;/    ;/'
neg "object: outside bit" 's/return (r \& 0x10 ? r | 1 : r) \& 3;/return r \& 3;/'
neg "nodes: scale of the first one only" 's/if (!i \&\& a3) scale/if (a3) scale/'
neg "nodes: centre sum order" 's/(sy \* y + sx \* x + sz \* z)/(sx * x + sz * z + sy * y)/'
neg "nodes: flag order" 's/if (f \& 8) m = a2 \& ~15u;/if ((f \& 8) \&\& !(f \& 0x40)) m = a2 \& ~15u;/'
neg "nodes: bind matrix kind" 's/if (f \& 0x80) func_00518450/if (f \& 0x100) func_00518450/'
S=src/platform/dc_nnsphere.c
neg "resident: a replaced file" 's/!= 0x23456789u) ns_purge/== 0x23456789u) ns_purge/' $S
neg "resident: a replaced effect file" 's/ns_purge(file, W(file + 0x14));/;/' $S
neg "resident: a replaced root" 's/if (ns_rkey\[i\] - from < size) ns_rkey\[i\] = 0;/;/' $S
neg "resident: moved root" 's/(W(t) \& 0xBu) != 0xBu/(W(t) \& 0x3u) != 0x3u/' $S
neg "resident: root size" 's/(uintptr_t)t, 0x70)/(uintptr_t)t, 0x6C)/' $S
neg "resident: entry shift" 's/memcpy(sph\[w\], sph\[w - 1\], 16); }/}/' $S
neg "resident: type pairs" 's/if (ty \& 0x200u) f |=/if (ty \& 0x300u) f |=/' $S
neg "resident: no sub-objects" 's/n ? 0 : NS_EMPTY/0/' $S
neg "resident: file read" 's/if (!sph) { sph = NC_P(a0); t = NC_W(a0 + 0x30); }/if (!sph) sph = NC_P(a0); t = NC_W(a0 + 0x30); if (0) {}/'
