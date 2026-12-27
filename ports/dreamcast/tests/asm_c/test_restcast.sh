#!/bin/sh
# Host check of the kept casts of 0x55C830 (src/game/asm_c/child_pairs_0055C830.cpp) against the same unit's plain search (pairs(), itself checked
# against the original by test_phys2.sh). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_restcast.sh [casts]
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_restcast.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
U=src/game/asm_c/child_pairs_0055C830.cpp N=${1:-60000}
unit() { sed 's/^    struct { f32 m/    static struct { f32 m/' $1 > $T/u.cpp; $CXX -c -o $2 $T/u.cpp; }
sed 's/func_0055C830(/plain_0055C830(/; s/^    if (!t) {/    {/' $U > $T/p.cpp; unit $T/p.cpp $T/p.o; unit $U $T/n.o
$CXX -c -o $T/h.o tests/asm_c/test_restcast.cpp
$CXX -o $T/x $T/h.o $T/p.o $T/n.o; $T/x $N
neg() {   # neg NAME SED-EXPR
  sed "$2" $U > $T/mut.cpp; if cmp -s $U $T/mut.cpp; then echo "test_restcast: negative control ($1) did not apply"; exit 1; fi
  unit $T/mut.cpp $T/m.o; $CXX -o $T/y $T/h.o $T/p.o $T/m.o
  if timeout 60 $T/y $N > $T/mut.out; then echo "test_restcast: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_restcast: negative control ($1) FAILs as required"
}
neg "place" 's/\*o++ = m\[j\]; t = (t << 5 | t >> 27) + m\[j\];/*o++ = 0;/'
neg "axis in use" 's/const u32 x = on ? m\[j\] : 0;/const u32 x = 0;/'
neg "way" 's/const u32 x = i\[20 + j\];/const u32 x = 0;/'
neg "tolerance" 's/\*o++ = i\[1\];/*o++ = 0;/'
neg "radius" 's/\*o++ = s\[4\];/*o++ = 0;/'
neg "collector's distance" 's/\*o++ = W(col + 4);/*o++ = 0;/'
neg "start collector" 's/\*o++ = last != 0;/*o++ = 0;/'
neg "mesh" 's/\*o++ = W(code + 4 \* j);/*o++ = 0;/'
neg "place of the mesh" 's/\*o++ = m\[0\]; \*o++ = m\[1\]; \*o++ = m\[2\];/*o++ = 0;/'
neg "filter" 's/ return 0;$/ {}/'
neg "too many contacts" 's/k->n <= KEPT_KEYS \&\& k->ne <= KEPT_EV/k->n <= KEPT_KEYS/'
neg "which collector" 's/t->start = s->start;/t->start = 0;/'
neg "collector class" 's/ || W(col) != PROXY_COL//'
echo "test_restcast: PASS"
