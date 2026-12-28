#!/bin/sh
# Host check of the short ways of src/platform/dc_island.c for bodies that stand still (ki_quiet: 0x5D46C0 + 0x5CABB0, ki_placed: 0x636AB0): the step with and without
# them leaves the same memory (tests/asm_c/test_still.cpp). usage (from ports/dreamcast): sh tests/asm_c/test_still.sh [WORLDS]; ELF=path of SLUS_218.46
set -e
cd "$(dirname "$0")/../.."; ELF=${ELF:-../../orig/SLUS_218.46}; N=${1:-60}
[ -e $ELF ] || { echo "test_still: SKIP (no $ELF)"; exit 0; }
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_still.XXXXXX); trap 'rm -rf $T' EXIT
O="-O1 -w -fno-pie -ffp-contract=off -fno-strict-aliasing -ffunction-sections -fdata-sections"
gcc $O -c -o $T/gf.o src/platform/dc_gamefast.c; g++ $O -I src/game/asm_c -c -o $T/hk.o src/game/asm_c/hk_motion_005D46C0.cpp; g++ $O -c -o $T/h.o tests/asm_c/test_still.cpp
S=src/platform/dc_island.c
run() { gcc $O -c -o $T/i.o $T/$1.c; g++ -no-pie -Wl,-Ttext-segment=0x58000000 -Wl,--gc-sections -Wl,--unresolved-symbols=ignore-all -Wl,-z,lazy -o $T/$1 $T/h.o $T/gf.o $T/hk.o $T/i.o -lm; { timeout 100 $T/$1 $ELF $N > $T/$1.out; } 2> $T/$1.err || { [ $1 = mut ] || { cat $T/$1.err; tail -2 $T/$1.out; exit 1; }; }; }   # (a control may well crash)
sed -e 's/^static uint32_t ki_quiet(uint32_t w, uint32_t is) {/&\n    return 0;/' -e 's/^static int ki_placed(uint32_t w, uint32_t b) {/&\n    return 0;/' $S > $T/ref.c; [ $(diff $S $T/ref.c | grep -c '^>') = 2 ]
(echo 'extern long t_skip, t_placed;'; sed -e 's/how\[n\] = 1;/& t_skip++;/' -e 's/^        return 1;$/        t_placed++; return 1;/' $S) > $T/new.c
run ref; run new; echo "test_still: $(wc -l < $T/new.out) half steps, $(cat $T/new.err)"
cmp $T/ref.out $T/new.out || { echo "test_still: FAIL"; exit 1; }
for m in 's/ki_add(s, b + 0x30, 1)/s/' 's/s = ki_add(s, b + 0xE0, 7);/s = ki_add(s, b + 0x120, 5);/' 's/ki_add(\(ki_add(s, b + 0x30, 1)\), sh, 2)/\1/' 's/ | (H(e) ^ hi);/;/' 's/ \&\& H(p + 4) >= lo//' 's/lo >= H(p - 4) \&\& //' 's/ \&\& H(e + 4) >= hi//' 's/k < 6; k++) H(at/k < 5; k++) H(at/' 's/i == 0 ? W(in + 4)/i == 0 ? 0/'; do
    sed "$m" $S > $T/mut.c; cmp -s $S $T/mut.c && { echo "test_still: control not applied: $m"; exit 1; }
    run mut; cmp -s $T/ref.out $T/mut.out && { echo "test_still: control passes: $m"; exit 1; }; :
done
echo "test_still: PASS"
