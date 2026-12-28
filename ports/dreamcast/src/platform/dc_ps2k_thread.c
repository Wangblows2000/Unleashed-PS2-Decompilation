#include "dc_stackguard.h"
#include <stdlib.h>
#include <malloc.h>
/* PS2 EE kernel: threads and semaphores on KOS.
 *
 * Scheduling model: the EE is a single CPU with strict priority scheduling and NO time slicing among equal
 * priorities (the running thread only loses the CPU by blocking, by a higher priority thread becoming ready,
 * or by Rotate/ChangeThreadPriority). KOS time-slices and ages priorities, so it cannot give that. Instead
 * every PS2 thread is a KOS thread at one fixed KOS priority, but only the thread holding the "EE CPU token"
 * (cur) runs game code; all others sit in sem_wait() on their private gate semaphore. This module owns the
 * ready queues (priority, then FIFO sequence) and hands the token over at every scheduling point, exactly where
 * the EE kernel would reschedule. Consequences / differences vs. the PS2:
 *  - Preemption by a higher priority thread made ready from interrupt context (i-variants called inside a KOS
 *    IRQ, or from a non-EE KOS thread such as the INTC dispatcher) is applied at the EE's interrupt-return
 *    equivalents (docs/ABI_AUDIT.md section 31). The token holder executing code is never interrupted at an
 *    arbitrary pc (it may hold KOS locks: malloc, pager); the wake sets `pending` and the holder yields at its
 *    next poll point: any EE syscall (ps2_syscall), EI (ps2_ei), a native (KOS) wait, or a mutex release.
 *    While the holder is BLOCKED in a native wait (cold page-in, disc / DMA / RPC wait: nwait) it executes no
 *    game code, so a wake preempts it at once (an interrupt window), unless its EE interrupts are disabled
 *    (DI: ps2_di tracks EIE of the holder). It takes the token back at the wait's end (gate), as a preempted EE
 *    thread resumes. A holder that blocks on a KOS mutex gives the token up for the wait and its EE priority is
 *    inherited by the EE thread holding the mutex (KOS mutexes do not exist on the EE; without this a mutex
 *    owner waiting for the token deadlocks). A mutex wait inside DI / DisableDispatch (mlost) lets only the mutex's
 *    EE owners run (transitively), never other EE game code, and the waiter resumes first after the release.
 *    Terminate / SuspendThread of a thread preempted inside native code (it may hold KOS locks) is deferred to
 *    its next poll point (zap / dsusp; ReferThreadStatus already reports the new state).
 *    Non-mutex native waits keep the token (lower priorities never run
 *    where the EE would not run them); they are signalled only by IRQs, timeouts or non-EE KOS threads
 *    (tools/audit/native_waits.py enforces it), so they cannot wait for a token-less EE thread.
 *    If the EE is idle (cur == 0) the woken thread is dispatched immediately from any context.
 *    A holder interrupted while executing GAME code (pc in the game objects' text: dc_gametext_begin..end,
 *    .cold up to __cold_game_end, overlay images) with SR.IMASK 0, EE interrupts and dispatch enabled is
 *    preempted asynchronously, as by the EE's interrupt return (docs/ABI_AUDIT.md section 34): a KOS IRQ or the
 *    dispatcher that leaves `pending` set redirects the holder's saved context to async_entry (signal-style: the
 *    whole irq_context_t is copied below its sp, restored by trapa EE_ASYNC_TRAP), which runs the poll and
 *    resumes. Game code holds no KOS lock itself; native code never calls game code under a KOS mutex (audit in
 *    section 34). Checked from every scheduler pass that leaves `pending` from a foreign / IRQ context and at
 *    every DC vblank (dc_ps2k_async_check), so a deferred Suspend / Terminate (dsusp / zap) or a wake that found
 *    the holder in game code takes effect within one vblank even when it spins without a syscall (b36 title:
 *    thread 2 func_006A4F38 `while (!*(u64*)0x784D98) func_006A4F20();` with SuspendThread deferred).
 *  - Stacks: ThreadParam.stack is ignored (KOS allocates). Size = 2 * stack_size clamped to [8K, 512K] because
 *    translated C frames are larger than MIPS ones. Measured high water (b28, Dragon Road stage, stackguard STK
 *    lines; emulator): thread 2 (PS2 2 KiB) 188 B, 3 (4 KiB) 3,192 B, 4 (4 KiB) 2,888 B, 5 (8 KiB) 772 B,
 *    6 (2 KiB) 808 B, i.e. at most 0.78 x the PS2 size; g57 stk: at most 1,748 B on tids 17-21. 2 x (was 4 x until
 *    integration15, -32 KiB) leaves >= 2.5x margin. The old 64 KiB floor cost 240 KiB of KOS heap
 *    (docs/MEMORY_FIT.md section 16.4 item 4); overflow is still caught by the canary bottom.
 *  - gp_reg is not loaded (translated code addresses globals absolutely).
 *  - ExitThread on the main thread parks it forever (KOS main cannot be torn down).
 *  - Blocking calls (Sleep/WaitSema) made from a KOS thread that is not an EE thread are fatal (no fake success).
 * Thread id 1 = KOS main thread (EE main thread, initial priority 0); created threads get ids 2.. .
 * Return conventions (EE kernel returns -1 for every error): id for Create/Delete/Start/Terminate/Wakeup/
 * Suspend/Resume/ReleaseWait/Signal/Wait/Delete(sema); old priority for ChangeThreadPriority; priority for
 * Rotate; old count for CancelWakeup; thread status (THS_*) for ReferThreadStatus; -1 for PollSema failure.
 * Unverified guesses (no ps2sdk documentation): ReferThreadStatus/Rotate return values, Disable/EnableDispatch
 * return 0, the value Sleep/WaitSema return after ReleaseWaitThread/DeleteSema (-1). */
#include "dc_ps2k.h"
#include <kos.h>
#include <kos/thread.h>
#include <kos/sem.h>
#include <kos/mutex.h>
#include <arch/irq.h>
#include <string.h>

/* Scheduler counters, one "ps2k:" line about every 10 s (st_report, from thread_slow): general-path syscalls by
 * number, fast-path calls (read-only GetThreadId / Refer*, the dc_ps2k_ee_* entries) and EE token handoffs to another
 * thread (each one a KOS context switch). Stats only: read and reset without locking. */
static uint32_t st_sys[0x2A], st_fast, st_hand, st_slow, st_lzl, st_lzu, st_lzr;
/* Lazy CRI ADXPS2 lock (integration11; dc_ps2k_ee_cri_lock / _unlock below): a nest-0 lock whose syscalls would all take
 * their fast paths only records its state changes here; they are applied (lz_apply) by the first scheduler operation
 * that follows -- every masked section of this module starts with ee_lock(), and the unmasked readers (dc_ps2k_thread,
 * ReferThreadStatus, the state report) call LZ() -- or cancelled by the matching unlock, which then makes only the net
 * change of both sequences. Nothing reads or changes EE thread state in between without passing one of those, so every
 * game-visible result (statuses, priorities, ready-queue order, scheduling decisions) is the eager one.
 * Repeated pairs (integration15): a cancelling unlock whose pair leaves no change but sequence numbers ("pure": the
 * holder back at its old priority, the server's status as before) is not applied either; lz.on = 2 keeps it pending.
 * The next lock of the same holder with the same server and priority finds every input of the checks unchanged (any
 * scheduler operation in between would have applied the pair) and only re-arms the record (lz.on = 1, one more pair);
 * its unlock with the same saved priority makes the same decision as the first. A pure pair only moves the holder and
 * the server to the back of the ready order: the last pair's numbers decide the order, the earlier pairs only consume
 * lz.p numbers each, so applying n pairs advances back_seq by (n - 1) * lz.p and makes the last pair's assignments --
 * the same counter and the same sequence numbers as n eager pairs. g57 (before integration11): the CRI ADXPS2 lock /
 * unlock pair was 4.6 ms/f in Dragon Road, 12.9 ms/f at night (ms per rendered frame of slow windows). */
/* The mask as a barrier for this file's statics. GCC keeps KOS's arch_irq_disable as a function of its own and knows that it writes none
 * of them (ipa-reference; the "memory" of the asm inside it does not count): a value read before the call was used again after it. So LZ()
 * lost its second test: thread 4 saw lz.on = 2, the INTC thread applied the record, and thread 4 applied it once more, as a held lock
 * (0x4E: it slept at priority 1 and thread 2, which loops until it is suspended, kept main out for good). */
#define irq_disable() ({ int m_ = irq_disable(); __asm__ volatile("" : : : "memory"); m_; })
#define irq_restore(o) do { int r_ = (o); __asm__ volatile("" : : : "memory"); irq_restore(r_); __asm__ volatile("" : : : "memory"); } while (0)
static struct { int on, me, srv, np, op, sst, svp, chg, p; uint32_t pairs; } lz;
static void lz_apply(void);
static inline int ee_lock(void) { int o = irq_disable(); if (__builtin_expect(lz.on, 0)) lz_apply(); return o; }
#define ee_lock() ({ int l_ = ee_lock(); __asm__ volatile("" : : : "memory"); l_; })   /* its callers: the same */
#define LZ() do { if (__builtin_expect(lz.on, 0)) { int o_ = irq_disable(); if (lz.on) lz_apply(); irq_restore(o_); } } while (0)
#define LZ_REPEAT 1   /* integration15: repeated pure pairs (host test reports them) */
#include <errno.h>
#ifdef DC_EESCHED_HOST
int dc_host_async_inject(int id, kthread_t *k);   /* tests/audit/eesched/harness.c: the coroutine model's redirect */
#else
#define EE_ASYNC_TRAP 0xCA                        /* async_entry's resume trap (dc_vmem.c's pager resume uses 0xC9) */
static void async_trap(irq_t code, irq_context_t *ctx, void *data);
static uint32_t async_fpscr;                      /* C-level FPSCR (thread context at ee_init) for async_entry */
#endif
extern volatile uint32_t dc_wide_hi[4] __attribute__((weak));   /* wide_ind.c (game link only) */
extern uint32_t dc_ee_sa __attribute__((weak));                 /* dc_mips_rt.c: EE SA register */

#define MAX_THR  32         /* 144 bytes each and a word in every bit loop; the game starts five (ids 2 to 6, 39 runs of c24 and c25) */
#define MAX_SEMA 128
#define TH_RUN 0x01
#define TH_READY 0x02
#define TH_WAIT 0x04
#define TH_SUSPEND 0x08
#define TH_WAITSUSPEND 0x0c
#define TH_DORMANT 0x10
#define TW_NONE 0
#define TW_SLEEP 1
#define TW_SEMA 2

