#!/bin/sh
# Host check of sap_sift (src/platform/dc_gamefast.c): placing bodies (0x5DDC30, 0x636AB0) with and without it makes and ends the same contacts in the same order
# and leaves the same memory; bodies that are switched off (src/platform/dc_island.c ki_off) have the contacts of their place once they are switched on
# (tests/asm_c/test_sift.cpp). usage (from ports/dreamcast): sh tests/asm_c/test_sift.sh [WORLDS]
set -e
cd "$(dirname "$0")/../.."; N=${1:-60}
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_sift.XXXXXX); trap 'rm -rf $T' EXIT
O="-O1 -w -fno-pie -ffp-contract=off -fno-strict-aliasing -ffunction-sections -fdata-sections"; S=src/platform/dc_gamefast.c
I=src/platform/dc_island.c; gcc $O -c -o $T/i.o $I; g++ $O -c -o $T/h.o tests/asm_c/test_sift.cpp
run() { gcc $O -I src/platform -c -o $T/g.o $T/$1.c; g++ -no-pie -Wl,-Ttext-segment=0x58000000 -Wl,--gc-sections -Wl,--unresolved-symbols=ignore-all -Wl,-z,lazy -o $T/$1 $T/h.o $T/g.o $T/i.o -lm; { timeout 100 $T/$1 $N > $T/$1.out; } 2> $T/$1.err || { [ $1 = mut ] || { cat $T/$1.err; tail -2 $T/$1.out; exit 1; }; }; }
sed 's/^static __attribute__((noinline)) uint32_t sap_sift(.*{$/&\n    return n;/' $S > $T/ref.c; [ $(diff $S $T/ref.c | grep -c '^>') = 1 ]
cp $S $T/new.c; run ref; run new; echo "test_sift: before: $(cat $T/ref.err)"; echo "test_sift: now: $(cat $T/new.err)"
cmp $T/ref.out $T/new.out || { echo "test_sift: FAIL"; exit 1; }
for m in 's/if (no && (.*)) k--;/if (no) k--;/' 's/no = sap_no(la, last = lb)/no = 1/' 's/if ((b & 1u) || SAP_S8(b + 4) != 1) continue;/if (b \& 1u) continue;/'; do
    sed "$m" $S > $T/mut.c; cmp -s $S $T/mut.c && { echo "test_sift: control not applied: $m"; exit 1; }
    run mut; cmp -s $T/ref.out $T/mut.out && { echo "test_sift: control passes: $m"; exit 1; }; :
done
cp $S $T/mut.c
for m in 's/if (b \&\& W(b + 8) \&\& KI_STALE(b)/if (0/' 's/^    if (ki_left_n) ki_left_look(w);//' 's/return W(b + 0x2C) == 1 \&\&/return/' 's/    if (W(b + 0x10) \&\& !left) {/    if (W(b + 0x10) \&\& !off) {/'; do
    sed "$m" $I > $T/i.c; cmp -s $I $T/i.c && { echo "test_sift: control not applied: $m"; exit 1; }
    gcc $O -c -o $T/i.o $T/i.c; run mut; grep -q " 0 contacts wrong" $T/mut.err && { echo "test_sift: control passes: $m"; exit 1; }; :
done
sed 's/const int off = ki_off(w, b)/const int off = 0/' $I > $T/i.c; cmp -s $I $T/i.c && exit 1; gcc $O -c -o $T/i.o $T/i.c; run mut; echo "test_sift: placed every time: $(sed 's/.*; //' $T/mut.err)"
echo "test_sift: PASS"
