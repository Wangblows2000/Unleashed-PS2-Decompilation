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
 *    IRQ, or from a non-EE KOS thread) is deferred (pending) until the running EE thread's next syscall of this
 *    group or until dc_ps2k_thread_poll() is called by the interrupt dispatcher after handlers run. If the EE is
 *    idle (cur == 0) the woken thread is dispatched immediately from any context.
 *  - Stacks: ThreadParam.stack is ignored (KOS allocates). Size = 4 * stack_size clamped to [64K, 512K] because
 *    translated C frames are larger than MIPS ones.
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
#include <arch/irq.h>
#include <string.h>

#define MAX_THR  64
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
} thr[MAX_THR];
static struct { int used; int32_t count, max, init; uint32_t attr, option; } sema[MAX_SEMA];

static int cur;                          /* thread id holding the EE CPU token, 0 = EE idle */
static int inited, dispatch_off, pending;
static int64_t back_seq, front_seq, wait_seq;
/* One past the highest thread slot ever allocated (slots never shrink it): the table scans stop there. Slots at or
 * above it were never used (static zero-init), so every scan's result is unchanged; pick() runs at every scheduling
 * point under irq_disable (1.31 ms/frame in the b19 attract, docs/SH4_PERF.md). */
static int thr_hi = 2;

#define SP_THPRI 1u                      /* SA_THPRI: semaphore wakes highest priority waiter first */

static void ee_init(void) {
    if (inited) return;
    inited = 1;
    memset(&thr[1], 0, sizeof thr[1]);
    thr[1].used = 1; thr[1].status = TH_RUN; thr[1].k = thd_get_current(); thr[1].prio = thr[1].init_prio = 0;
    sem_init(&thr[1].gate, 0);
    cur = 1;
}
static int less(int a, int b) {
    if (thr[a].prio != thr[b].prio) return thr[a].prio < thr[b].prio;
    return thr[a].seq < thr[b].seq;
}
static int pick(void) {
    int best = 0;
    for (int i = 1; i < thr_hi; i++)
        if (thr[i].used && (thr[i].status == TH_RUN || thr[i].status == TH_READY) && (!best || less(i, best))) best = i;
    return best;
}
/* Caller's EE id if it holds the token in thread context, else 0. */
static int holder(void) {
    if (!cur || irq_inside_int() || thr[cur].k != thd_get_current()) return 0;
    return cur;
}
/* Reschedule (irqs disabled). me = calling EE thread id or 0. Returns 1 if the caller must wait on its gate. */
static int sched_locked(int me) {
    int best;
    if (cur && thr[cur].status == TH_RUN && dispatch_off) return 0;
    best = pick();
    if (best == cur) return 0;
    if (cur && thr[cur].status == TH_RUN) {
        if (me != cur) { pending = 1; return 0; }     /* cannot preempt from foreign context: deferred */
        thr[cur].status = TH_READY; thr[cur].seq = --front_seq;   /* preempted thread heads its level */
    }
    cur = best;
    if (best) { thr[best].status = TH_RUN; sem_signal(&thr[best].gate); }
    pending = 0;
    return me && me != cur;
}
/* Reschedule from a state change and block if the token moved on. */
static void resched(int me) {
    int old = irq_disable();
    int w = sched_locked(me);
    irq_restore(old);
    if (w) sem_wait(&thr[me].gate);
}
void dc_ps2k_thread_poll(void) {   /* interrupt dispatcher hook: apply deferred preemption (thread context only) */
    if (!inited || !pending) return;
    int me = holder();
    if (me) resched(me);
}
int dc_ps2k_cur_thread(void) { return cur; }

static void make_ready(int i) { thr[i].status = TH_READY; thr[i].seq = ++back_seq; }
/* A wait ended for thread i with result r (irqs disabled). */
static void wake_wait(int i, int32_t r) {
    thr[i].wake_ret = r; thr[i].wait_type = TW_NONE; thr[i].wait_id = 0;
    if (thr[i].status == TH_WAITSUSPEND) thr[i].status = TH_SUSPEND; else make_ready(i);
}
static int tvalid(int id) { return id >= 1 && id < MAX_THR && thr[id].used; }
static int semvalid(uint32_t id) { return id >= 1 && id < MAX_SEMA && sema[id].used; }