typedef struct { int32_t status; uint32_t func, stack; int32_t stack_size; uint32_t gp, init_prio, cur_prio, attr, option; } ps2_thread_param;
typedef struct { ps2_thread_param p; uint32_t wait_type, wait_id, wakeup_count; } ps2_thread_status;   /* 0x30 bytes */
typedef struct { int32_t count, max_count, init_count, wait_threads; uint32_t attr, option; } ps2_sema_param;

static struct {
    int used, status;
    kthread_t *k;
    semaphore_t gate;                    /* token gate: thread runs only after being signalled */
    uint32_t func, stack, stack_size, gp, attr, option, arg;
    int init_prio, prio;
    int64_t seq;                         /* ready-queue order within a priority (lower = earlier) */
    int wakeups, wait_type, wait_id;
    int64_t wseq;                        /* semaphore wait order */
    int32_t wake_ret;
    int nwait;                           /* kthread blocked in a native KOS wait (dc_ps2k_nblock_begin..end) */
    void *nmutex;                        /* ... on this KOS mutex: not selectable, EE priority inherited by the owner */
    int mlost;                           /* lost the token to a mutex wait with EE interrupts / dispatch disabled: first */
    int nat;                             /* inside native code at a non-clean point (native wait, gate wait in a hook) */
    int zap, dsusp;                      /* Terminate / SuspendThread while nat: applied at its next poll point */
    int nio;                             /* in pure platform I/O (dc_ps2k_io_begin..end): token given away, not selectable */
    int di;                              /* EE interrupts disabled (EIE = 0) while not holding the token */
    uint32_t sv_argsp, sv_hi[4], sv_sa;  /* translated-call globals across a native wait (another EE thread may run) */
} thr[MAX_THR];
static struct { int used; int32_t count, max, init; uint32_t attr, option; } sema[MAX_SEMA];

static int cur;                          /* thread id holding the EE CPU token, 0 = EE idle */
static int inited, dispatch_off;
#define pending dc_ps2k_pending
extern volatile uint32_t dc_dma_chain_serial __attribute__((weak));   /* dc_ps2hw.c "transfer serial" */
volatile int dc_ps2k_pending;            /* deferred preemption / zap: the holder runs dc_ps2k_thread_poll at a poll point */
kthread_t *volatile dc_ee_run_k;         /* thr[cur].k: ps2_di / ps2_ei track the holder's EIE in dc_ee_run_di */
volatile int dc_ee_run_di;
static int n_mutex_wait, n_mlost, n_defer;   /* threads with nmutex / mlost / zap|dsusp: pick() and hooks skip at 0 */
#define deferred(i) (thr[i].zap || thr[i].dsusp)
static int64_t back_seq, front_seq, wait_seq;
/* One past the highest thread slot ever allocated (slots never shrink it): the table scans stop there. Slots at or
 * above it were never used (static zero-init), so every scan's result is unchanged; pick() runs at every scheduling
 * point under irq_disable (1.31 ms/frame in the b19 attract, docs/SH4_PERF.md). */
static int thr_hi = 2;
/* Selectable threads (used, RUN / READY, not in pure I/O) as a bitmask: bit i of selm[i >> 5]. Updated (irqs disabled)
 * wherever one of those three fields changes, so pick() and outranked() visit only the selectable threads (typically 1-3
 * of thr_hi) in ascending id order, as the table scans did. The CRI ADXPS2 unlock's priority restore ran an
 * outranked() scan over every slot ~3.3k times/s in Dragon Road (~1.3% CPU). EE_SELM: test_ps2k_thread.c checks the
 * mask against the table after every call. */
#define EE_SELM 1
static uint32_t selm[MAX_THR / 32];
static inline int selectable(int i) {
    return thr[i].used && (unsigned)(thr[i].status - TH_RUN) <= (unsigned)(TH_READY - TH_RUN) && !thr[i].nio;
}
static inline void sel_upd(int i) {   /* irqs disabled */
    uint32_t b = 1u << (i & 31);
    if (selectable(i)) selm[i >> 5] |= b; else selm[i >> 5] &= ~b;
}
static inline int low_bit(uint32_t m) {   /* index of the lowest set bit (m != 0) */
    static const uint8_t db[32] = { 0, 1, 28, 2, 29, 14, 24, 3, 30, 22, 20, 15, 25, 17, 4, 8, 31, 27, 13, 23, 21, 19,
                                    16, 7, 26, 12, 18, 6, 11, 5, 10, 9 };
    return db[((m & -m) * 0x077CB531u) >> 27];
}

#define SP_THPRI 1u                      /* SA_THPRI: semaphore wakes highest priority waiter first */

static void ee_init(void) {
    if (inited) return;
    inited = 1;
    memset(&thr[1], 0, sizeof thr[1]);
    thr[1].used = 1; thr[1].status = TH_RUN; thr[1].k = thd_get_current(); thr[1].prio = thr[1].init_prio = 0;
    { int o = ee_lock(); sel_upd(1); irq_restore(o); }
    sem_init(&thr[1].gate, 0);
    cur = 1;
    dc_ee_run_k = thr[1].k; dc_ee_run_di = 0;
#ifndef DC_EESCHED_HOST
    async_fpscr = __builtin_sh_get_fpscr();
    irq_set_handler(IRQ_TRAP_CODE(EE_ASYNC_TRAP), async_trap, NULL);
#endif
}
/* Best selectable thread: RUN / READY, not in pure I/O; lowest priority, then lowest ready-queue sequence. The common
 * case (no native mutex wait, no mlost) is this inline scan; pick_slow keeps its large frame off the hot path (EE
 * thread syscalls run at about 27k/s in the title and Dragon Road, CRI ADXPS2 lock/unlock: docs/SH4_PERF.md). */
static int pick_slow(void) __attribute__((noinline));
static inline int pick(void) {
    if (__builtin_expect(n_mutex_wait | n_mlost, 0)) return pick_slow();
    int best = 0, bp = 0;
    int64_t bs = 0;
    for (int w = 0; w < MAX_THR / 32; w++)
        for (uint32_t m = selm[w]; m; m &= m - 1) {
            int i = w * 32 + low_bit(m), p = thr[i].prio;
            if (!best || p < bp || (p == bp && thr[i].seq < bs)) { best = i; bp = p; bs = thr[i].seq; }
        }
    return best;
}
static int pick_slow(void) {
    int best = 0;
    /* a native mutex wait is in progress: waiters are not selectable, the mutex owner inherits their priority
     * (transitively), and a thread that lost the token with EIE / dispatch disabled comes first */
    int eff[MAX_THR];
    for (int i = 1; i < thr_hi; i++) eff[i] = thr[i].mlost ? -1 : thr[i].prio;
    for (int pass = 0, ch = 1; ch && pass < thr_hi; pass++) {
        ch = 0;
        for (int i = 1; i < thr_hi; i++) {
            if (!thr[i].used || !thr[i].nmutex) continue;
            kthread_t *h = ((mutex_t *)thr[i].nmutex)->holder;
            if (h) for (int j = 1; j < thr_hi; j++)
                if (thr[j].used && thr[j].k == h && eff[i] < eff[j]) { eff[j] = eff[i]; ch = 1; }
        }
    }
    /* a thread waiting for a mutex with EIE / dispatch disabled (mlost): only it and the EE owners of the mutexes it
     * waits for (transitively) may run, so no other EE thread runs game code inside its critical section; with a
     * non-EE owner the EE stays idle until the release */
    char ok[MAX_THR];
    for (int i = 1; i < thr_hi; i++) ok[i] = !n_mlost || thr[i].mlost;
    for (int pass = 0, ch = n_mlost; ch && pass < thr_hi; pass++) {
        ch = 0;
        for (int i = 1; i < thr_hi; i++) {
            if (!ok[i] || !thr[i].used || !thr[i].nmutex) continue;
            kthread_t *h = ((mutex_t *)thr[i].nmutex)->holder;
            if (h) for (int j = 1; j < thr_hi; j++) if (!ok[j] && thr[j].used && thr[j].k == h) { ok[j] = 1; ch = 1; }
        }
    }
    for (int i = 1; i < thr_hi; i++)
        if (ok[i] && thr[i].used && (thr[i].status == TH_RUN || thr[i].status == TH_READY) && !thr[i].nmutex && !thr[i].nio
            && (!best || eff[i] < eff[best] || (eff[i] == eff[best] && thr[i].seq < thr[best].seq))) best = i;
    return best;
}
/* Caller's EE id if it holds the token in thread context, else 0. */
static inline int holder(void) {
    int c = cur;
    if (!c || irq_inside_int() || thr[c].k != thd_current) return 0;
    return c;
}
/* The holder `me` with no preemption owed: nothing pending, dispatch enabled, no native mutex wait / mlost, not itself
 * deferred. Then cur is the best selectable thread (every scheduling pass that leaves a better one selectable either
 * switches or sets `pending`), so a change that only improves cur's own key, or makes another thread selectable with a
 * worse key, leaves pick() == cur and sched_locked(me) a no-op; the syscalls skip it (exactness:
 * tests/asm_c/test_ps2k_thread.sh traces, tests/audit/eesched/run.py invariants). */
static inline int calm(int me) { return me && !pending && !dispatch_off && !(n_mutex_wait | n_mlost) && !deferred(me); }
/* A selectable thread other than me with priority <= p: it would beat me once I sit at priority p with the newest
 * ready-queue sequence (the calm holder lowering itself; pick() order otherwise). */
static inline int outranked(int me, int p) {
    for (int w = 0; w < MAX_THR / 32; w++)
        for (uint32_t m = selm[w] & ~(w == me >> 5 ? 1u << (me & 31) : 0u); m; m &= m - 1)
            if (thr[w * 32 + low_bit(m)].prio <= p) return 1;
    return 0;
}
/* The same decisions while EE threads wait for KOS mutexes (n_mutex_wait > 0; not a DI / dispatch-off wait: n_mlost 0).
 * pick_slow then ranks by inherited priorities: a waiter's priority passes to the EE owner of its mutex (transitively),
 * so every inherited key is >= the lowest waiter priority. A waiter is READY (it was the holder when its wait began, and
 * a Suspend / Terminate of it is deferred: it stays READY), so it is in selm and outranked() sees its priority. Hence the
 * holder changing to priority p with no other selm thread at or above p is the unique best (every other key > p, its
 * own = p); and a holder with no other selm thread above its priority (so its key is its priority) stays the best when a
 * thread not above it becomes ready (that thread's key >= the holder's; a tie goes to the older sequence: the holder).
 * Without this every CRI ADXPS2 lock / unlock call
 * took the general path and its pick_slow pass while a thread waited for the pager mutex (b55 Dragon Road, one 10 s
 * window: ChangeThreadPriority 6291 + ResumeThread 3145 general calls, ~110 samples). */
