#!/bin/sh
# Host check of dc_strip.c's kept colours (LK: lk_key, light): random runs of environment-mapped meshes, whole, in part and in any order, with constants that
# stay or change, other meshes at an address in the next picture; every entry against one worked out anew.  The loops dc_lit_e, dc_lit_c, dc_skin_c are stand-ins that depend on
# every input.  Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/vu1/light_memo.sh
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/light_memo.XXXXXX); trap 'rm -rf $T' EXIT
python3 - $T <<'EOF'
import sys
s = open('src/platform/dc_strip.c').read()
def cut(a, b): i = s.index(a); return s[i:s.index(b, i)]
c = cut("    LK.on = 0;\n", "    S.fn = ")
i = c.index("        for (int j = 0"); j = c.index("        }\n", i) + 10; c = c[:i] + c[j:]   # (the rows of the environment map: the test makes them)
open(sys.argv[1] + '/cut.h', 'w').write(cut('/* One mesh drawn many times', "/* a lit mesh's part") + 'static void consts(void) {\n' + c + '}\n' + cut("/* n DC_NM1_LIT records' colours", '/* ta_less'))
EOF
CC="gcc -O1 -w"
$CC -I$T -o $T/t tests/vu1/light_memo.c && $T/t
neg() {
  mkdir -p $T/n; sed "$2" $T/cut.h > $T/n/cut.h
  if cmp -s $T/cut.h $T/n/cut.h; then echo "light_memo: negative control ($1) did not apply"; exit 1; fi
  if $CC -I$T/n -o $T/m tests/vu1/light_memo.c && ! $T/m > $T/out; then echo "light_memo: negative control ($1) FAILs as required"
  else echo "light_memo: negative control passed: the test cannot see $1"; exit 1; fi
}
neg "the picture's number" 's/x |= LK.key\[37\] ^ f;//'
neg "the alpha word" 's/LK.key\[36\] ^ S.k.co/0/'
neg "the light matrix" 's/i < 20; i++) { x |= k\[i\] ^ n\[i\];/i < 20; i++) { if (i > 15) x |= k[i] ^ n[i];/'
neg "the environment map's v" 's/i < 20;/i < 16;/'
neg "the colour matrix" 's/x |= k\[20 + i\] ^ c\[i\]; //'
neg "another mesh" 's/ || LK.base + 6 \* i != rec//;s/ || i + n > LK_N/ \&\& 0/;s/\/ 24;/\/ 24 % (LK_N - 26);/'
neg "vertices not there yet" 's/if (lk_has(i, n))/if (lk_has(i, 1))/'
neg "a second uv matrix" 's/ \&\& !((fu(S.yu) | fu(S.yv)) << 1)//;s/turn(rec, 6, d, n);/turn(rec, 6, d, n), q = NULL;/'
neg "a mesh that is not mapped" 's/^    LK.on = 0;$/    ;/'
neg "the first word's bits below i" 's/#define LK_LO(i) .*/#define LK_LO(i) ~0u/'
neg "the last word's bits" 's/#define LK_HI(i, n) .*/#define LK_HI(i, n) (~0u >> (30 - (((i) + (n) - 1) \& 31) \& 31))/'
