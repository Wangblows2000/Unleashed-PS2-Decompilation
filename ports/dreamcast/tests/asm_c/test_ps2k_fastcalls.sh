#!/bin/bash
# Exactness of the CRI fast thread-syscall entry points (dc_ps2k_ee_get_tid / refer / change_prio / suspend / resume in
# src/platform/dc_ps2k_thread.c): the test_ps2k_thread.c harness built twice, routing GetThreadId,
# ChangeThreadPriority, ReferThreadStatus, SuspendThread and ResumeThread through dc_ps2k_thread_call (A) or through the
# fast entry points (B); every call's return value and the full scheduler state after it must be identical (and the
# selectable-thread mask equal to the table: harness EE_SELM check). Also the CRI lock / unlock sequences (pseudo-calls
# 0xC0 / 0xC1, mostly as pairs with other calls -- every syscall kind, from the holder, foreign threads and interrupts --
# inside the lock window): every syscall through dc_ps2k_thread_call (A) against dc_ps2k_ee_cri_lock / _unlock (lazy:
# B's state is printed as the game would see it, the pending lock applied on a copy) plus the fast entry points for the
# rest (B); and native KOS mutex waits of EE threads (0xC2 / 0xC3: pick_slow's inherited priorities); and whole idle pairs
# (0xC4: cri_adxlock_dc.c's server step, lock then at once unlock): A's sequences against dc_ps2k_ee_cri_idle (B).
# A is built from BASE_SRC when set (e.g. the previous dc_ps2k_thread.c: its general path checks a new fast-path rule
# independently), else from the same file. Twenty-four mutants of B (resume without the priority test; priority change keeping
# a lowering holder that is outranked; make_ready without the mask update; combined unlock skipping a READY server's
# suspend; combined lock skipping a resume that needs the general path; mutex-wait priority change without the
# outranked test; mutex-wait resume without the test that nothing is above the holder; five of the lazy lock and four of
# its repeated pairs, two of the repeat unlock's own entry, three of the whole pair, three of deferred threads, below)
# must differ.
# usage (from ports/dreamcast): [BASE_SRC=old.c] tools/memguard.sh 600 bash tests/asm_c/test_ps2k_fastcalls.sh [STEPS] [SEEDS]
#   default seeds: three CRI-heavy (>= 100: every call CRI-like, so lazy pairs and whole pairs occur often) and two mixed
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../.." && pwd)
SRC=$PORT/src/platform/dc_ps2k_thread.c; STEPS=${1:-200000}; SEEDS=${2:-"100 101 102 1 2"}
BASE=$(realpath "${BASE_SRC:-$SRC}")
O=$PORT/build-sh4/test_ps2kfc.$$; mkdir -p $O; trap 'rm -rf $O' EXIT
cc_() { cc -O1 -w -DDC_EESCHED_HOST -DPS2KT_ROUTE=$3 -I$T/ps2kt_stub -I$PORT/src/platform -DPS2KT_SRC="\"$1\"" $T/test_ps2k_thread.c -o $2; }
cc_ "$BASE" $O/ta 1; cc_ "$SRC" $O/tb 2
r=0
for s in $SEEDS; do
  if d=$(cmp <($O/ta $STEPS $s 2>/dev/null) <($O/tb $STEPS $s 2> $O/b.err) 2>&1); then
    if grep -q 'host test:' $O/b.err; then echo "seed $s: identical ($(sed 's/.*test: //' $O/b.err))"
    else echo "seed $s: B did not finish (crash?)"; r=1; fi   # both traces ending early alike is no pass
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
# lazy CRI lock (integration11): applied without the server resume; the syscall dispatcher not applying a pending one;
# the cancelling unlock without the lock's sequence number; without its priority-change test; masked sections not
# applying a pending one
mut 8 'if (lz.sst == TH_SUSPEND) make_ready(lz.srv); else' 'if (0) make_ready(lz.srv); else'
mut 9 'int dc_ps2k_thread(int n, int32_t num, const uint32_t *a, uint32_t *ret) {
    LZ();' 'int dc_ps2k_thread(int n, int32_t num, const uint32_t *a, uint32_t *ret) {'
mut 10 'if (lz.np != lz.op && run) thr[me].seq = ++back_seq;' 'if (0) thr[me].seq = ++back_seq;'
mut 11 'if (chg && !((calm(me) && (np < vp || !outranked2(me, x, np))) || (calm_mw(me) && !outranked2(me, x, np)))) return 0;' ''
mut 12 'int o = irq_disable(); if (__builtin_expect(lz.on, 0)) lz_apply(); return o;' 'int o = irq_disable(); return o;'
# repeated pure pairs (integration15): a re-arm without the same lock priority / server; the repeat unlock without the
# same saved priority; applying n pairs without the earlier pairs' numbers; a pair kept pending that suspends the server
mut 13 '(int)lprio == lz.np && (int)srv == lz.srv && holder() == lz.me' 'holder() == lz.me'
mut 14 'if ((int)svp == lz.svp) { lz.pairs++;' 'if (1) { lz.pairs++;'
mut 15 'back_seq += (int64_t)(lz.pairs - 1) * lz.p;' ''
mut 16 'if (!sus && (chg ? np : vp) == lz.op) {' 'if ((chg ? np : vp) == lz.op) {'
# the repeat unlock's own entry (integration18): without the same saved priority; without the same server
mut 17 'if (lz.on == 1 && lz.pairs && (int)sv_prio == lz.svp && (int)srv == lz.srv' 'if (lz.on == 1 && lz.pairs && (int)srv == lz.srv'
mut 18 'if (lz.on == 1 && lz.pairs && (int)sv_prio == lz.svp && (int)srv == lz.srv' 'if (lz.on == 1 && lz.pairs && (int)sv_prio == lz.svp'
# the whole pair in one step (integration20, pseudo-call 0xC4): one pair counted for a row of them; without the same lock priority;
# without the same server (its test of the saved priority the lock stores against the pair's is kept as in the unlock's
# repeat entry, though a pure pair whose saved priority differs repeats with the same net state)
mut 19 '        lz.pairs += n; st_lzu += n;                       /* the unlock' '        lz.pairs++; st_lzu += n;                       /* the unlock'
mut 20 'if (lz.on == 2 && (int)lprio == lz.np && (int)srv == lz.srv && lz.pairs && lz.op == lz.svp' 'if (lz.on == 2 && (int)srv == lz.srv && lz.pairs && lz.op == lz.svp'
mut 21 'if (lz.on == 2 && (int)lprio == lz.np && (int)srv == lz.srv && lz.pairs && lz.op == lz.svp' 'if (lz.on == 2 && (int)lprio == lz.np && lz.pairs && lz.op == lz.svp'
# another thread's deferred Suspend / Terminate does not end the fast paths (hw-sys2): a lazy lock of a server whose suspend is deferred; the resume not cancelling one; a second suspend of one
# (defer_ok's test of the holder itself is a guard only: the token goes to a deferred thread with `pending` set)
mut 22 'if (tvalid((int)srv) && deferred((int)srv)) return 0;' ''
mut 23 'if (thr[id].dsusp) { thr[id].dsusp = 0; n_defer--; *r = (uint32_t)id; return 1; }' ''
mut 24 'if (!thr[id].dsusp) { thr[id].dsusp = 1; n_defer++; *r = (uint32_t)id; }' 'thr[id].dsusp = 1; n_defer++; *r = (uint32_t)id;'
for m in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24; do
  cc_ $O/m$m.c $O/tm$m 2; d=""
  for s in $SEEDS; do   # the first seed whose trace differs
    if ! d=$(cmp <($O/ta $STEPS $s 2>/dev/null) <($O/tm$m $STEPS $s 2>/dev/null) 2>&1); then d="seed $s: ${d#*differ: }"; break; fi; d=""
  done
  if [ -z "$d" ]; then echo "mutant $m IDENTICAL: test too weak"; r=1; else echo "mutant $m differs as required: $d"; fi
done
# the interrupt between the test of lz.on and the mask (test_ps2k_lzirq.c): right as it is, wrong without the barriers and lz_apply's own test
lzirq() { cc -O2 -w -fno-stack-protector -DDC_EESCHED_HOST -DPS2KT_ROUTE=2 -DPS2KT_IRQ_HOOK -I$T/ps2kt_stub -I$PORT/src/platform -DPS2KT_SRC="\"$1\"" $T/test_ps2k_lzirq.c -o $O/tl && $O/tl; }
lzirq "$SRC" || { echo "lzirq: FAIL"; r=1; }
python3 - "$SRC" $O/nobar.c <<'EOF'
import re, sys
s = open(sys.argv[1]).read(); n = len(s)
s = re.sub(r'#define (irq_disable|irq_restore|ee_lock)\(.*\n', '', s).replace('    if (!on) return;   /* applied already */\n', '')
assert len(s) < n
open(sys.argv[2], 'w').write(s)
EOF
if lzirq $O/nobar.c 2>/dev/null; then echo "lzirq without the barriers: NOT caught, test too weak"; r=1; else echo "lzirq without the barriers: wrong, as required"; fi
[ $r = 0 ] && echo "test_ps2k_fastcalls: PASS" || echo "test_ps2k_fastcalls: FAIL"
exit $r