static inline int calm_mw(int me) { return me && n_mutex_wait && !pending && !dispatch_off && !n_mlost && !deferred(me); }
static inline int mw_keep(int me, int np) { return calm_mw(me) && !outranked(me, np); }
static inline int mw_resume(int me, int waiting, int p) {
    return calm_mw(me) && (waiting || (p >= thr[me].prio && !outranked(me, thr[me].prio - 1)));
}
/* Reschedule (irqs disabled). me = calling EE thread id or 0. Returns 1 if the caller must wait on its gate. */
static void async_kick(void);
static int sched_locked0(int me);
static int sched_locked(int me) {
    int w = sched_locked0(me);
    if (pending && !w) async_kick();   /* left pending from a foreign / IRQ context: preempt the holder in game code */
    return w;
}
static int sched_locked0(int me) {
    int best;
    if (cur && thr[cur].status == TH_RUN && dispatch_off && !n_mlost && !thr[cur].nmutex) return 0;
    best = pick();
    if (best == cur) { pending = cur && deferred(cur); return 0; }
    if (cur && thr[cur].status == TH_RUN) {
        /* from foreign context the holder is preempted only while blocked in a native wait (it runs no game code)
         * with EE interrupts enabled; otherwise deferred to its next poll point */
        if (me != cur && (!thr[cur].nwait || (dc_ee_run_di && !thr[cur].nmutex))) { pending = 1; return 0; }
        thr[cur].status = TH_READY;
        /* preempted thread heads its level, unless an equal-priority thread won on queue order: Rotate /
         * ChangeThreadPriority moved cur to the back of its level, and heading it again undid the rotation (the
         * old code switched back at the next scheduling point) */
        if (!best || thr[best].prio != thr[cur].prio || thr[best].seq > thr[cur].seq) {
            int64_t sq = thr[cur].seq;
            thr[cur].seq = --front_seq;
            if ((n_mutex_wait || n_mlost) && best && pick() != best) thr[cur].seq = sq;   /* inherited priorities: equal */
        }
    }
    if (cur) thr[cur].di = dc_ee_run_di;     /* EIE is part of the EE thread context */
    st_hand += best != cur;
    if (&dc_dma_chain_serial) dc_dma_chain_serial += best != cur;   /* dc_ps2hw.c: another EE thread runs game code */
    cur = best;
    dc_ee_run_k = best ? thr[best].k : NULL; dc_ee_run_di = best ? thr[best].di : 0;
    int was_mlost = 0;
    if (best) {
        thr[best].status = TH_RUN;
        if (thr[best].mlost) { thr[best].mlost = 0; n_mlost--; was_mlost = 1; }
        if (!thr[best].nwait) sem_signal(&thr[best].gate);   /* blocked in a native wait: takes it at the wait's end */
    }
    pending = best && deferred(best);
    if (was_mlost) { int b2 = pick(); pending |= b2 && b2 != best; }   /* won by mlost precedence, not by priority */
    return me && me != cur;
}
/* Reschedule from a state change and block if the token moved on. */
static void resched(int me) {
    int old = ee_lock();
    int w = sched_locked(me);
    irq_restore(old);
    if (w) sem_wait(&thr[me].gate);
}
static void zap_exit(int me);
static void dsusp_apply(int me);
/* Poll point (EE syscall, EI, thread syscall): apply deferred preemption in the holder's own context. */
void dc_ps2k_thread_poll(void) {
    if (!inited || !pending) return;
    int me = holder();
    if (!me) return;
    if (thr[me].zap) zap_exit(me);
    if (thr[me].dsusp) dsusp_apply(me);
    while (pending && !dc_ee_run_di && !dispatch_off && holder() == me) resched(me);   /* a wake may land while we
                                                                                       * return from the gate */
}
int dc_ps2k_cur_thread(void) { return cur; }

/* ---- asynchronous preemption of a holder executing game code (docs/ABI_AUDIT.md section 34) ---- */
static unsigned async_n;                 /* redirects (state report) */
/* The redirected holder, in its own thread context at a clean point (game code: no KOS lock held, nat 0). Like
 * dc_ps2k_thread_poll, plus the translated-call globals and errno of the interrupted game code (another EE thread
 * may run before it resumes). */
void dc_ps2k_async_run(int me) {
    uint32_t argsp = dc_mips_argsp, hi[4] = {0, 0, 0, 0}, sa = 0;
    if (dc_wide_hi) for (int k = 0; k < 4; k++) hi[k] = dc_wide_hi[k];
    if (&dc_ee_sa) sa = dc_ee_sa;
    int e = errno;
    if (holder() == me) {
        if (thr[me].zap) zap_exit(me);
        if (thr[me].dsusp) dsusp_apply(me);
        while (pending && !dc_ee_run_di && !dispatch_off && holder() == me) resched(me);
    }
    dc_mips_argsp = argsp;
    if (dc_wide_hi) for (int k = 0; k < 4; k++) dc_wide_hi[k] = hi[k];
    if (&dc_ee_sa) dc_ee_sa = sa;
    errno = e;
}
#ifndef DC_EESCHED_HOST
extern char dc_gametext_begin[] __attribute__((weak)), dc_gametext_end[] __attribute__((weak));   /* src/gametext */
/* asm names: the linker script symbols carry no C underscore prefix (a plain declaration referred to ___cold_start,
 * undefined, so the weak refs were 0 and a holder spinning in .cold code was never preempted asynchronously) */
extern char __cold_start[] __asm__("__cold_start") __attribute__((weak));                   /* coldsplit.py */
extern char __cold_game_end[] __asm__("__cold_game_end") __attribute__((weak));
int dc_overlay_contains(uint32_t a) __attribute__((weak));
static int game_pc(uint32_t pc) {
    uintptr_t b = (uintptr_t)dc_gametext_begin, e = (uintptr_t)dc_gametext_end;
    if (b && e && pc >= b && pc < e) return 1;
    b = (uintptr_t)__cold_start; e = (uintptr_t)__cold_game_end;
    if (b && e && pc >= b && pc < e) return 1;
    return dc_overlay_contains ? dc_overlay_contains(pc) : 0;
}
static void async_entry(irq_context_t *save, int me) __attribute__((noreturn, used));
static void async_entry(irq_context_t *save, int me) {
    dc_ps2k_async_run(me);
    register irq_context_t *a4 __asm__("r4") = save;
    __asm__ volatile("trapa %1" :: "r"(a4), "i"(EE_ASYNC_TRAP) : "memory");
    for (;;) ;
}
static void async_trap(irq_t code, irq_context_t *ctx, void *data) {   /* the interrupted game context, whole */
    (void)code; (void)data;
    memcpy(ctx, (const void *)(uintptr_t)ctx->r[4], sizeof *ctx);
}
/* irqs disabled; k is not executing (foreign thread) or is the interrupted thread of this IRQ: its full register
 * state is k->context (entry.s saves it there; a voluntary switch stores pc = pr, inside KOS, never game text) */
static int async_inject(int id, kthread_t *k) {
    irq_context_t *c = &k->context;
    if ((c->sr & 0x100000F0u) || !game_pc(c->pc)) return 0;   /* SR.BL / IMASK set, or not game code */
    uint32_t save = (c->r[15] - (uint32_t)sizeof *c - 32u) & ~31u;   /* below the game sp: SH has no red zone */
    memcpy((void *)(uintptr_t)save, c, sizeof *c);
    c->pc = (uint32_t)(uintptr_t)async_entry; c->pr = 0;
    c->r[4] = save; c->r[5] = (uint32_t)id;
    c->r[15] = save - 16u;
    c->fpscr = async_fpscr;
    return 1;
}
#else
#define async_inject dc_host_async_inject
#endif
/* irqs disabled */
static void async_kick(void) {
    if (!pending || !cur || thr[cur].status != TH_RUN || !thr[cur].k) return;
    if (dc_ee_run_di || dispatch_off || thr[cur].nat || thr[cur].nwait) return;
    if (!irq_inside_int() && thd_get_current() == thr[cur].k) return;   /* the holder itself: its own poll points */
    if (async_inject(cur, thr[cur].k)) async_n++;
}
/* KOS vblank IRQ and the INTC dispatcher loop: a pending preemption / deferred Suspend or Terminate the holder left
 * itself (returning from native code into a game loop) reaches it within one vblank */
void dc_ps2k_async_check(void) {
    if (!inited || !pending) return;
    int old = ee_lock();
    async_kick();
    irq_restore(old);
}

static void clear_zap(int i) {   /* irqs disabled */
    if (thr[i].zap) { thr[i].zap = 0; n_defer--; }
    if (thr[i].dsusp) { thr[i].dsusp = 0; n_defer--; }
}
static void make_ready(int i) { thr[i].status = TH_READY; thr[i].seq = ++back_seq; sel_upd(i); }
/* irqs disabled: the recorded lock's changes, exactly as its fast paths make them (fc_prio, then fc_resume) */
static void lz_apply(void) {
    int me = lz.me, on = lz.on;
    if (!on) return;   /* applied already */
    lz.on = 0;
    if (on == 2) {   /* pure pairs: the earlier ones' numbers, then the last one's assignments in eager order */
        int run = thr[me].status == TH_RUN || thr[me].status == TH_READY;
        back_seq += (int64_t)(lz.pairs - 1) * lz.p;
        if (lz.np != lz.op && run) thr[me].seq = ++back_seq;        /* lock: ChangeThreadPriority */
        if (lz.sst == TH_SUSPEND) thr[lz.srv].seq = ++back_seq;     /* lock: ResumeThread (unlock: suspended again) */
        if (lz.chg && run) thr[me].seq = ++back_seq;                /* unlock: ChangeThreadPriority back */
        return;
    }
    back_seq += (int64_t)lz.pairs * lz.p;   /* a lock re-armed after pure pairs */
    if (lz.np != lz.op) {
        thr[me].prio = lz.np;
        if (thr[me].status == TH_RUN || thr[me].status == TH_READY) thr[me].seq = ++back_seq;
    }
    if (lz.sst == TH_SUSPEND) make_ready(lz.srv); else if (lz.sst == TH_WAITSUSPEND) thr[lz.srv].status = TH_WAIT;
}
/* A wait ended for thread i with result r (irqs disabled). */
static void wake_wait(int i, int32_t r) {
    thr[i].wake_ret = r; thr[i].wait_type = TW_NONE; thr[i].wait_id = 0;
    if (thr[i].status == TH_WAITSUSPEND) thr[i].status = TH_SUSPEND; else make_ready(i);
}
static int tvalid(int id) { return id >= 1 && id < MAX_THR && thr[id].used; }
static int semvalid(uint32_t id) { return id >= 1 && id < MAX_SEMA && sema[id].used; }

