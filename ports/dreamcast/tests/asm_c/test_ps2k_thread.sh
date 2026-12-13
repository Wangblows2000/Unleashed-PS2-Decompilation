#!/bin/bash
# Exactness of a dc_ps2k_thread.c change: tests/asm_c/test_ps2k_thread.sh A.c B.c [STEPS] [SEEDS]
# Builds tests/asm_c/test_ps2k_thread.c against each file (stub KOS: tests/asm_c/ps2kt_stub) and requires identical
# traces (every syscall's return value and the full scheduler state after it) for each seed. The traces (~2.5 KB per
# call) are compared as streams (cmp of two pipes), never stored. Also builds MUTANT B (B with its thr_hi update
# removed, if present), whose trace must differ.
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../.." && pwd)
A=$(realpath "$1"); B=$(realpath "$2"); STEPS=${3:-200000}; SEEDS=${4:-"1 2 3 4 5"}
O=$PORT/build-sh4/test_ps2kt.$$; mkdir -p $O; trap 'rm -rf $O' EXIT   # binaries only (on disk, not tmpfs)
cc_() { cc -O1 -w -DDC_EESCHED_HOST -I$T/ps2kt_stub -I$PORT/src/platform -DPS2KT_SRC="\"$1\"" $T/test_ps2k_thread.c -o $2; }
cc_ "$A" $O/ta; cc_ "$B" $O/tb
r=0
for s in $SEEDS; do
  if d=$(cmp <($O/ta $STEPS $s 2>/dev/null) <($O/tb $STEPS $s 2> $O/b.err) 2>&1); then
    echo "seed $s: identical ($(sed 's/.*test: //' $O/b.err))"
  else echo "seed $s: DIFFER: $d"; r=1; fi
done
if grep -q 'if (i >= thr_hi) thr_hi = i + 1;' "$B"; then
  sed 's/if (i >= thr_hi) thr_hi = i + 1;//' "$B" > $O/m.c; cc_ $O/m.c $O/tm
  if d=$(cmp <($O/ta $STEPS 1 2>/dev/null) <($O/tm $STEPS 1 2>/dev/null) 2>&1); then echo "mutant (no thr_hi update) IDENTICAL: test too weak"; r=1
  else echo "mutant (no thr_hi update) differs as required: ${d#*differ: }"; fi
fi
[ $r = 0 ] && echo "test_ps2k_thread: PASS" || echo "test_ps2k_thread: FAIL"
exit $r
