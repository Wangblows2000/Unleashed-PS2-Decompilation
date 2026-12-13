#!/bin/bash
# Exactness of the CRI fast thread-syscall entry points (dc_ps2k_ee_get_tid / refer / change_prio / suspend / resume in
# src/platform/dc_ps2k_thread.c): the test_ps2k_thread.c harness built twice from the same source, routing GetThreadId,
# ChangeThreadPriority, ReferThreadStatus, SuspendThread and ResumeThread through dc_ps2k_thread_call (A) or through the
# fast entry points (B); every call's return value and the full scheduler state after it must be identical (and the
# selectable-thread mask equal to the table: harness EE_SELM check). Three mutants of B (resume without the priority
# test; priority change keeping a lowering holder that is outranked; make_ready without the mask update) must differ.
# usage (from ports/dreamcast): tools/memguard.sh 600 bash tests/asm_c/test_ps2k_fastcalls.sh [STEPS] [SEEDS]
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../.." && pwd)
SRC=$PORT/src/platform/dc_ps2k_thread.c; STEPS=${1:-200000}; SEEDS=${2:-"1 2 3 4 5"}
O=$PORT/build-sh4/test_ps2kfc.$$; mkdir -p $O; trap 'rm -rf $O' EXIT
cc_() { cc -O1 -w -DDC_EESCHED_HOST -DPS2KT_ROUTE=$3 -I$T/ps2kt_stub -I$PORT/src/platform -DPS2KT_SRC="\"$1\"" $T/test_ps2k_thread.c -o $2; }
cc_ "$SRC" $O/ta 1; cc_ "$SRC" $O/tb 2
r=0
for s in $SEEDS; do
  if d=$(cmp <($O/ta $STEPS $s 2>/dev/null) <($O/tb $STEPS $s 2> $O/b.err) 2>&1); then
    echo "seed $s: identical ($(sed 's/.*test: //' $O/b.err))"
  else echo "seed $s: DIFFER: $d"; r=1; fi
done
m1='if (calm(me) \&\& (st == TH_WAITSUSPEND || thr\[id\].prio >= thr\[me\].prio)) {'
m2='if (id == me \&\& calm(me) \&\& (np < op || !outranked(me, np))) {'
grep -q "if (calm(me) && (st == TH_WAITSUSPEND || thr\[id\].prio >= thr\[me\].prio)) {" "$SRC" && grep -q "if (id == me && calm(me) && (np < op || !outranked(me, np))) {" "$SRC" || { echo "mutant anchors not found"; exit 1; }
sed "s/$m1/if (calm(me)) {/" "$SRC" > $O/m1.c
sed "s/$m2/if (id == me \&\& calm(me)) {/" "$SRC" > $O/m2.c
grep -q 'thr\[i\].seq = ++back_seq; sel_upd(i); }' "$SRC" || { echo "mutant 3 anchor not found"; exit 1; }
sed 's/thr\[i\].seq = ++back_seq; sel_upd(i); }/thr[i].seq = ++back_seq; }/' "$SRC" > $O/m3.c   # make_ready, no mask update
for m in 1 2 3; do
  cc_ $O/m$m.c $O/tm$m 2
  if d=$(cmp <($O/ta $STEPS 1 2>/dev/null) <($O/tm$m $STEPS 1 2>/dev/null) 2>&1); then echo "mutant $m IDENTICAL: test too weak"; r=1
  else echo "mutant $m differs as required: ${d#*differ: }"; fi
done
[ $r = 0 ] && echo "test_ps2k_fastcalls: PASS" || echo "test_ps2k_fastcalls: FAIL"
exit $r