static void *thr_stk[MAX_THR]; static size_t thr_stk_sz[MAX_THR];
void dc_ps2k_stack_report(void) { dc_stack_report(); }
/* PROF builds (src/prof/dc_prof.c idle attribution, read in its sample interrupt): the EE state of kthread k, 0 if it
 * is no EE thread: id | status << 8 | wait_type << 16 | nwait << 20 | nio << 21 | token holder << 22 | nmutex << 23 |
 * (wait_id & 0xFF) << 24. Reads only. */
uint32_t dc_ps2k_prof_ee(const kthread_t *k) {
    if (!inited || !k) return 0;
    for (int i = 1; i < thr_hi; i++)
        if (thr[i].used && thr[i].k == k)
            return (uint32_t)i | (uint32_t)(thr[i].status & 0xFF) << 8 | (uint32_t)(thr[i].wait_type & 0xF) << 16 |
                   (thr[i].nwait ? 1u << 20 : 0) | (thr[i].nio ? 1u << 21 : 0) | (cur == i ? 1u << 22 : 0) |
                   (thr[i].nmutex ? 1u << 23 : 0) | ((uint32_t)thr[i].wait_id & 0xFFu) << 24;
    return 0;
}
/* Hang diagnosis (watchdog late report): every EE thread's status / wait / kthread pc, and the semaphores it waits on. */
void dc_ps2k_state_report(void) {
    LZ();
    printf("ps2k: cur %d dispatch_off %d pending %d async %u\n", cur, dispatch_off, pending, async_n);
    for (int i = 1; i < thr_hi; i++) {
        if (!thr[i].used) continue;
        printf("ps2k: thr %d st %02x prio %d func %08lx wait %d/%d wake %d nwait %d%s%s%s di %d k %p pc %08lx pr %08lx", i,
               thr[i].status, thr[i].prio, (unsigned long)thr[i].func, thr[i].wait_type, thr[i].wait_id, thr[i].wakeups,
               thr[i].nwait, thr[i].nmutex ? " mutex" : "", thr[i].mlost ? " mlost" : "", thr[i].zap ? " zap" : thr[i].dsusp ? " dsusp" : "",
               i == cur ? dc_ee_run_di : thr[i].di, (void *)thr[i].k,
               thr[i].k ? (unsigned long)thr[i].k->context.pc : 0ul, thr[i].k ? (unsigned long)thr[i].k->context.pr : 0ul);
        if (thr[i].wait_type == TW_SEMA && semvalid((uint32_t)thr[i].wait_id))
            printf(" sema count %ld max %ld", (long)sema[thr[i].wait_id].count, (long)sema[thr[i].wait_id].max);
        printf("\n");
    }
}
/* ---- hang report (dc_hwwatch.c; read only, target only: the host models stub KOS) ---- */
#ifndef DC_EESCHED_HOST
int dc_ps2k_gate_of(const void *obj) {          /* EE id whose token gate obj is, else 0 */
    for (int i = 1; i < thr_hi; i++) if (thr[i].used && obj == (const void *)&thr[i].gate) return i;
    return 0;
}
int dc_ps2k_hang_hdr(char *b, int n) {
    return snprintf(b, (size_t)n, "ee cur%d pd%d do%d di%d mw%d ml%d", cur, pending, dispatch_off, dc_ee_run_di, n_mutex_wait, n_mlost);
}
#endif
static void *thread_entry(void *p) {
    int id = (int)(uintptr_t)p;
    sem_wait(&thr[id].gate);               /* wait for the EE CPU token */
    CALL1(mips_resolve(thr[id].func), thr[id].arg);
    /* returning from the entry function = ExitThread (crt0 return stub) */
    int old = ee_lock();
    thr[id].status = TH_DORMANT; thr[id].wakeups = 0; thr[id].k = NULL; clear_zap(id); sel_upd(id);
    sched_locked(id);
    irq_restore(old);
    thd_exit(0);
}
static uint32_t thread_exit(int del) {
    int me = holder();
    if (!me) dc_ps2k_fatal("ExitThread from non-EE thread", 0x23);
    int old = ee_lock();
    thr[me].status = TH_DORMANT; thr[me].wakeups = 0; thr[me].wait_type = TW_NONE; clear_zap(me);
    if (del && me != 1) thr[me].used = 0;
    sel_upd(me);
    if (me != 1) thr[me].k = NULL;
    sched_locked(me);
    irq_restore(old);
    if (me == 1) for (;;) sem_wait(&thr[1].gate);   /* main thread cannot be torn down: park */
    thd_exit(0);
}
static void remove_k(kthread_t *k) { if (k) thd_destroy(k); }
/* TerminateThread of a thread inside a native wait: it may hold KOS locks there (pager, disc queue), so its kthread
 * cannot be destroyed; it runs on to its next poll point as the token holder and exits there. */
static void zap_exit(int me) {
    int old = ee_lock();
    clear_zap(me);
    thr[me].status = TH_DORMANT; thr[me].wakeups = 0; thr[me].wait_type = TW_NONE; thr[me].k = NULL; sel_upd(me);
    sched_locked(me);
    irq_restore(old);
    thd_exit(0);
}
static void dsusp_apply(int me) {   /* deferred SuspendThread, at a clean point */
    int old = ee_lock();
    thr[me].dsusp = 0; n_defer--;
    thr[me].status = TH_SUSPEND; sel_upd(me);
    int w = sched_locked(me);
    irq_restore(old);
    if (w) sem_wait(&thr[me].gate);
}

/* Zombie KOS threads from iTerminateThread in interrupt context are destroyed here (thread context). */
static kthread_t *zombie[MAX_THR];
static int nzombie;
static void reap(void) {
    while (nzombie && !irq_inside_int()) {
        int old = ee_lock(); kthread_t *k = zombie[--nzombie]; irq_restore(old);
        remove_k(k);
    }
}

static int32_t sema_wake_one(int s) {   /* wake best waiter of sema s; returns 1 if one woken (irqs disabled) */
    int best = 0;
    for (int i = 1; i < thr_hi; i++)
        if (thr[i].used && (thr[i].status == TH_WAIT || thr[i].status == TH_WAITSUSPEND) && thr[i].wait_type == TW_SEMA && thr[i].wait_id == s) {
            if (!best) best = i;
            else if (sema[s].attr & SP_THPRI) { if (thr[i].prio < thr[best].prio || (thr[i].prio == thr[best].prio && thr[i].wseq < thr[best].wseq)) best = i; }
            else if (thr[i].wseq < thr[best].wseq) best = i;
        }
    if (!best) return 0;
    wake_wait(best, s);
    return 1;
}
static int sema_waiters(int s) {
    int n = 0;
    for (int i = 1; i < thr_hi; i++)
        if (thr[i].used && (thr[i].status == TH_WAIT || thr[i].status == TH_WAITSUSPEND) && thr[i].wait_type == TW_SEMA && thr[i].wait_id == s) n++;
    return n;
}