static void *thr_stk[MAX_THR]; static size_t thr_stk_sz[MAX_THR];
void dc_ps2k_stack_report(void) { dc_stack_report(); }
/* Hang diagnosis (watchdog late report): every EE thread's status / wait / kthread pc, and the semaphores it waits on. */
void dc_ps2k_state_report(void) {
    printf("ps2k: cur %d dispatch_off %d pending %d\n", cur, dispatch_off, pending);
    for (int i = 1; i < thr_hi; i++) {
        if (!thr[i].used) continue;
        printf("ps2k: thr %d st %02x prio %d func %08lx wait %d/%d wake %d k %p pc %08lx pr %08lx", i, thr[i].status, thr[i].prio,
               (unsigned long)thr[i].func, thr[i].wait_type, thr[i].wait_id, thr[i].wakeups, (void *)thr[i].k,
               thr[i].k ? (unsigned long)thr[i].k->context.pc : 0ul, thr[i].k ? (unsigned long)thr[i].k->context.pr : 0ul);
        if (thr[i].wait_type == TW_SEMA && semvalid((uint32_t)thr[i].wait_id))
            printf(" sema count %ld max %ld", (long)sema[thr[i].wait_id].count, (long)sema[thr[i].wait_id].max);
        printf("\n");
    }
}
static void *thread_entry(void *p) {
    int id = (int)(uintptr_t)p;
    sem_wait(&thr[id].gate);               /* wait for the EE CPU token */
    CALL1(mips_resolve(thr[id].func), thr[id].arg);
    /* returning from the entry function = ExitThread (crt0 return stub) */
    int old = irq_disable();
    thr[id].status = TH_DORMANT; thr[id].wakeups = 0; thr[id].k = NULL;
    sched_locked(id);
    irq_restore(old);
    thd_exit(0);
}
static uint32_t thread_exit(int del) {
    int me = holder();
    if (!me) dc_ps2k_fatal("ExitThread from non-EE thread", 0x23);
    int old = irq_disable();
    thr[me].status = TH_DORMANT; thr[me].wakeups = 0; thr[me].wait_type = TW_NONE;
    if (del && me != 1) thr[me].used = 0;
    if (me != 1) thr[me].k = NULL;
    sched_locked(me);
    irq_restore(old);
    if (me == 1) for (;;) sem_wait(&thr[1].gate);   /* main thread cannot be torn down: park */
    thd_exit(0);
}
static void remove_k(kthread_t *k) { if (k) thd_destroy(k); }

