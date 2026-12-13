#!/bin/bash
# Exactness of the CRI fast thread-syscall entry points (dc_ps2k_ee_get_tid / refer / change_prio / suspend / resume in
# src/platform/dc_ps2k_thread.c): the test_ps2k_thread.c harness built twice, routing GetThreadId,
# ChangeThreadPriority, ReferThreadStatus, SuspendThread and ResumeThread through dc_ps2k_thread_call (A) or through the
# fast entry points (B); every call's return value and the full scheduler state after it must be identical (and the
# selectable-thread mask equal to the table: harness EE_SELM check). Also the CRI lock / unlock sequences (pseudo-calls
# 0xC0 / 0xC1): every syscall through dc_ps2k_thread_call (A) against dc_ps2k_ee_cri_lock / _unlock plus the fast entry
# points for the rest (B); and native KOS mutex waits of EE threads (0xC2 / 0xC3: pick_slow's inherited priorities).
# A is built from BASE_SRC when set (e.g. the previous dc_ps2k_thread.c: its general path checks a new fast-path rule
# independently), else from the same file. Seven mutants of B (resume without the priority test; priority change keeping
# a lowering holder that is outranked; make_ready without the mask update; combined unlock skipping a READY server's
# suspend; combined lock skipping a resume that needs the general path; mutex-wait priority change without the
# outranked test; mutex-wait resume without the test that nothing is above the holder) must differ.
# usage (from ports/dreamcast): [BASE_SRC=old.c] tools/memguard.sh 600 bash tests/asm_c/test_ps2k_fastcalls.sh [STEPS] [SEEDS]
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../.." && pwd)
SRC=$PORT/src/platform/dc_ps2k_thread.c; STEPS=${1:-200000}; SEEDS=${2:-"1 2 3 4 5"}
BASE=$(realpath "${BASE_SRC:-$SRC}")
O=$PORT/build-sh4/test_ps2kfc.$$; mkdir -p $O; trap 'rm -rf $O' EXIT
cc_() { cc -O1 -w -DDC_EESCHED_HOST -DPS2KT_ROUTE=$3 -I$T/ps2kt_stub -I$PORT/src/platform -DPS2KT_SRC="\"$1\"" $T/test_ps2k_thread.c -o $2; }
cc_ "$BASE" $O/ta 1; cc_ "$SRC" $O/tb 2
r=0
for s in $SEEDS; do
  if d=$(cmp <($O/ta $STEPS $s 2>/dev/null) <($O/tb $STEPS $s 2> $O/b.err) 2>&1); then
    echo "seed $s: identical ($(sed 's/.*test: //' $O/b.err))"
  else echo "seed $s: DIFFER: $d"; r=1; fi
done
mut() {   # mutant N: fixed-string replacement $2 -> $3 in SRC (the anchor must exist)
  python3 - "$SRC" "$O/m$1.c" "$2" "$3" <<'EOF' || { echo "mutant $1 anchor not found"; exit 1; }
import sys
s = open(sys.argv[1]).read()
if sys.argv[3] not in s: sys.exit(1)
open(sys.argv[2], 'w').write(s.replace(sys.argv[3], sys.argv[4]))
EOF
}
mut 1 '(calm(me) && (st == TH_WAITSUSPEND || thr[id].prio >= thr[me].prio)) || mw_resume' 'calm(me) || mw_resume'
mut 2 '(id == me && calm(me) && (np < op || !outranked(me, np))) || (id == me && mw_keep(me, np))' '(id == me && calm(me)) || (id == me && mw_keep(me, np))'
mut 3 'thr[i].seq = ++back_seq; sel_upd(i); }' 'thr[i].seq = ++back_seq; }'   # make_ready, no mask update
mut 4 '|| fc_suspend(srv, &r)) {' '|| 1) {'
mut 5 '|| fc_resume(me, srv, &r)) k = 2;' '|| (fc_resume(me, srv, &r), 1)) k = 2;'
mut 6 'return calm_mw(me) && !outranked(me, np);' 'return calm_mw(me);'
mut 7 '(p >= thr[me].prio && !outranked(me, thr[me].prio - 1))' '(p >= thr[me].prio)'
for m in 1 2 3 4 5 6 7; do
  cc_ $O/m$m.c $O/tm$m 2; d=""
  for s in $SEEDS; do   # the first seed whose trace differs
    if ! d=$(cmp <($O/ta $STEPS $s 2>/dev/null) <($O/tm$m $STEPS $s 2>/dev/null) 2>&1); then d="seed $s: ${d#*differ: }"; break; fi; d=""
  done
  if [ -z "$d" ]; then echo "mutant $m IDENTICAL: test too weak"; r=1; else echo "mutant $m differs as required: $d"; fi
done
[ $r = 0 ] && echo "test_ps2k_fastcalls: PASS" || echo "test_ps2k_fastcalls: FAIL"
exit $r