/* ReferThreadStatus(id or 0 = self, ee_thread_status_t *) -> status */
static inline uint32_t refer_status(uint32_t a0, uint32_t a1) {
    int id = a0 ? (int)a0 : cur;
    ps2_thread_status *st = (ps2_thread_status *)(uintptr_t)a1;
    if (!tvalid(id)) return (uint32_t)-1;
    int32_t ts = thr[id].zap ? TH_DORMANT : thr[id].dsusp ? TH_SUSPEND : thr[id].status;   /* deferred terminate / suspend */
    if (st) {
        st->p.status = ts; st->p.func = thr[id].func; st->p.stack = thr[id].stack;
        st->p.stack_size = (int32_t)thr[id].stack_size; st->p.gp = thr[id].gp;
        st->p.init_prio = (uint32_t)thr[id].init_prio; st->p.cur_prio = (uint32_t)thr[id].prio;
        st->p.attr = thr[id].attr; st->p.option = thr[id].option;
        st->wait_type = (uint32_t)thr[id].wait_type; st->wait_id = (uint32_t)thr[id].wait_id;
        st->wakeup_count = (uint32_t)thr[id].wakeups;
    }
    return (uint32_t)ts;
}
static uint32_t thread_call(int n, int32_t num, const uint32_t *a, int *ok) {
    (void)num;
    uint32_t a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3], a4 = a[4];
    int me, old, w;
    ee_init();
    switch (n) {
    case 0x20: {   /* CreateThread(ThreadParam*) -> id */
        const ps2_thread_param *tp = (const ps2_thread_param *)(uintptr_t)a0;
        if (!tp || !tp->func || tp->init_prio > 127) return (uint32_t)-1;
        old = ee_lock();
        for (int i = 2; i < MAX_THR; i++)
            if (!thr[i].used) {
                memset(&thr[i], 0, sizeof thr[i]);
                if (i >= thr_hi) thr_hi = i + 1;
                thr[i].used = 1; thr[i].status = TH_DORMANT; thr[i].func = tp->func; thr[i].stack = tp->stack;
                thr[i].stack_size = (uint32_t)tp->stack_size; thr[i].gp = tp->gp; thr[i].attr = tp->attr; thr[i].option = tp->option;
                thr[i].init_prio = thr[i].prio = (int)tp->init_prio;
                sem_init(&thr[i].gate, 0);
                sel_upd(i);   /* DORMANT: clear, as for the unused slot */
                irq_restore(old);
                return (uint32_t)i;
            }
        irq_restore(old);
        return (uint32_t)-1;
    }
    case 0x21: {   /* DeleteThread(id): only DORMANT */
        int id = (int)a0;
        if (id < 2 || !tvalid(id) || thr[id].status != TH_DORMANT || thr[id].zap) return (uint32_t)-1;
        thr[id].used = 0;   /* DORMANT: not selectable before or after (selm unchanged) */
        return (uint32_t)id;
    }
    case 0x22: {   /* StartThread(id, arg) */
        int id = (int)a0;
        if (id < 2 || !tvalid(id) || thr[id].status != TH_DORMANT || thr[id].zap) return (uint32_t)-1;
        size_t ss = (size_t)thr[id].stack_size * 2;
        if (ss < 0x2000) ss = 0x2000;
        if (ss > 0x80000) ss = 0x80000;
        thr[id].arg = a1; thr[id].prio = thr[id].init_prio; thr[id].wakeups = 0; thr[id].wait_type = TW_NONE; thr[id].di = 0;
        sem_destroy(&thr[id].gate); sem_init(&thr[id].gate, 0);
        /* own stack with a canary-filled bottom: translated frames are far larger than the EE ones, so overflow
         * (which silently corrupts neighbouring KOS heap blocks, e.g. other threads' saved contexts) is detected */
        if (!thr_stk[id] || thr_stk_sz[id] != ss) { free(thr_stk[id]); thr_stk[id] = memalign(32, ss); thr_stk_sz[id] = ss; }
        if (!thr_stk[id]) return (uint32_t)-1;
        dc_stack_register((uintptr_t)thr_stk[id], (uintptr_t)thr_stk[id] + ss, "ee", id, 1);
        kthread_attr_t at = { .create_detached = true, .stack_size = ss, .stack_ptr = thr_stk[id], .prio = PRIO_DEFAULT, .label = "ps2" };
        {   struct mallinfo mi = mallinfo();
            printf("ps2k: StartThread %d: creating (kos heap used %u KiB, arena free %u KiB, prio %d)\n", id,
                   (unsigned)(mi.uordblks >> 10), (unsigned)(mi.fordblks >> 10), thd_get_current()->prio); }
        kthread_t *k = thd_create_ex(&at, thread_entry, (void *)(uintptr_t)id);
        printf("ps2k: StartThread %d func %08x ps2 stack %08x+%u -> kos stack %u, kthread %p\n", id, (unsigned)thr[id].func,
               (unsigned)thr[id].stack, (unsigned)thr[id].stack_size, (unsigned)ss, (void *)k);
        if (!k) return (uint32_t)-1;
        old = ee_lock();
        thr[id].k = k; make_ready(id);
        me = holder();
        w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)id;
    }
    case 0x23: return thread_exit(0);   /* ExitThread */
    case 0x24: return thread_exit(1);   /* ExitDeleteThread */
    case 0x25: case 0x26: {   /* TerminateThread / iTerminateThread */
        int id = (int)a0;
        if (id < 2 || !tvalid(id) || thr[id].status == TH_DORMANT || id == cur) return (uint32_t)-1;
        old = ee_lock();
        if (thr[id].nat || thr[id].zap) {   /* inside native code (may hold KOS locks): deferred (zap_exit) */
            if (thr[id].dsusp) { thr[id].dsusp = 0; n_defer--; }
            if (!thr[id].zap) { thr[id].zap = 1; n_defer++; }
            irq_restore(old);
            return (uint32_t)id;
        }
        kthread_t *k = thr[id].k;
        thr[id].status = TH_DORMANT; thr[id].wakeups = 0; thr[id].wait_type = TW_NONE; thr[id].k = NULL; sel_upd(id);
        if (irq_inside_int()) { if (k && nzombie < MAX_THR) zombie[nzombie++] = k; k = NULL; }
        irq_restore(old);
        remove_k(k);
        return (uint32_t)id;
    }
    case 0x27: dispatch_off = 1; return 0;                 /* DisableDispatchThread */
    case 0x28: dispatch_off = 0; resched(holder()); return 0;   /* EnableDispatchThread */
    case 0x29: case 0x2A: {   /* ChangeThreadPriority / i: returns old priority */
        int id = a0 ? (int)a0 : cur;
        int np = (int)a1;
        if (!tvalid(id) || np < 0 || np > 127) return (uint32_t)-1;
        old = ee_lock();
        int op = thr[id].prio;
        if (np != op) {
            me = holder();
            /* the calm holder changing its own priority stays the best when raising, and when lowering unless another
             * selectable thread is at or above the new priority (CRI ADXPS2 lock/unlock: ~6.6k calls/s in Dragon Road) */
            int keep = id == me && ((calm(me) && (np < op || !outranked(me, np))) || mw_keep(me, np));
            thr[id].prio = np;
            if (thr[id].status == TH_RUN || thr[id].status == TH_READY) thr[id].seq = ++back_seq;
            w = keep ? 0 : sched_locked(me);
        } else { me = 0; w = 0; }
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)op;
    }
    case 0x2B: case 0x2C: {   /* RotateThreadReadyQueue(prio) */
        int p = (int)a0, first = 0;
        if (p < 0 || p > 127) return (uint32_t)-1;
        old = ee_lock();
        for (int i = 1; i < thr_hi; i++)
            if (thr[i].used && thr[i].prio == p && (thr[i].status == TH_RUN || thr[i].status == TH_READY) && (!first || thr[i].seq < thr[first].seq)) first = i;
        if (first) thr[first].seq = ++back_seq;
        me = holder(); w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)p;
    }
    case 0x2D: case 0x2E: {   /* ReleaseWaitThread / i */
        int id = (int)a0;
        if (!tvalid(id) || id == cur || (thr[id].status != TH_WAIT && thr[id].status != TH_WAITSUSPEND)) return (uint32_t)-1;
        old = ee_lock();
        wake_wait(id, -1);
        me = holder(); w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)id;
    }
    case 0x2F: return (uint32_t)(cur ? cur : 1);   /* GetThreadId: the holder's id (cur), else cur / 1 likewise */
    case 0x30: case 0x31: return refer_status(a0, a1);   /* ReferThreadStatus(id, ee_thread_status_t*) -> status */
    case 0x32: {   /* SleepThread */
        me = holder();
        if (!me) dc_ps2k_fatal("SleepThread from non-EE thread", 0x32);
        old = ee_lock();
        if (thr[me].wakeups > 0) { thr[me].wakeups--; irq_restore(old); return 0; }
        thr[me].status = TH_WAIT; thr[me].wait_type = TW_SLEEP; thr[me].wait_id = 0; thr[me].wake_ret = 0; sel_upd(me);
        w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)thr[me].wake_ret;
    }
    case 0x33: case 0x34: {   /* WakeupThread / iWakeupThread */
        int id = (int)a0;
        if (!tvalid(id) || thr[id].status == TH_DORMANT) return (uint32_t)-1;
        old = ee_lock();
        if (id != cur && (thr[id].status == TH_WAIT || thr[id].status == TH_WAITSUSPEND) && thr[id].wait_type == TW_SLEEP) wake_wait(id, 0);
        else thr[id].wakeups++;
        me = holder(); w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)id;
    }
    case 0x35: case 0x36: {   /* CancelWakeupThread / i: returns cancelled count */
        int id = a0 ? (int)a0 : cur;
        if (!tvalid(id) || thr[id].status == TH_DORMANT) return (uint32_t)-1;
        old = ee_lock(); int c = thr[id].wakeups; thr[id].wakeups = 0; irq_restore(old);
        return (uint32_t)c;
    }
    case 0x37: case 0x38: {   /* SuspendThread / i */
        int id = (int)a0;
        if (!tvalid(id) || id == cur || thr[id].zap) return (uint32_t)-1;
        old = ee_lock();
        if (thr[id].nat && thr[id].status == TH_READY) {   /* preempted inside native code (KOS locks): deferred */
            int r = thr[id].dsusp ? -1 : id;
            if (!thr[id].dsusp) { thr[id].dsusp = 1; n_defer++; }
            irq_restore(old);
            return (uint32_t)r;
        }
        if (thr[id].status == TH_READY) { thr[id].status = TH_SUSPEND; sel_upd(id); }
        else if (thr[id].status == TH_WAIT) thr[id].status = TH_WAITSUSPEND;
        else { irq_restore(old); return (uint32_t)-1; }
        me = holder(); w = pending ? sched_locked(me) : 0;   /* the suspended thread may have been the pending one */
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)id;
    }
    case 0x39: case 0x3A: {   /* ResumeThread / i */
        int id = (int)a0;
        if (!tvalid(id)) return (uint32_t)-1;
        old = ee_lock();
        if (thr[id].dsusp) {   /* not yet applied: cancelled */
            thr[id].dsusp = 0; n_defer--;
            me = holder(); w = pending ? sched_locked(me) : 0;
            irq_restore(old);
            if (w) sem_wait(&thr[me].gate);
            return (uint32_t)id;
        }
        if (thr[id].status == TH_SUSPEND) make_ready(id);
        else if (thr[id].status == TH_WAITSUSPEND) thr[id].status = TH_WAIT;
        else { irq_restore(old); return (uint32_t)-1; }
        /* calm holder: id is still waiting, or queued last behind cur (newest sequence) unless its priority is higher */
        me = holder();
        w = (calm(me) && (thr[id].status == TH_WAIT || thr[id].prio >= thr[me].prio)) ||
            mw_resume(me, thr[id].status == TH_WAIT, thr[id].prio) ? 0 : sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)id;
    }
    case 0x3C: {   /* SetupThread(gp, stack, stack_size, args, root_func) -> initial sp of main thread */
        (void)a0; (void)a3; (void)a4;
        uint32_t top = (a1 == 0xFFFFFFFFu || a2 == 0xFFFFFFFFu) ? 0x01FFF000u : a1 + a2;   /* default: below top of 32 MiB */
        thr[1].stack = a1; thr[1].stack_size = a2;
        return top & ~0xFu;
    }
    case 0x40: {   /* CreateSema(ee_sema_t*) -> id */
        const ps2_sema_param *sp = (const ps2_sema_param *)(uintptr_t)a0;
        if (!sp) return (uint32_t)-1;
        old = ee_lock();
        for (int i = 1; i < MAX_SEMA; i++)
            if (!sema[i].used) {
                sema[i].used = 1; sema[i].count = sp->init_count; sema[i].max = sp->max_count; sema[i].init = sp->init_count;
                sema[i].attr = sp->attr; sema[i].option = sp->option;
                irq_restore(old);
                return (uint32_t)i;
            }
        irq_restore(old);
        return (uint32_t)-1;
    }
    case 0x41: case 0x49: {   /* DeleteSema / iDeleteSema: waiters released with error */
        if (!semvalid(a0)) return (uint32_t)-1;
        old = ee_lock();
        for (int i = 1; i < MAX_THR; i++)
            if (thr[i].used && (thr[i].status == TH_WAIT || thr[i].status == TH_WAITSUSPEND) && thr[i].wait_type == TW_SEMA && thr[i].wait_id == (int)a0) wake_wait(i, -1);
        sema[a0].used = 0;
        me = holder(); w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return a0;
    }
    case 0x42: case 0x43: {   /* SignalSema / iSignalSema: hand to best waiter, else count++ (fails at max_count) */
        if (!semvalid(a0)) return (uint32_t)-1;
        old = ee_lock();
        if (!sema_wake_one((int)a0)) {
            if (sema[a0].count >= sema[a0].max) { irq_restore(old); return (uint32_t)-1; }
            sema[a0].count++;
        }
        me = holder(); w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return a0;
    }
    case 0x44: {   /* WaitSema(id) -> id, or -1 if the sema is deleted / wait released */
        if (!semvalid(a0)) return (uint32_t)-1;
        me = holder();
        old = ee_lock();
        if (sema[a0].count > 0) { sema[a0].count--; irq_restore(old); return a0; }
        if (!me) { irq_restore(old); dc_ps2k_fatal("WaitSema would block in non-EE thread", 0x44); }
        thr[me].status = TH_WAIT; thr[me].wait_type = TW_SEMA; thr[me].wait_id = (int)a0; thr[me].wseq = ++wait_seq; thr[me].wake_ret = (int32_t)a0; sel_upd(me);
        w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)thr[me].wake_ret;
    }
    case 0x45: case 0x46: {   /* PollSema / iPollSema: id on success, -1 if count is zero */
        if (!semvalid(a0)) return (uint32_t)-1;
        old = ee_lock();
        int okp = sema[a0].count > 0;
        if (okp) sema[a0].count--;
        irq_restore(old);
        return okp ? a0 : (uint32_t)-1;
    }
    case 0x47: case 0x48: {   /* ReferSemaStatus(id, ee_sema_t*) / i */
        ps2_sema_param *sp = (ps2_sema_param *)(uintptr_t)a1;
        if (!semvalid(a0)) return (uint32_t)-1;
        if (sp) {
            sp->count = sema[a0].count; sp->max_count = sema[a0].max; sp->init_count = sema[a0].init;
            sp->wait_threads = sema_waiters((int)a0); sp->attr = sema[a0].attr; sp->option = sema[a0].option;
        }
        return a0;
    }
    default:
        *ok = 0;
        return 0;
    }
}
static int thread_slow(int n, int32_t num, const uint32_t *a, uint32_t *ret) __attribute__((noinline));
/* Nothing for the general path to do first at this poll point: no zombie, no pending preemption, and the caller itself
 * has no deferred Terminate / Suspend. One of another thread stays until that thread runs again: a low-priority thread
 * suspended inside native code never does while the game is over its frame time, and with "none anywhere" as the test
 * every CRI lock / unlock of the stage then took the general path (hw-sys2 Dragon Road: 1780 calls, 5.4 ms an update).
 * The fast paths look at the deferral of the thread they change. */
