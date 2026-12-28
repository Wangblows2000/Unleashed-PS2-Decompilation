#!/bin/sh
# Host check of 0x6461B0's kept results (src/platform/dc_island.c hu_*) against the whole translated original (closure_host.py).  Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_hull.sh MASKS (build/game/argmask_eff.txt of a build); FUNCADDRS=, PSDATA= when they are not in build/
set -e
cd "$(dirname "$0")/../.."
[ -f "$1" ] || { echo "test_hull: SKIP (no mask file)"; exit 0; }
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_hull.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
M=$(realpath "$1"); mkdir -p $T/o build/game; [ -f build/game/funcaddrs.txt ] || cp "$FUNCADDRS" build/game/funcaddrs.txt
${GAMELINK_PY:-$HOME/src/venv/bin/python} tests/asm_c/closure_host.py $M $T func_006461B0
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -fwrapv -ffp-contract=off -Itests/asm_c"
for u in 00552A30 00552AF0 00552630; do rm -f $T/u/func_$u.cpp; sed -i "/func_$u/d" $T/tab.cpp; done
for f in $T/u/*.cpp; do $CXX -c $f -o $T/o/$(basename $f .cpp).o; done
$CXX -c $T/tab.cpp -o $T/o/tab.o; $CXX -c tests/asm_c/closure_rt.cpp -o $T/o/rt.o; $CXX -c tests/asm_c/test_hull.cpp -o $T/o/h.o
build() { $CXX -x c -O2 -ffunction-sections -c -o $T/n.o $1; $CXX -Wl,--gc-sections -Wl,-Ttext-segment=0x40000000 -o $2 $T/o/*.o $T/n.o; }
S=src/platform/dc_island.c
build $S $T/t; $T/t ${N:-1000}
neg() {
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_hull: negative control ($1) did not apply"; exit 1; fi
  build $T/mut.c $T/x
  if $T/x 300 > $T/mut.out; then echo "test_hull: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_hull: negative control ($1) FAILs as required"
}
neg "key" 's/while (i < 3 \* HU_PT \&\& hu_e/while (i < 3 * HU_PT - 4 \&\& hu_e/; s/if (i < 3 \* HU_PT) continue;/if (i < 3 * HU_PT - 4) continue;/'
neg "capacity" 's/hu_e\[e\].cap\[k\] = W(out\[k\] + 8);/hu_e[e].cap[k] = W(out[k] + 4);/'
neg "place of the third array" 's/v += max\[k\] \* words\[k\];/v += 40;/'