/* Zombie KOS threads from iTerminateThread in interrupt context are destroyed here (thread context). */
static kthread_t *zombie[MAX_THR];
static int nzombie;
static void reap(void) {
    while (nzombie && !irq_inside_int()) {
        int old = irq_disable(); kthread_t *k = zombie[--nzombie]; irq_restore(old);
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

static uint32_t thread_call(int n, int32_t num, const uint32_t *a, int *ok) {
    (void)num;
    uint32_t a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3], a4 = a[4];
    int me, old, w;
    ee_init();
    switch (n) {
    case 0x20: {   /* CreateThread(ThreadParam*) -> id */
        const ps2_thread_param *tp = (const ps2_thread_param *)(uintptr_t)a0;
        if (!tp || !tp->func || tp->init_prio > 127) return (uint32_t)-1;
        old = irq_disable();
        for (int i = 2; i < MAX_THR; i++)
            if (!thr[i].used) {
                memset(&thr[i], 0, sizeof thr[i]);
                if (i >= thr_hi) thr_hi = i + 1;
                thr[i].used = 1; thr[i].status = TH_DORMANT; thr[i].func = tp->func; thr[i].stack = tp->stack;
                thr[i].stack_size = (uint32_t)tp->stack_size; thr[i].gp = tp->gp; thr[i].attr = tp->attr; thr[i].option = tp->option;
                thr[i].init_prio = thr[i].prio = (int)tp->init_prio;
                sem_init(&thr[i].gate, 0);
                irq_restore(old);
                return (uint32_t)i;
            }
        irq_restore(old);
        return (uint32_t)-1;
    }
    case 0x21: {   /* DeleteThread(id): only DORMANT */
        int id = (int)a0;
        if (id < 2 || !tvalid(id) || thr[id].status != TH_DORMANT) return (uint32_t)-1;
        thr[id].used = 0;
        return (uint32_t)id;
    }
    case 0x22: {   /* StartThread(id, arg) */
        int id = (int)a0;
        if (id < 2 || !tvalid(id) || thr[id].status != TH_DORMANT) return (uint32_t)-1;
        size_t ss = (size_t)thr[id].stack_size * 4;
        if (ss < 0x10000) ss = 0x10000;
        if (ss > 0x80000) ss = 0x80000;
        thr[id].arg = a1; thr[id].prio = thr[id].init_prio; thr[id].wakeups = 0; thr[id].wait_type = TW_NONE;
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
        old = irq_disable();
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
        old = irq_disable();
        kthread_t *k = thr[id].k;
        thr[id].status = TH_DORMANT; thr[id].wakeups = 0; thr[id].wait_type = TW_NONE; thr[id].k = NULL;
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
        old = irq_disable();
        int op = thr[id].prio;
        if (np != op) {
            thr[id].prio = np;
            if (thr[id].status == TH_RUN || thr[id].status == TH_READY) thr[id].seq = ++back_seq;
            me = holder(); w = sched_locked(me);
        } else { me = 0; w = 0; }
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)op;
    }
    case 0x2B: case 0x2C: {   /* RotateThreadReadyQueue(prio) */
        int p = (int)a0, first = 0;
        if (p < 0 || p > 127) return (uint32_t)-1;
        old = irq_disable();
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
        old = irq_disable();
        wake_wait(id, -1);
        me = holder(); w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)id;
    }
    case 0x2F: return (uint32_t)(holder() ? cur : (cur ? cur : 1));   /* GetThreadId */
    case 0x30: case 0x31: {   /* ReferThreadStatus(id, ee_thread_status_t*) -> status */
        int id = a0 ? (int)a0 : cur;
        ps2_thread_status *st = (ps2_thread_status *)(uintptr_t)a1;
        if (!tvalid(id)) return (uint32_t)-1;
        if (st) {
            st->p.status = thr[id].status; st->p.func = thr[id].func; st->p.stack = thr[id].stack;
            st->p.stack_size = (int32_t)thr[id].stack_size; st->p.gp = thr[id].gp;
            st->p.init_prio = (uint32_t)thr[id].init_prio; st->p.cur_prio = (uint32_t)thr[id].prio;
            st->p.attr = thr[id].attr; st->p.option = thr[id].option;
            st->wait_type = (uint32_t)thr[id].wait_type; st->wait_id = (uint32_t)thr[id].wait_id;
            st->wakeup_count = (uint32_t)thr[id].wakeups;
        }
        return (uint32_t)thr[id].status;
    }
    case 0x32: {   /* SleepThread */
        me = holder();
        if (!me) dc_ps2k_fatal("SleepThread from non-EE thread", 0x32);
        old = irq_disable();
        if (thr[me].wakeups > 0) { thr[me].wakeups--; irq_restore(old); return 0; }
        thr[me].status = TH_WAIT; thr[me].wait_type = TW_SLEEP; thr[me].wait_id = 0; thr[me].wake_ret = 0;
        w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)thr[me].wake_ret;
    }
    case 0x33: case 0x34: {   /* WakeupThread / iWakeupThread */
        int id = (int)a0;
        if (!tvalid(id) || thr[id].status == TH_DORMANT) return (uint32_t)-1;
        old = irq_disable();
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
        old = irq_disable(); int c = thr[id].wakeups; thr[id].wakeups = 0; irq_restore(old);
        return (uint32_t)c;
    }
    case 0x37: case 0x38: {   /* SuspendThread / i */
        int id = (int)a0;
        if (!tvalid(id) || id == cur) return (uint32_t)-1;
        old = irq_disable();
        if (thr[id].status == TH_READY) thr[id].status = TH_SUSPEND;
        else if (thr[id].status == TH_WAIT) thr[id].status = TH_WAITSUSPEND;
        else { irq_restore(old); return (uint32_t)-1; }
        irq_restore(old);
        return (uint32_t)id;
    }
    case 0x39: case 0x3A: {   /* ResumeThread / i */
        int id = (int)a0;
        if (!tvalid(id)) return (uint32_t)-1;
        old = irq_disable();
        if (thr[id].status == TH_SUSPEND) make_ready(id);
        else if (thr[id].status == TH_WAITSUSPEND) thr[id].status = TH_WAIT;
        else { irq_restore(old); return (uint32_t)-1; }
        me = holder(); w = sched_locked(me);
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
        old = irq_disable();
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
        old = irq_disable();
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
        old = irq_disable();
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
        old = irq_disable();
        if (sema[a0].count > 0) { sema[a0].count--; irq_restore(old); return a0; }
        if (!me) { irq_restore(old); dc_ps2k_fatal("WaitSema would block in non-EE thread", 0x44); }
        thr[me].status = TH_WAIT; thr[me].wait_type = TW_SEMA; thr[me].wait_id = (int)a0; thr[me].wseq = ++wait_seq; thr[me].wake_ret = (int32_t)a0;
        w = sched_locked(me);
        irq_restore(old);
        if (w) sem_wait(&thr[me].gate);
        return (uint32_t)thr[me].wake_ret;
    }
    case 0x45: case 0x46: {   /* PollSema / iPollSema: id on success, -1 if count is zero */
        if (!semvalid(a0)) return (uint32_t)-1;
        old = irq_disable();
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
int dc_ps2k_thread(int n, int32_t num, const uint32_t *a, uint32_t *ret) {
    int ok = 1;
    if (!((n >= 0x20 && n <= 0x3C && n != 0x3B) || (n >= 0x40 && n <= 0x49))) return 0;
    *ret = thread_call(n, num, a, &ok);
    if (ok) {
        reap();
        if (pending) dc_ps2k_thread_poll();
    }
    return ok;
}