static __attribute__((noinline)) int defer_ok(void) { return !(nzombie | pending) && !deferred(holder()); }
static inline int fast_ok(void) {
    return inited && (__builtin_expect(!(n_defer | nzombie | pending), 1) || (n_defer && defer_ok()));
}
int dc_ps2k_thread(int n, int32_t num, const uint32_t *a, uint32_t *ret) {
    LZ();
    if (!((n >= 0x20 && n <= 0x3C && n != 0x3B) || (n >= 0x40 && n <= 0x49))) return 0;
    /* read-only GetThreadId / ReferThreadStatus with nothing owed at this poll point (fast_ok): the general path would only re-check those. ~13k calls/s from CRI ADXPS2
     * lock/unlock; the general path keeps its large frame out of this one. */
    if ((n == 0x2F || n == 0x30 || n == 0x31) && fast_ok()) {
        *ret = n == 0x2F ? (uint32_t)(cur ? cur : 1) : refer_status(a[0], a[1]);
        st_fast++;
        return 1;
    }
    return thread_slow(n, num, a, ret);
}
static void st_report(void) {
#ifndef DC_EESCHED_HOST
    static uint64_t last;
    const uint64_t now = timer_ms_gettime64();
    if (now - last < 10000) return;
    char b[360];
    int o = snprintf(b, sizeof b, "ps2k: %lu ms: slow %lu fast %lu handoffs %lu lazy CRI %lu/%lu repeat %lu | by number:",
                     (unsigned long)(now - last), (unsigned long)st_slow, (unsigned long)st_fast, (unsigned long)st_hand,
                     (unsigned long)st_lzu, (unsigned long)st_lzl, (unsigned long)st_lzr);
    for (int k = 0; k < 0x2A; k++)
        if (st_sys[k] && o < (int)sizeof b - 16) o += snprintf(b + o, sizeof b - o, " %x:%lu", k + 0x20, (unsigned long)st_sys[k]);
    printf("%s\n", b);
    memset(st_sys, 0, sizeof st_sys); st_fast = st_hand = st_slow = st_lzl = st_lzu = st_lzr = 0; last = now;
#endif
}
static int thread_slow(int n, int32_t num, const uint32_t *a, uint32_t *ret) {
    int ok = 1;
    st_sys[n - 0x20]++;
    if (n_defer) { int me = holder(); if (me && thr[me].zap) zap_exit(me); if (me && thr[me].dsusp) dsusp_apply(me); }
    *ret = thread_call(n, num, a, &ok);
    if (ok) {
        reap();
        if (pending) dc_ps2k_thread_poll();
    }
    if (!(++st_slow & 255)) st_report();
    return ok;
}
/* EE thread syscall n (0x20-0x49, thread-context number) from native platform code: exactly what ps2_syscall does for
 * these numbers (the INTC and sys modules own none of them; deferred preemption on return), without a translated
 * syscall stub. Arguments a2.. are 0: no call in this range that a caller here uses reads them. */
uint32_t dc_ps2k_thread_call(int n, uint32_t a0, uint32_t a1) {
    uint32_t a[6] = { a0, a1, 0, 0, 0, 0 }, r;
    if (!dc_ps2k_thread(n, n, a, &r)) dc_ps2k_fatal("thread call", n);
    if (pending) dc_ps2k_thread_poll();
    return r;
}

/* ---- native (KOS) waits of EE threads: docs/ABI_AUDIT.md section 31 ----
 * Every KOS block goes through genwait_wait (sem / cond / mutex / thd_sleep / DMA waits), linked with
 * -Wl,--wrap=genwait_wait,--wrap=genwait_wake_one,--wrap=mutex_unlock (Makefile GAME_WRAPS). Only the token holder's waits do anything.
 * begin runs with irqs disabled inside the KOS primitive and never blocks; end may wait on the gate, after the
 * primitive's own wait, which every KOS primitive tolerates (sem: the unit was handed over / the timeout path
 * re-counts; mutex: the lock loop re-checks the holder; cond: re-locks the mutex afterwards). */
static int mutex_msg(const char *m) { return m && !strncmp(m, "mutex_lock", 10); }   /* KOS mutex.c genwait message */
int dc_ps2k_nblock_begin(void *obj, const char *msg) {
    if (!inited) return 0;
    int old = ee_lock();
    int me = holder();
    if (me) {
        thr[me].nwait = thr[me].nat = 1;
        thr[me].sv_argsp = dc_mips_argsp;
        if (dc_wide_hi) for (int k = 0; k < 4; k++) thr[me].sv_hi[k] = dc_wide_hi[k];
        if (&dc_ee_sa) thr[me].sv_sa = dc_ee_sa;
        if (mutex_msg(msg)) {
            thr[me].nmutex = obj; n_mutex_wait++;
            if ((dc_ee_run_di || dispatch_off) && !thr[me].mlost) { thr[me].mlost = 1; n_mlost++; }
            sched_locked(me);                        /* the owner (or the best other thread) takes the token */
        } else if (pending && !dc_ee_run_di) sched_locked(me);   /* interrupt window: deferred preemption now */
    }
    irq_restore(old);
    return me;
}
void dc_ps2k_nblock_end(int me) {
    if (!me) return;
    int old = ee_lock();
    thr[me].nwait = 0;
    if (thr[me].nmutex) { thr[me].nmutex = 0; n_mutex_wait--; }
    int lost = cur != me;
    if (lost) sched_locked(0);                       /* foreign: may hand it back now (signals our gate) or defer */
    irq_restore(old);
    if (lost) sem_wait(&thr[me].gate);
    /* a wake that landed between the hand-back and our return from the gate is applied here (no game code ran) */
    while (pending && !dc_ee_run_di && !dispatch_off && !deferred(me) && holder() == me) resched(me);
    thr[me].nat = 0;
    dc_mips_argsp = thr[me].sv_argsp;
    if (dc_wide_hi) for (int k = 0; k < 4; k++) dc_wide_hi[k] = thr[me].sv_hi[k];
    if (&dc_ee_sa) dc_ee_sa = thr[me].sv_sa;
}
/* After a mutex release: waiters KOS woke become selectable again; the releasing holder applies a pending preemption
 * at once unless it runs with irqs masked (inside a KOS primitive such as cond_wait, or EE DI): then it stays deferred. */
void dc_ps2k_mutex_unlocked(void *m) {
    int old = ee_lock(), w = 0, me;
    for (int i = 1; i < thr_hi; i++)
        if (thr[i].used && thr[i].nmutex == m && (!thr[i].k || thr[i].k->state != STATE_WAIT || thr[i].k->wait_obj != m)) {
            thr[i].nmutex = 0; n_mutex_wait--;
        }
    me = holder();
    if (me && !(old & 0xF0) && !dc_ee_run_di) w = sched_locked(me); else sched_locked(0);
    irq_restore(old);
    if (w) {
        int pn = thr[me].nat;
        thr[me].nat = 1;                             /* parked inside native code (possibly under outer locks) */
        sem_wait(&thr[me].gate);
        while (pending && !dc_ee_run_di && !dispatch_off && !deferred(me) && holder() == me) resched(me);
        thr[me].nat = pn;
    }
}
/* ---- pure platform I/O of an EE thread (docs/ABI_AUDIT.md section 36) ----
 * On the PS2 a game I/O request (sound RPC, CD read) puts the EE thread to sleep in the kernel until the IOP answers,
 * and the other EE threads (lower priorities included) run meanwhile. Here native code serves the request in the
 * caller (disc reads, inflate, sound RAM upload), so for that time the token goes to the best other ready EE thread:
 * io_begin is a blocking EE wait, io_end the wakeup (the caller takes the token back at its priority, through its gate,
 * like a woken EE thread). Only outside DI / DisableDispatch (where the EE would not switch either). The bracketed
 * code must run no game code and must not hold a KOS mutex that game code or another EE thread can take. */
int dc_ps2k_io_begin(void) {
    if (!inited) return 0;
    int old = ee_lock();
    int me = holder();
    if (me && !dc_ee_run_di && !dispatch_off && !thr[me].nio && !thr[me].nwait) {
        thr[me].nio = thr[me].nat = 1; sel_upd(me);
        thr[me].sv_argsp = dc_mips_argsp;
        if (dc_wide_hi) for (int k = 0; k < 4; k++) thr[me].sv_hi[k] = dc_wide_hi[k];
        if (&dc_ee_sa) thr[me].sv_sa = dc_ee_sa;
        sched_locked(me);                            /* the best other ready thread, or EE idle */
    } else me = 0;
    irq_restore(old);
    return me;
}
void dc_ps2k_io_end(int me) {
    if (!me) return;
    int old = ee_lock();
    thr[me].nio = 0; sel_upd(me);
    int lost = cur != me;
    if (lost) sched_locked(0);                       /* EE idle: ours now; a running holder: deferred to its poll point */
    irq_restore(old);
    if (lost) sem_wait(&thr[me].gate);
    while (pending && !dc_ee_run_di && !dispatch_off && !deferred(me) && holder() == me) resched(me);
    thr[me].nat = 0;
    dc_mips_argsp = thr[me].sv_argsp;
    if (dc_wide_hi) for (int k = 0; k < 4; k++) dc_wide_hi[k] = thr[me].sv_hi[k];
    if (&dc_ee_sa) dc_ee_sa = thr[me].sv_sa;
}
extern int __real_genwait_wait(void *obj, const char *mesg, unsigned int timeout) __attribute__((weak));
/* Threads inside genwait_wait by a hash of what they wait for. genwait_wake_one (every mutex_unlock calls it, some 60 an update, nearly always for
 * nobody) searches KOS's queue only if there may be one. The count rises before the thread is queued and falls after it has run again: never
 * too low. A waker changes its object first and asks then (mutex holder, semaphore count); a waiter tests the object and gets here with
 * interrupts off all along: so it is counted before the waker looks, or it has seen the change. A thread destroyed asleep stays counted: that
 * hash is searched from then on. */
static volatile uint8_t gw_n[256] __attribute__((aligned(32)));      /* with 32, some ten sleepers shared theirs with KOS's store queue mutex and the IOP lock: 27 needless searches an update */
static inline volatile uint8_t *gw_of(const void *obj) { const uint32_t a = (uint32_t)(uintptr_t)obj; return &gw_n[(a >> 2 ^ a >> 10) & 255]; }
static inline void gw_add(const void *obj, int d) { const int old = irq_disable(); *gw_of(obj) += (uint8_t)d; irq_restore(old); }
extern void __real_genwait_wake_one(const void *obj) __attribute__((weak));
void __wrap_genwait_wake_one(const void *obj) { if (*gw_of(obj)) __real_genwait_wake_one(obj); }
int __wrap_genwait_wait(void *obj, const char *mesg, unsigned int timeout) {
    gw_add(obj, 1);
    int me = dc_ps2k_nblock_begin(obj, mesg);
    int r = __real_genwait_wait(obj, mesg, timeout);
    gw_add(obj, -1);
    if (me) { int e = errno; dc_ps2k_nblock_end(me); errno = e; }
    return r;
}
extern int __real_mutex_unlock(mutex_t *m) __attribute__((weak));
/* The usual case here, 35-50 times an update: a thread's own mutex, locked once. The same steps in the same order as KOS's (an interrupt between
 * two of them finds what it finds there), without its four calls. Anything else is KOS's. */
int __wrap_mutex_unlock(mutex_t *m) {
    kthread_t *const me = thd_current;
    int r = 0;
    if (me && m->holder == me && m->count == 1 && !irq_inside_int()) {
        m->count = 0; __asm__ volatile("" ::: "memory");
        m->holder = NULL; __asm__ volatile("" ::: "memory");
        me->prio = me->real_prio; __asm__ volatile("" ::: "memory");
        __wrap_genwait_wake_one(m);
    } else r = __real_mutex_unlock(m);
    if (n_mutex_wait | pending) dc_ps2k_mutex_unlocked(m);   /* also a poll point for a deferred preemption */
    return r;
}
/* The five thread syscalls of the CRI ADXPS2 lock / unlock (cri_adxlock_dc.c; ~26k calls/s in Dragon Road), each
 * equal to dc_ps2k_thread_call(n, ...): when nothing is owed at this point (fast_ok above) and the call needs no scheduling pass -- the cases thread_call itself skips
 * sched_locked for: the calm holder raising / lowering its own priority (keep), SuspendThread with nothing pending,
 * ResumeThread whose thread stays waiting or queues behind the calm holder -- the state change is made here in one
 * interrupt-masked step, without the argument block, the syscall dispatch and the general path's frame. Any other case
 * (checked before anything is changed) takes dc_ps2k_thread_call. Exactness: tests/asm_c/test_ps2k_fastcalls.sh. */
/* as dc_ps2k_thread_call on return: a preemption an interrupt left pending meanwhile is taken here */
static inline uint32_t fast_done(uint32_t r) { st_fast++; if (pending) dc_ps2k_thread_poll(); return r; }
uint32_t dc_ps2k_ee_get_tid(void) {   /* GetThreadId 0x2F */
    if (fast_ok()) return fast_done((uint32_t)(cur ? cur : 1));
    return dc_ps2k_thread_call(0x2F, 0, 0);
}
uint32_t dc_ps2k_ee_refer(uint32_t id, uint32_t st) {   /* ReferThreadStatus 0x30 */
    LZ();
    if (fast_ok()) return fast_done(refer_status(id, st));
    return dc_ps2k_thread_call(0x30, id, st);
}
/* Fast-path cores (irqs disabled, fast_ok(), me = holder()): 1 = done, result in *r; 0 = the call needs
 * dc_ps2k_thread_call (nothing changed). Shared by the single entry points and the CRI lock / unlock sequences below. */
static inline int fc_prio(int me, uint32_t a0, uint32_t a1, uint32_t *r) {   /* ChangeThreadPriority */
    int id = a0 ? (int)a0 : cur, np = (int)a1;
    *r = (uint32_t)-1;
    if (!tvalid(id) || np < 0 || np > 127) return 1;
    int op = thr[id].prio;
    *r = (uint32_t)op;
    if (np == op) return 1;
    if ((id == me && calm(me) && (np < op || !outranked(me, np))) || (id == me && mw_keep(me, np))) {
        thr[id].prio = np;
        if (thr[id].status == TH_RUN || thr[id].status == TH_READY) thr[id].seq = ++back_seq;
        return 1;
    }
    return 0;
}
static inline int fc_suspend(uint32_t a0, uint32_t *r) {   /* SuspendThread */
    int id = (int)a0;
    *r = (uint32_t)-1;
    if (!tvalid(id) || id == cur || thr[id].zap) return 1;
    if (thr[id].nat && thr[id].status == TH_READY) {   /* preempted inside native code: deferred, as thread_call */
        if (!thr[id].dsusp) { thr[id].dsusp = 1; n_defer++; *r = (uint32_t)id; }
        return 1;
    }
    if (thr[id].status == TH_READY) { thr[id].status = TH_SUSPEND; sel_upd(id); }
    else if (thr[id].status == TH_WAIT) thr[id].status = TH_WAITSUSPEND;
    else return 1;
    *r = (uint32_t)id;   /* pending == 0: no scheduling pass (thread_call: w = pending ? sched_locked : 0) */
    return 1;
}
static inline int fc_resume(int me, uint32_t a0, uint32_t *r) {   /* ResumeThread */
    int id = (int)a0;
    *r = (uint32_t)-1;
    if (!tvalid(id)) return 1;
    if (thr[id].dsusp) { thr[id].dsusp = 0; n_defer--; *r = (uint32_t)id; return 1; }   /* not yet applied: cancelled */
    int st = thr[id].status;
    if (st != TH_SUSPEND && st != TH_WAITSUSPEND) return 1;
    /* thread_call's calm test, evaluated on the state after the change (make_ready / WAIT touch none of its inputs) */
    if ((calm(me) && (st == TH_WAITSUSPEND || thr[id].prio >= thr[me].prio)) || mw_resume(me, st == TH_WAITSUSPEND, thr[id].prio)) {
        if (st == TH_SUSPEND) make_ready(id); else thr[id].status = TH_WAIT;
        *r = (uint32_t)id;
        return 1;
    }
    return 0;
}
uint32_t dc_ps2k_ee_change_prio(uint32_t a0, uint32_t a1) {   /* ChangeThreadPriority 0x29 */
    int old = ee_lock();
    uint32_t r;
    if (fast_ok() && fc_prio(holder(), a0, a1, &r)) { irq_restore(old); return fast_done(r); }
    irq_restore(old);
    return dc_ps2k_thread_call(0x29, a0, a1);
}
uint32_t dc_ps2k_ee_suspend(uint32_t a0) {   /* SuspendThread 0x37 */
    int old = ee_lock();
    uint32_t r;
    if (fast_ok() && fc_suspend(a0, &r)) { irq_restore(old); return fast_done(r); }
    irq_restore(old);
    return dc_ps2k_thread_call(0x37, a0, 0);
}
uint32_t dc_ps2k_ee_resume(uint32_t a0) {   /* ResumeThread 0x39 */
    int old = ee_lock();
    uint32_t r;
    if (fast_ok() && fc_resume(holder(), a0, &r)) { irq_restore(old); return fast_done(r); }
    irq_restore(old);
    return dc_ps2k_thread_call(0x39, a0, 0);
}
/* The CRI ADXPS2 lock / unlock syscall sequences (cri_adxlock_dc.c) as one call each, ~3.3k pairs/s in Dragon Road
 * (b54 title window: the five entry points above 2.9% of busy samples, mostly their interrupt mask / unmask):
 *   lock:   GetThreadId; ChangeThreadPriority(id, lprio); the stores *sv_prio = old priority, *sv_tid = id; if srv:
 *           ReferThreadStatus(srv) and, for SUSPEND / WAITSUSPEND, ResumeThread(srv)
 *   unlock: if srv: ReferThreadStatus(srv) and, unless SUSPEND / WAITSUSPEND (or -1), SuspendThread(srv); GetThreadId;
 *           ChangeThreadPriority(id, sv_prio)
 * made in one interrupt-masked step for as long as each call would take its fast path (the same cores, on the state
 * the earlier calls leave; ReferThreadStatus without a buffer changes nothing). Returns how far it got: 0 nothing (the
 * caller makes every call), 1 the first part (lock: through the stores; unlock: the server suspend; the caller makes
 * the rest), 2 everything. With no other EE code running between the calls (nothing is pending, and interrupts are
 * masked), the order of the stores and the server state change is not observable; a preemption an interrupt leaves
 * pending is taken once at the end, after the stores, as at the last call's fast_done. Exactness:
 * tests/asm_c/test_ps2k_fastcalls.sh (against dc_ps2k_thread_call) and tests/asm_c/test_cri_adxlock.sh. */
/* Lazy lock: the holder's lock (id = cur) whose ChangeThreadPriority and ResumeThread would both be fast (the tests of
 * fc_prio and fc_resume, the latter with the holder at its new priority) is recorded, not applied. */
static int lz_lock(int me, int id, uint32_t lprio, uint32_t srv) {
    int np = (int)lprio;
    if (!me || id != me || np < 0 || np > 127) return 0;
    int op = thr[me].prio, sst = 0;
    if (np != op && !((calm(me) && (np < op || !outranked(me, np))) || mw_keep(me, np))) return 0;
    if (srv) {
        uint32_t s = refer_status(srv, 0);
        if (tvalid((int)srv) && deferred((int)srv)) return 0;   /* its status is not the reported one: eager calls */
        if (s == TH_SUSPEND || s == TH_WAITSUSPEND) {
            int r = (int)srv, st = thr[r].status, ok;
            thr[me].prio = np;
            ok = (calm(me) && (st == TH_WAITSUSPEND || thr[r].prio >= thr[me].prio)) || mw_resume(me, st == TH_WAITSUSPEND, thr[r].prio);
            thr[me].prio = op;
            if (!ok) return 0;
            sst = st;
        }
    }
    lz.me = me; lz.srv = (int)srv; lz.np = np; lz.op = op; lz.sst = sst; lz.pairs = 0; lz.on = 1;
    return 1;
}
/* outranked() with a second thread left out (one the same step suspends) */
static inline int outranked2(int me, int x, int p) {
    for (int w = 0; w < MAX_THR / 32; w++)
        for (uint32_t m = selm[w] & ~(w == me >> 5 ? 1u << (me & 31) : 0u) & ~(w == x >> 5 ? 1u << (x & 31) : 0u); m; m &= m - 1)
            if (thr[w * 32 + low_bit(m)].prio <= p) return 1;
    return 0;
}
/* Lazy unlock: the recorded lock's holder unlocking with the same server, every call of the unlock fast on the state the
 * lock would have left (server READY again -> SUSPEND, WAIT -> WAITSUSPEND; or SuspendThread of a server the lock did
 * not resume; ChangeThreadPriority back from the lock priority, tested without the server it suspends). Then only the
 * net change is made: the sequence numbers the eager calls would have taken, in their order, the server suspend if it
 * was not the lock's, the holder's final priority. 0: nothing changed (the caller applies the lock and goes eager). */
static int lz_unlock(uint32_t srv, uint32_t svp) {
    int me = holder(), r = (int)srv, sus = 0;
    if (lz.on != 1 || !me || me != lz.me || r != lz.srv) return 0;
    if (lz.pairs) {
        if ((int)svp == lz.svp) { lz.pairs++; lz.on = 2; return 1; }   /* the same pure pair again */
        back_seq += (int64_t)lz.pairs * lz.p; lz.pairs = 0;          /* the earlier pairs' numbers, then as a first one */
    }
    if (srv) {
        if (lz.sst == TH_SUSPEND) { if (thr[r].nat) return 0; }   /* READY again: a native-parked one takes the general path */
        else if (!lz.sst) {
            uint32_t s = refer_status(srv, 0);
            if (s != TH_SUSPEND && s != TH_WAITSUSPEND && tvalid(r) && r != cur && !thr[r].zap) {
                if (thr[r].status == TH_READY) { if (thr[r].nat) return 0; sus = 1; }
                else if (thr[r].status == TH_WAIT) sus = 2;
            }
        }
    }
    int vp = lz.np, np = (int)svp, chg = np >= 0 && np <= 127 && np != vp, x = sus == 1 ? r : me;
    if (chg && !((calm(me) && (np < vp || !outranked2(me, x, np))) || (calm_mw(me) && !outranked2(me, x, np)))) return 0;
    int run = thr[me].status == TH_RUN || thr[me].status == TH_READY;
    if (!sus && (chg ? np : vp) == lz.op) {   /* pure: kept pending (lz.on = 2) */
        lz.svp = (int)svp; lz.chg = chg; lz.p = (lz.np != lz.op && run) + (lz.sst == TH_SUSPEND) + (chg && run);
        lz.pairs = 1; lz.on = 2;
        return 1;
    }
    lz.on = 0;
    if (lz.np != lz.op && run) thr[me].seq = ++back_seq;          /* the lock's ChangeThreadPriority */
    if (lz.sst == TH_SUSPEND) thr[r].seq = ++back_seq;             /* its ResumeThread (make_ready), suspended again */
    if (sus == 1) { thr[r].status = TH_SUSPEND; sel_upd(r); } else if (sus == 2) thr[r].status = TH_WAITSUSPEND;
    thr[me].prio = vp;
    if (chg) { thr[me].prio = np; if (run) thr[me].seq = ++back_seq; }
    return 1;
}
/* The repeated pure pair (g67 DR: 31.9k of 33.1k locks and 32.5k unlocks per 10 s) runs only the small entries below;
 * everything else is the out-of-line rest, which repeats their tests (integration18: the one large function set up a
 * 76-byte frame and saved registers for every call; 1.06 ms/f for both in g67 DR). */
static __attribute__((noinline)) int cri_lock_rest(int old, uint32_t lprio, uint32_t srv, volatile int32_t *sv_prio,
                                                   volatile int32_t *sv_tid) {
    int k = 0;
    if (lz.on) lz_apply();   /* a recorded lock, or a pending pair this lock does not repeat */
    if (fast_ok()) {
        int me = holder();
        uint32_t id = (uint32_t)(cur ? cur : 1), op, r;
        if (lz_lock(me, (int)id, lprio, srv)) {
            *sv_prio = lz.op; *sv_tid = (int32_t)id;
            k = 2; st_lzl++;
        } else if (fc_prio(me, id, lprio, &op)) {
            *sv_prio = (int32_t)op; *sv_tid = (int32_t)id;
            k = 1;
            uint32_t s = srv ? refer_status(srv, 0) : 0;
            if ((s != TH_SUSPEND && s != TH_WAITSUSPEND) || fc_resume(me, srv, &r)) k = 2;
            st_fast += k == 2 ? 2 + (srv != 0) + (s == TH_SUSPEND || s == TH_WAITSUSPEND) : 2;
        }
    }
    irq_restore(old);
    if (k && pending) dc_ps2k_thread_poll();
    return k;
}
int dc_ps2k_ee_cri_lock(uint32_t lprio, uint32_t srv, volatile int32_t *sv_prio, volatile int32_t *sv_tid) {
    int old = irq_disable();
    if (lz.on == 2 && (int)lprio == lz.np && (int)srv == lz.srv && holder() == lz.me && fast_ok()) {
        lz.on = 1; *sv_prio = lz.op; *sv_tid = lz.me; st_lzr++;   /* after a pure pair: the same lock again re-arms it */
        irq_restore(old);
        return 2;
    }
    return cri_lock_rest(old, lprio, srv, sv_prio, sv_tid);
}
static __attribute__((noinline)) int cri_unlock_rest(int old, uint32_t srv, uint32_t sv_prio) {
    int k = 0;
    if (lz.on) {
        if (fast_ok() && lz_unlock(srv, sv_prio)) { k = 2; st_lzu++; }
        else lz_apply();
    }
    if (!k && fast_ok()) {
        uint32_t r, s = srv ? refer_status(srv, 0) : TH_SUSPEND;
        if (s == TH_SUSPEND || s == TH_WAITSUSPEND || fc_suspend(srv, &r)) {
            k = 1;
            if (fc_prio(holder(), (uint32_t)(cur ? cur : 1), sv_prio, &r)) k = 2;
            st_fast += (srv != 0) + (s != TH_SUSPEND && s != TH_WAITSUSPEND) + (k == 2 ? 2 : 0);
        }
    }
    irq_restore(old);
    if (k && pending) dc_ps2k_thread_poll();
    return k;
}
int dc_ps2k_ee_cri_unlock(uint32_t srv, uint32_t sv_prio) {
    int old = irq_disable();
    if (lz.on == 1 && lz.pairs && (int)sv_prio == lz.svp && (int)srv == lz.srv && fast_ok() && holder() == lz.me
        && lz.me) {   /* lz_unlock's repeat case: the same pure pair again */
        lz.pairs++; lz.on = 2; st_lzu++;
        irq_restore(old);
        if (pending) dc_ps2k_thread_poll();
        return 2;
    }
    return cri_unlock_rest(old, srv, sv_prio);
}
/* A whole repeated pure pair in one masked step: the lock's re-arm entry above, then at once the unlock's repeat entry
 * with the saved priority that lock stores (lz.op) -- for cri_adxlock_dc.c's CRI server step, whose lock / idle test /
 * unlock runs nothing in between (32 of the ~54 pairs per vsync in Dragon Road, g84). 1: both made (*sv_prio / *sv_tid
 * stored as the lock stores them; the caller then polls if an interrupt is pending, as the unlock does after it), 0:
 * nothing done. Same state as dc_ps2k_ee_cri_lock + dc_ps2k_ee_cri_unlock (tests/asm_c/test_ps2k_fastcalls.sh, 0xC4).
 * n: that many pairs in a row (dc_cri_adx_server: the 32 idle handle steps of one CRI server tick), the state after n
 * calls with no interrupt between them. */
int dc_ps2k_ee_cri_idle(uint32_t lprio, uint32_t srv, uint32_t n, volatile int32_t *sv_prio, volatile int32_t *sv_tid) {
    int old = irq_disable(), k = 0;
    if (lz.on == 2 && (int)lprio == lz.np && (int)srv == lz.srv && lz.pairs && lz.op == lz.svp && lz.me
        && holder() == lz.me && fast_ok()) {
        *sv_prio = lz.op; *sv_tid = lz.me; st_lzr += n;   /* the lock (lz.on 2 -> 1) */
        lz.pairs += n; st_lzu += n;                       /* the unlock (lz.on 1 -> 2) */
        k = 1;
    }
    irq_restore(old);
    return k;
}
