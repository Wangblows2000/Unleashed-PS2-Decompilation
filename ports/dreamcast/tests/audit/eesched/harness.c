/* EE scheduler model test (docs/ABI_AUDIT.md section 31): src/platform/dc_ps2k_thread.c compiled on the host against a
 * cooperative KOS model (ucontext coroutines, stub headers in stub/). Every KOS thread is a coroutine; KOS preemption
 * happens where a script yields (only with irqs unmasked, as on the SH-4); IRQ events (IO completion, the INTC
 * dispatcher's timer, i-variant wakes from IRQ) run between coroutine slices. KOS sem / mutex / genwait follow
 * kernel/thread/{sem,mutex,genwait}.c, calling __wrap_genwait_wait / __wrap_mutex_unlock as the game link does.
 *
 * usage: harness <scenario> [seed] [steps]   scenarios: random b29 pager di zap cond spin
 * Checks (FAIL lines), after every scheduler step and inside the scripts:
 *   excl   only the token holder (cur) executes game code; it is never blocked in a native wait while doing so
 *   token  at most one RUN thread (= cur); cur == 0 only if nothing is selectable; cur never waits on its own gate
 *   pend   pending => cur RUN, physically running (or EE-DI'd), and a better thread is selectable (or cur is zapped);
 *          a better selectable thread with pending == 0 is a lost preemption
 *   poll   after the holder passes a poll point (EE syscall, EI, native wait, mutex release) with EE interrupts
 *          enabled, no better thread is selectable: pending never outlives a poll point
 *   di     a holder inside DI is not preempted at a native wait (other EE threads make no progress), EI applies it
 *   regs   dc_mips_argsp / dc_wide_hi / dc_ee_sa survive a native wait during which other EE threads ran
 *   live   no deadlock: some EE thread progresses whenever one is selectable (window of LIVE steps)
 *   mutex  no other EE thread runs game code while a DI'd holder waits for a KOS mutex (only the mutex's EE owners)
 *   async  (section 34) a holder preempted by KOS inside game code (game() yield) with `pending`, EE interrupts and
 *          dispatch enabled is redirected (dc_host_async_inject) by every vblank check (IRQ) and dispatcher pass;
 *          it runs dc_ps2k_async_run when it resumes, as the SH-4 async_entry does
 * NOASYNC (-DNOASYNC): the patched module with every redirect refused (dc_host_async_inject returns 0), i.e. without
 * asynchronous preemption; the spin scenario must hang there (b36 title).
 * ORIG (-DORIG): the unpatched module; only the b29 scenario is meaningful (it shows the starvation).
 * Debug: EETRACE=<step> prints every scheduler step from <step> on (thread states, mutex owners); EEDUMP=1 dumps the
 * module state at the end. Built and run by run.py (compile line there). */
#define _GNU_SOURCE
#include <ucontext.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <kos.h>
#include <malloc.h>
#include <sys/mman.h>

volatile uint32_t dc_mips_argsp;
volatile uint32_t dc_wide_hi[4];
uint32_t dc_ee_sa;

#include DC_THREAD_C
#undef irq_disable   /* the file's barrier macros; the harness defines the functions */
#undef irq_restore
#undef ee_lock

#ifdef ORIG
#define WRAP_GENWAIT __real_genwait_wait
#define WRAP_UNLOCK __real_mutex_unlock
#define WRAP_WAKE wake_one
int __real_genwait_wait(void *obj, const char *msg, unsigned t);
int __real_mutex_unlock(mutex_t *m);
#else
#define WRAP_GENWAIT __wrap_genwait_wait
#define WRAP_UNLOCK __wrap_mutex_unlock
#define WRAP_WAKE __wrap_genwait_wake_one
#endif

/* ---------------- KOS model ---------------- */
#define MAXCO 64
#define STK (256 * 1024)
typedef struct { kthread_t k; ucontext_t uc; char *stk; int alive, sr, gamepc, ainj; void *(*fn)(void *); void *arg; } co_t;
static co_t CO[MAXCO];
static int nco, cur_co = -1;
static ucontext_t sched_uc;
kthread_t *thd_current;
static int stub_sr, stub_irq;
static long wseq_ctr, step;
static int FAILS;
static const char *scen = "random";
#define CHECK(c, ...) do { if (!(c)) { FAILS++; if (FAILS <= 25) { printf("FAIL [%s step %ld] %s:%d: ", scen, step, __func__, __LINE__); \
    printf(__VA_ARGS__); printf("\n"); } } } while (0)

static uint64_t rs = 88172645463325252ull;
static unsigned rnd(unsigned n) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (unsigned)(rs % n); }

kthread_t *thd_get_current(void) { return thd_current; }
int irq_inside_int(void) { return stub_irq; }
int irq_disable(void) { int o = stub_sr; stub_sr |= 0xF0; return o; }
void irq_restore(int o) { stub_sr = o; }
void irq_enable(void) { stub_sr &= ~0xF0; }

static void co_out(void) { co_t *c = &CO[cur_co]; c->sr = stub_sr; swapcontext(&c->uc, &sched_uc); }
static void co_entry(int i) { CO[i].fn(CO[i].arg); CO[i].alive = 0; CO[i].k.state = STATE_ZOMBIE; setcontext(&sched_uc); }
static kthread_t *co_new(void *(*f)(void *), void *p, const char *label) {
    if (nco >= MAXCO) { printf("FAIL harness: out of coroutines\n"); exit(2); }
    int i = nco++;
    co_t *c = &CO[i];
    memset(c, 0, sizeof *c);
    c->stk = malloc(STK);
    getcontext(&c->uc);
    c->uc.uc_stack.ss_sp = c->stk; c->uc.uc_stack.ss_size = STK; c->uc.uc_link = NULL;
    makecontext(&c->uc, (void (*)(void))co_entry, 1, i);
    c->alive = 1; c->fn = f; c->arg = p; c->k.state = STATE_READY; c->k.label = label; c->k.co = i;
    return &c->k;
}
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*f)(void *), void *p) { return co_new(f, p, a && a->label ? a->label : "?"); }
int thd_destroy(kthread_t *k) { CO[k->co].alive = 0; k->state = STATE_ZOMBIE; return 0; }
void thd_exit(void *r) { (void)r; CO[cur_co].alive = 0; CO[cur_co].k.state = STATE_ZOMBIE; setcontext(&sched_uc); __builtin_unreachable(); }
static void kyield(void) { if (!(stub_sr & 0xF0)) { CO[cur_co].k.state = STATE_READY; co_out(); } }   /* timer preemption */

int __real_genwait_wait(void *obj, const char *msg, unsigned t) {
    (void)t;
    kthread_t *k = thd_current;
    k->state = STATE_WAIT; k->wait_obj = obj; k->wait_msg = msg; k->wseq = ++wseq_ctr;
    co_out();
    return 0;
}
static int wake_one(void *obj) {
    int b = -1;
    for (int i = 0; i < nco; i++)
        if (CO[i].alive && CO[i].k.state == STATE_WAIT && CO[i].k.wait_obj == obj && (b < 0 || CO[i].k.wseq < CO[b].k.wseq)) b = i;
    if (b < 0) return 0;
    CO[b].k.state = STATE_READY; CO[b].k.wait_obj = NULL;
    return 1;
}
void __real_genwait_wake_one(const void *obj) { wake_one((void *)obj); }
int sem_init(semaphore_t *s, int n) { s->count = n; s->initialized = 1; return 0; }
int sem_destroy(semaphore_t *s) { while (s->count < 0 && wake_one(s)) s->count++; s->initialized = 0; return 0; }
int sem_wait(semaphore_t *s) { int o = irq_disable(); if (--s->count < 0) WRAP_GENWAIT(s, "sem_wait", 0); irq_restore(o); return 0; }
int sem_signal(semaphore_t *s) { int o = irq_disable(); if (s->count < 0) WRAP_WAKE(s); s->count++; irq_restore(o); return 0; }
int mutex_lock(mutex_t *m) {                    /* kernel/thread/mutex.c mutex_lock_timed */
    if (!m->holder) { m->holder = thd_current; m->count = 1; return 0; }
    int o = irq_disable();
    for (;;) { WRAP_GENWAIT(m, "mutex_lock", 0); if (!m->holder) { m->holder = thd_current; m->count = 1; break; } }
    irq_restore(o);
    return 0;
}
int __real_mutex_unlock(mutex_t *m) { m->holder = NULL; m->count = 0; WRAP_WAKE(m); return 0; }
void *memalign(size_t a, size_t n) { return aligned_alloc(a, (n + a - 1) / a * a); }
struct mallinfo mallinfo(void) { struct mallinfo m = {0, 0}; return m; }
void dc_stack_register(uintptr_t lo, uintptr_t hi, const char *n, int id, int f) { (void)lo; (void)hi; (void)n; (void)id; (void)f; }
void dc_stack_report(void) {}
void dc_ps2k_fatal(const char *w, int n) { printf("FAIL [%s step %ld] fatal: %s (%d)\n", scen, step, w, n); exit(1); }

#ifdef ORIG
static void ps2_di(void) { (void)irq_disable(); }
static void ps2_ei(void) { irq_enable(); }
#define PENDING_POLL() ((void)0)
#else
/* same lines as src/platform/dc_ps2kernel.c (tests/audit/eesched/run.py checks the text) */
void ps2_di(void) { (void)irq_disable(); if (thd_current == dc_ee_run_k) dc_ee_run_di = 1; }
void ps2_ei(void) {
    irq_enable();
    if (thd_current == dc_ee_run_k) { dc_ee_run_di = 0; if (dc_ps2k_pending) dc_ps2k_thread_poll(); }
}
#define PENDING_POLL() do { if (dc_ps2k_pending) dc_ps2k_thread_poll(); } while (0)
#endif

/* ---------------- EE world ---------------- */
#define NEE 8
static long prog[MAXCO];             /* game steps per EE id */
static long last_prog;
static semaphore_t io_sem[MAXCO], disp_sem, work_sem, init_sem;
static mutex_t M[2];
static int ee_sema[3];
static int nth = 1;                  /* EE ids in use: 1..nth */
static long sys_calls[MAXCO];
static int lastop[MAXCO];
static char *low;                    /* EE pointers are 32-bit: syscall argument structs live below 4 GiB */
static uint32_t lowcopy(const void *p, size_t n) { static size_t off; char *d = low + (off & 0xF000); off += 0x100; memcpy(d, p, n); return (uint32_t)(uintptr_t)d; }

static uint32_t sys(int num, uint32_t a0, uint32_t a1) {     /* ps2_syscall */
    uint32_t a[6] = {a0, a1, 0, 0, 0, 0}, r = 0;
    int n = num < 0 ? -num : num;
    if (!dc_ps2k_thread(n, num, a, &r)) r = 0;               /* another group (FlushCache...): still a poll point */
    PENDING_POLL();
    return r;
}
static int me_id(void) { for (int i = 1; i < thr_hi; i++) if (thr[i].used && thr[i].k == thd_current) return i; return 0; }
static int better_ready(void) { int b = pick(); return cur && b && b != cur; }
static int ee_di(void) {
#ifdef ORIG
    return 0;
#else
    return dc_ee_run_di;
#endif
}
static void holds(int me, const char *where) {
    CHECK(cur == me && thr[me].k == thd_current && thr[me].status == TH_RUN, "%s: thread %d runs without the token (cur %d st %x)",
          where, me, cur, thr[me].status);
#ifndef ORIG
    CHECK(!thr[me].nwait, "%s: thread %d holder still marked in a native wait", where, me);
#endif
}
static void polled(int me, const char *where) {   /* after a poll point */
#ifndef ORIG
    if (cur == me && !ee_di() && !dispatch_off && !deferred(me))   /* a zapped thread exits at its next syscall / EI */
        CHECK(!better_ready(), "%s: thread %d passed a poll point, better thread %d still selectable (pending %d)", where, me, pick(), pending);
#else
    (void)me; (void)where;
#endif
}
static long cov_pre, cov_mutex, cov_inh, cov_zap, cov_mlost, cov_didefer, cov_async;
static void game(int me) {
    holds(me, "game");
    prog[me]++; last_prog = step;
    co_t *c = &CO[thd_current->co];
    c->gamepc = 1;                           /* a KOS preemption here interrupts game code (pc in game text) */
    kyield();
    c->gamepc = 0;
#if !defined(ORIG) && !defined(NOASYNC)
    if (c->ainj) {                           /* redirected while preempted: async_entry runs before the game resumes */
        c->ainj = 0; cov_async++;
        uint32_t t = 0xA5A50000u | (uint32_t)me;
        dc_mips_argsp = t; dc_wide_hi[1] = t ^ 0x77; dc_ee_sa = t ^ 0x99;
        dc_ps2k_async_run(me);
        CHECK(dc_mips_argsp == t && dc_wide_hi[1] == (t ^ 0x77) && dc_ee_sa == (t ^ 0x99), "async: thread %d translated-call globals not restored", me);
        polled(me, "async preemption");
    }
#endif
    holds(me, "game after preemption");
}
#if !defined(ORIG)
int dc_host_async_inject(int id, kthread_t *k) {   /* SH-4: saved pc in game text and SR.IMASK 0 */
    (void)id;
#ifdef NOASYNC
    return 0;
#endif
    co_t *c = &CO[k->co];
    if (!c->gamepc || (c->sr & 0xF0) || c->ainj) return 0;
    c->ainj = 1;
    return 1;
}
#endif
static void async_check(int irq) {       /* the vblank IRQ / dispatcher pass: dc_ps2k_async_check, then the check */
#if !defined(ORIG) && !defined(NOASYNC)
    int s = stub_sr, si = stub_irq;
    if (irq) stub_irq = 1;
    dc_ps2k_async_check();
    stub_irq = si; stub_sr = s;
    if (inited && pending && cur && thr[cur].k && thr[cur].status == TH_RUN && !dc_ee_run_di && !dispatch_off && !thr[cur].nat
        && !thr[cur].nwait && (irq || thr[cur].k != thd_current)) {
        co_t *c = &CO[thr[cur].k->co];
        CHECK(!c->gamepc || c->ainj, "async: holder %d preempted in game code kept `pending` through a %s check", cur, irq ? "vblank" : "dispatcher");
    }
#else
    (void)irq;
#endif
}
static uint32_t tagc;
static void native_io(int me) {
    uint32_t t = ((uint32_t)me << 24) | (++tagc & 0xFFFFFF);
    dc_mips_argsp = t; dc_wide_hi[0] = t ^ 0x11; dc_wide_hi[3] = t ^ 0x33; dc_ee_sa = t ^ 0x55;
    long others = 0; for (int i = 1; i <= nth; i++) if (i != me) others += prog[i];
    int di = ee_di();
    sem_wait(&io_sem[me]);
    holds(me, "after native wait");
#ifndef ORIG
    CHECK(dc_mips_argsp == t && dc_wide_hi[0] == (t ^ 0x11) && dc_wide_hi[3] == (t ^ 0x33) && dc_ee_sa == (t ^ 0x55),
          "thread %d: translated-call globals not restored after a native wait (argsp %08x want %08x)", me, dc_mips_argsp, t);
#endif
    { long o3 = 0; for (int i = 1; i <= nth; i++) if (i != me) o3 += prog[i]; if (o3 != others) cov_pre++; }
    if (di) {
        long o2 = 0; for (int i = 1; i <= nth; i++) if (i != me) o2 += prog[i];
        CHECK(o2 == others, "thread %d: other EE threads ran game code during its native wait inside DI", me);
    }
    polled(me, "native wait");
}
#ifndef ORIG
/* pure platform I/O bracketed by dc_ps2k_io_begin / end (ABI_AUDIT section 36): other EE threads may run game code
 * meanwhile (not inside DI / DisableDispatch: then the token stays), the caller resumes holding the token, its
 * translated-call globals intact, at a poll point */
static long cov_io;
static void io_section(int me) {
    uint32_t t = ((uint32_t)me << 24) | (++tagc & 0xFFFFFF);
    dc_mips_argsp = t; dc_wide_hi[0] = t ^ 0x11; dc_ee_sa = t ^ 0x55;
    long others = 0; for (int i = 1; i <= nth; i++) if (i != me) others += prog[i];
    int di = ee_di() || dispatch_off;
    int ck = dc_ps2k_io_begin();
    CHECK(di ? ck == 0 : ck == me, "io: thread %d io_begin returned %d (di %d)", me, ck, di);
    CHECK(di || cur != me, "io: thread %d kept the token in an I/O section", me);
    sem_wait(&io_sem[me]);                   /* the I/O (a native wait while not holding the token) */
    dc_ps2k_io_end(ck);
    holds(me, "after io section");
    CHECK(dc_mips_argsp == t && dc_wide_hi[0] == (t ^ 0x11) && dc_ee_sa == (t ^ 0x55),
          "thread %d: translated-call globals not restored after an io section", me);
    long o2 = 0; for (int i = 1; i <= nth; i++) if (i != me) o2 += prog[i];
    if (o2 != others) cov_io++;
    if (di) CHECK(o2 == others, "thread %d: other EE threads ran game code during its io section inside DI", me);
    polled(me, "io section");
}
#endif
static void mutex_section(int me, int x, int io) {
    mutex_lock(&M[x]);
    holds(me, "after mutex_lock");
    if (io) native_io(me);
    WRAP_UNLOCK(&M[x]);
    holds(me, "after mutex_unlock");
    polled(me, "mutex release");
}
static int rid(void) { return 1 + (int)rnd((unsigned)nth); }
static uint32_t mips_body(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h,
                          float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7);
void *mips_resolve(uint32_t addr) { (void)addr; return (void *)mips_body; }

static int create(int prio) {
    struct { int32_t status; uint32_t func, stack; int32_t stack_size; uint32_t gp, init_prio, cur_prio, attr, option; } tp;
    memset(&tp, 0, sizeof tp);
    tp.func = 0x100000; tp.stack_size = 0x4000; tp.init_prio = (uint32_t)prio;
    int id = (int)sys(0x20, lowcopy(&tp, sizeof tp), 0);
    if (id > nth) nth = id;
    sys(0x22, (uint32_t)id, (uint32_t)id);
    return id;
}

/* scripts */
static void random_script(int me) {
    for (;;) {
        holds(me, "loop");
        unsigned op = rnd(100);
        lastop[me] = (int)op;
        if (op < 30) game(me);
#ifndef ORIG
        else if (op < 36) native_io(me);
        else if (op < 40) io_section(me);
#else
        else if (op < 40) native_io(me);
#endif
        else if (op < 46) mutex_section(me, (int)rnd(2), (int)rnd(2));
        else if (op < 51) {
            ps2_di(); game(me);
            unsigned k = rnd(3);
#ifndef ORIG
            if (k == 1) { if (rnd(2)) native_io(me); else io_section(me); }
#else
            if (k == 1) native_io(me);
#endif
            else if (k == 2) { long o = 0; for (int i = 1; i <= nth; i++) if (i != me) o += prog[i];
                mutex_section(me, (int)rnd(2), 0);   /* a mutex wait inside DI hands the token to the owner only (mlost) */
                long o2 = 0; for (int i = 1; i <= nth; i++) if (i != me) o2 += prog[i];
                CHECK(o2 == o, "thread %d: other EE threads ran game code while it waited for a mutex inside DI", me); }
            game(me); ps2_ei(); holds(me, "ei"); polled(me, "ei");
        }
        else if (op < 56) { sys(0x32, 0, 0); holds(me, "sleep"); polled(me, "sleep"); }
        else if (op < 64) { sys(0x33, (uint32_t)rid(), 0); polled(me, "wakeup"); }
        else if (op < 69) { sys(0x42, (uint32_t)ee_sema[rnd(3)], 0); polled(me, "signal"); }
        else if (op < 73) { sys(0x44, (uint32_t)ee_sema[rnd(3)], 0); holds(me, "waitsema"); polled(me, "waitsema"); }
        else if (op < 77) { static const int P[] = {8, 16, 18, 24, 25, 30}; sys(0x29, rnd(3) ? 0 : (uint32_t)rid(), (uint32_t)P[rnd(6)]); polled(me, "prio"); }
        else if (op < 79) { sys(0x2B, (uint32_t)thr[me].prio, 0); polled(me, "rotate"); }
        else if (op < 82) { int t = rid(); if (t != me && t != 1) sys(0x37, (uint32_t)t, 0); }
        else if (op < 87) { sys(0x39, (uint32_t)rid(), 0); polled(me, "resume"); }
        else if (op < 88) {
            int t = 2 + (int)rnd((unsigned)(nth > 1 ? nth - 1 : 1));
            if (t != me && t <= nth) {
#ifndef ORIG
                int nw = thr[t].nwait;
#endif
                if (sys(0x25, (uint32_t)t, 0) == (uint32_t)t) {
#ifndef ORIG
                    if (nw) CHECK(sys(0x30, (uint32_t)t, 0) == TH_DORMANT, "terminated thread %d inside a native wait not reported DORMANT", t);
#endif
                }
            }
        }
        else if (op < 89) { for (int t = 2; t <= nth; t++) if (thr[t].used && thr[t].status == TH_DORMANT && nco < MAXCO - 4) { sys(0x22, (uint32_t)t, (uint32_t)t); break; } }
        else if (op < 90 && me != 1 && rnd(8) == 0 && nco < MAXCO - 12) return;   /* ExitThread through the crt0 return */
        else { sys(0x64, 0, 0); polled(me, "syscall"); }
        sys_calls[me]++;
    }
}
/* b29: main (prio 24) loops in game code + native waits (cold page-ins, disc) without thread syscalls; the CRI server
 * threads (16, 18) sleep and are woken by the INTC dispatcher (iWakeupThread from a KOS thread): they must run. */
static void b29_main(int me) { for (;;) { game(me); native_io(me); } }
static void server(int me) { for (;;) { game(me); sys(0x32, 0, 0); } }
static void pager_main(int me) { for (;;) { game(me); mutex_section(me, 0, 1); } }
static void pager_server(int me) { for (;;) { game(me); mutex_section(me, 0, 1); sys(0x32, 0, 0); } }
static long di_viol;
static void di_main(int me) {
    for (;;) {
        ps2_di();
        long o = prog[2];
        game(me); native_io(me); native_io(me); game(me);
        if (prog[2] != o) di_viol++;
        ps2_ei();
        CHECK(!(thr[2].status == TH_READY && cur == me), "di: EI did not hand the token to the woken better thread (pending %d di %d prio %d/%d)",
              pending, ee_di(), thr[2].prio, thr[me].prio);
        game(me);
    }
}
static int zap_done, zap_seen;
static void zap_victim(int me) { for (;;) { game(me); native_io(me); if (me == 3) sys(0x64, 0, 0); } }
static void zap_killer(int me) {
    for (;;) {
        game(me);
#ifndef ORIG
        if (!zap_done && thr[3].nwait) {
            CHECK(sys(0x25, 3, 0) == 3, "zap: TerminateThread of a thread in a native wait failed");
            CHECK(sys(0x30, 3, 0) == TH_DORMANT, "zap: terminated thread not DORMANT");
            zap_done = 1;
        }
#endif
        sys(0x32, 0, 0);
    }
}
static int cond_ok;
static void cond_main(int me) {
    for (;;) {
        game(me);
        mutex_lock(&M[0]);
        native_io(me);                       /* the server (better) contends M[0] meanwhile */
        int o = irq_disable();               /* cond_wait: mutex released with irqs masked, then genwait */
        WRAP_UNLOCK(&M[0]);
#ifndef ORIG
        if (thr[2].used && thr[2].status == TH_READY && !thr[2].nmutex && thr[2].prio < thr[me].prio) {
            CHECK(cur == me && pending, "cond: masked mutex release blocked or lost the deferred preemption (cur %d pending %d)", cur, pending);
            cond_ok++;
        }
#endif
        irq_restore(o);
        sys(0x64, 0, 0); polled(me, "cond");
    }
}
static void cond_server(int me) { for (;;) { game(me); mutex_section(me, 0, 0); sys(0x32, 0, 0); } }
/* spin (b36 title_idle): S = thread 3 (prio 8; b36: thread 2) runs func_006A4F38, `while (!flag) counter++` with no syscall, EI or
 * native wait; it entered from native code (a page-in / disc wait) during which H suspended it (deferred: dsusp).
 * H = thread 2 (prio 4; b36: thread 6, prio 0) is woken by the INTC dispatcher and suspends S; main (24) runs only while S is suspended,
 * sets the flag and resumes S. Without asynchronous preemption main never runs again. */
static volatile int spin_flag;
static long spin_rounds, spin_susp;
static void spin_s(int me) {
    for (;;) {
        if (rnd(2)) native_io(me);           /* back from native code: a Suspend issued meanwhile is deferred */
        while (!spin_flag) game(me);
        spin_flag = 0; spin_rounds++;
        sys(0x32, 0, 0);
    }
}
static void spin_h(int me) {
    for (;;) {
        sys(0x32, 0, 0);
        game(me);
        if (sys(0x30, 3, 0) != TH_SUSPEND && sys(0x30, 3, 0) != TH_WAITSUSPEND && sys(0x37, 3, 0) == 3) spin_susp++;
    }
}
static void spin_main(int me) {
    for (;;) {
        game(me);
        uint32_t st = sys(0x30, 3, 0);
        if (st == TH_SUSPEND || st == TH_WAITSUSPEND) { spin_flag = 1; sys(0x39, 3, 0); }
        if (st == TH_WAIT && rnd(4) == 0) sys(0x33, 3, 0);
        if (rnd(8) == 0) native_io(me);
    }
}

static uint32_t mips_body(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h,
                          float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7) {
    (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; (void)h; (void)f0; (void)f1; (void)f2; (void)f3; (void)f4; (void)f5; (void)f6; (void)f7;
    int me = (int)a;
    CHECK(me == me_id(), "thread entry id %d != slot %d", me, me_id());
    if (!strcmp(scen, "random")) random_script(me);
    else if (!strcmp(scen, "b29") || !strcmp(scen, "di")) server(me);
    else if (!strcmp(scen, "pager")) pager_server(me);
    else if (!strcmp(scen, "zap")) { if (me == 3) zap_victim(me); else zap_killer(me); }
    else if (!strcmp(scen, "cond")) cond_server(me);
    else if (!strcmp(scen, "spin")) { if (me == 3) spin_s(me); else spin_h(me); }
    return 0;
}
static void *main_thread(void *p) {   /* EE thread 1 = KOS main */
    (void)p;
    sys(0x29, 0, 24);                 /* ChangeThreadPriority(self, 24) (initialises the module) */
    sem_signal(&init_sem);
    for (int i = 0; i < 3; i++) { struct { int32_t c, m, i, w; uint32_t a, o; } sp = {0, 8, 0, 0, 1, 0}; ee_sema[i] = (int)sys(0x40, lowcopy(&sp, sizeof sp), 0); }
    if (!strcmp(scen, "random")) { static const int P[] = {16, 18, 24, 25, 30, 8, 24}; for (int i = 0; i < 6; i++) create(P[i]); random_script(1); }
    else if (!strcmp(scen, "b29")) { create(16); create(18); b29_main(1); }
    else if (!strcmp(scen, "pager")) { create(16); create(18); pager_main(1); }
    else if (!strcmp(scen, "di")) { create(16); di_main(1); }
    else if (!strcmp(scen, "zap")) { create(8); create(16); zap_victim(1); }
    else if (!strcmp(scen, "cond")) { create(16); cond_main(1); }
    else if (!strcmp(scen, "spin")) { create(4); create(8); spin_main(1); }
    return 0;
}
static void *dispatcher(void *p) {    /* INTC dispatcher: top-priority KOS thread running handlers (foreign context) */
    (void)p;
    sem_wait(&init_sem);              /* the EE kernel state is set up by main's first syscall (ee_init binds thread 1) */
    for (;;) {
        sem_wait(&disp_sem);
        int k = 1 + (int)rnd(2);
        while (k--) {
            unsigned op = rnd(10);
            if (!strcmp(scen, "random")) {
                if (op < 5) sys(-0x34, (uint32_t)rid(), 0);
                else if (op < 7) sys(-0x43, (uint32_t)ee_sema[rnd(3)], 0);
                else if (op < 9) sys(-0x3A, (uint32_t)rid(), 0);
                else { int x = (int)rnd(2); mutex_lock(&M[x]); WRAP_UNLOCK(&M[x]); }
            } else if (!strcmp(scen, "spin")) { if (sys(-0x31, 2, 0) == TH_WAIT) sys(-0x34, 2, 0); }   /* vblank handler wakes H */
            else for (int t = 2; t <= nth; t++) if (sys(-0x31, (uint32_t)t, 0) == TH_WAIT) sys(-0x34, (uint32_t)t, 0);   /* CRI 0x6A5480: wake if waiting */
        }
        async_check(0);
    }
    return 0;
}
static void *worker(void *p) {        /* non-EE KOS thread holding a native mutex across its own wait (disc reader) */
    (void)p;
    for (;;) { sem_wait(&work_sem); int x = (int)rnd(2); mutex_lock(&M[x]); sem_wait(&io_sem[0]); WRAP_UNLOCK(&M[x]); }
    return 0;
}
static void irq_call(int num, uint32_t a0) { int s = stub_sr; stub_irq = 1; sys(num, a0, 0); stub_irq = 0; stub_sr = s; }
static void irq_signal(semaphore_t *s) { int o = stub_sr; stub_irq = 1; sem_signal(s); stub_irq = 0; stub_sr = o; }
static int blocked_on(void *obj) { for (int i = 0; i < nco; i++) if (CO[i].alive && CO[i].k.state == STATE_WAIT && CO[i].k.wait_obj == obj) return 1; return 0; }

static void invariants(void) {
    int nrun = 0;
    for (int i = 1; i < thr_hi; i++) if (thr[i].used && thr[i].status == TH_RUN) { nrun++; CHECK(i == cur, "token: thread %d RUN but cur %d", i, cur); }
    CHECK(nrun <= 1, "token: %d RUN threads", nrun);
    if (!inited) return;
    int b = pick();
    CHECK(cur || !b, "token: EE idle (cur 0) with thread %d selectable", b);
    if (cur && thr[cur].k) CHECK(!(thr[cur].k->state == STATE_WAIT && thr[cur].k->wait_obj == &thr[cur].gate), "token: holder %d waits on its own gate", cur);
#ifndef ORIG
    if (pending) {
        CHECK(cur && thr[cur].status == TH_RUN, "pend: pending with no running holder (cur %d)", cur);
        if (cur) CHECK(deferred(cur) || (b != cur && (!thr[cur].nwait || dc_ee_run_di)), "pend: stale pending (cur %d best %d nwait %d di %d)", cur, b, thr[cur].nwait, dc_ee_run_di);
    } else if (cur && thr[cur].status == TH_RUN && !dispatch_off)
        CHECK(b == cur, "pend: better thread %d selectable, holder %d, nothing pending (lost preemption) prio %d/%d seq %lld/%lld nwait %d/%d nm %p last op %d/%d",
              b, cur, thr[b].prio, thr[cur].prio, (long long)thr[b].seq, (long long)thr[cur].seq, thr[b].nwait, thr[cur].nwait, thr[cur].nmutex, lastop[b], lastop[cur]);
#endif
}

int main(int argc, char **argv) {
    if (argc > 1) scen = argv[1];
    if (argc > 2) rs ^= strtoull(argv[2], 0, 0) * 0x9E3779B97F4A7C15ull;
    long steps = argc > 3 ? atol(argv[3]) : 200000, LIVE = 40000, stuck = 0;
    low = mmap(0, 0x10000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    for (int i = 0; i < MAXCO; i++) sem_init(&io_sem[i], 0);
    sem_init(&disp_sem, 0); sem_init(&work_sem, 0); sem_init(&init_sem, 0);
    co_new(main_thread, 0, "[kernel]");
    co_new(dispatcher, 0, "intc");
    co_new(worker, 0, "gdrom");
    for (step = 0; step < steps; step++) {
        unsigned e = rnd(100);
        if (e < 8) { async_check(1); irq_signal(&disp_sem); }    /* vblank (dc_ps2k_async_check in the IRQ) / alarm: dispatcher runs handlers */
        else if (e < 30) { int i = (int)rnd((unsigned)(nth + 1)); if (blocked_on(&io_sem[i])) irq_signal(&io_sem[i]); }   /* IO done */
        else if (e < 32 && inited && !strcmp(scen, "random")) irq_call(-0x34, (uint32_t)(1 + rnd((unsigned)nth)));   /* i-wake inside a KOS IRQ */
        else if (e < 34 && !strcmp(scen, "random")) irq_signal(&work_sem);
        int cand[MAXCO], nc = 0;
        for (int i = 0; i < nco; i++) if (CO[i].alive && CO[i].k.state == STATE_READY) cand[nc++] = i;
        /* the dispatcher has the top KOS priority: it runs first when ready */
        int pickc = -1;
        for (int j = 0; j < nc; j++) if (!strcmp(CO[cand[j]].k.label, "intc")) pickc = cand[j];
        if (pickc < 0 && nc) pickc = cand[rnd((unsigned)nc)];
        if (pickc >= 0) {
            co_t *c = &CO[pickc];
            cur_co = pickc; thd_current = &c->k; stub_sr = c->sr; c->k.state = STATE_RUNNING;
            int cb = cur;
            swapcontext(&sched_uc, &c->uc);
#ifndef ORIG
            if (getenv("EETRACE") && step >= atol(getenv("EETRACE"))) { printf("trace step %ld ran co %d (%s) cur %d->%d pending %d e %u |", step, pickc, c->k.label, cb, cur, pending, e);
                for (int i = 1; i < thr_hi; i++) printf(" t%d:%x/p%d%s%s%s%s", i, thr[i].status, thr[i].prio, thr[i].nwait ? "N" : "", thr[i].nmutex ? (thr[i].nmutex == &M[0] ? "M0" : "M1") : "", thr[i].mlost ? "L" : "", thr[i].zap ? "Z" : thr[i].dsusp ? "S" : "");
                printf(" | M0 %d M1 %d\n", M[0].holder ? M[0].holder->co : -1, M[1].holder ? M[1].holder->co : -1); }
#else
            (void)cb;
#endif
            if (c->alive && c->k.state == STATE_RUNNING) c->k.state = STATE_READY;
            cur_co = -1;
        }
        invariants();
#ifndef ORIG
        for (int i = 1; i < thr_hi; i++) {
            if (thr[i].nmutex) { cov_mutex++; kthread_t *h = ((mutex_t *)thr[i].nmutex)->holder; for (int j = 1; j < thr_hi; j++) if (thr[j].k == h && h && j == cur && thr[j].prio > thr[i].prio) cov_inh++; }
            if (thr[i].zap) cov_zap++;
            if (thr[i].mlost) cov_mlost++;
        }
        if (pending && cur && thr[cur].nwait && dc_ee_run_di) cov_didefer++;
#endif
        #ifdef ORIG
        if (0) {
#else
        if (inited && (pick() || (cur && thr[cur].nwait)) && step - last_prog > LIVE) {
#endif
            if (!stuck++) CHECK(0, "live: no EE game progress for %ld steps (cur %d best %d pending %d)", LIVE, cur, pick(), pending);
        }
        if (FAILS > 25) break;
    }
    if (getenv("EEDUMP")) {
        for (int i = 1; i < thr_hi; i++) printf("dump thr %d used %d st %x prio %d nwait %d nmutex %p k %p co %d kst %d wobj %p (%s) gate %d\n", i, thr[i].used, thr[i].status, thr[i].prio,
#ifndef ORIG
            thr[i].nwait, thr[i].nmutex,
#else
            0, (void *)0,
#endif
            (void *)thr[i].k, thr[i].k ? thr[i].k->co : -1, thr[i].k ? thr[i].k->state : -1, thr[i].k ? thr[i].k->wait_obj : 0, thr[i].k && thr[i].k->wait_msg ? thr[i].k->wait_msg : "", thr[i].gate.count);
        printf("dump M0 holder %p M1 %p\n", (void *)M[0].holder, (void *)M[1].holder);
    }
    printf("eesched %s: steps %ld progress", scen, step);
    for (int i = 1; i <= nth; i++) printf(" t%d=%ld", i, prog[i]);
    printf(" | pending %d cur %d", pending, cur);
    if (!strcmp(scen, "b29")) {
        int ok = prog[2] > 100 && prog[3] > 100;   /* both servers serve their wakeups (orig: once, at StartThread) */
#ifdef ORIG
        printf("\neesched b29 orig: CRI server threads %s (t2=%ld t3=%ld, pending %d)\n", ok ? "ran" : "starved", prog[2], prog[3], pending);
        return ok ? 1 : 0;   /* the unpatched module must reproduce the b29 starvation */
#else
        CHECK(ok, "b29: woken server threads starved behind the main thread's native waits (t2=%ld t3=%ld)", prog[2], prog[3]);
#endif
    }
    if (!strcmp(scen, "pager")) CHECK(prog[1] > 100 && prog[2] > 0 && prog[3] > 0, "pager: a thread made no progress");
    if (!strcmp(scen, "spin")) {
        int ok = prog[1] > 100 && prog[2] > 50 && spin_rounds > 20;   /* main and H keep running; S keeps finishing rounds */
#ifdef NOASYNC
        printf("\neesched spin noasync: main / H %s (main %ld H %ld S rounds %ld suspends %ld, pending %d)\n", ok ? "ran" : "starved",
               prog[1], prog[2], spin_rounds, spin_susp, pending);
        return ok ? 1 : 0;   /* the module without async preemption must reproduce the b36 hang */
#else
        CHECK(ok, "spin: the spinning holder starved main / H (main %ld H %ld S rounds %ld suspends %ld async %ld pending %d)",
              prog[1], prog[2], spin_rounds, spin_susp, cov_async, pending);
#endif
    }
    if (!strcmp(scen, "di")) CHECK(di_viol == 0 && prog[2] > 0, "di: %ld DI sections interleaved, server progress %ld", di_viol, prog[2]);
#ifndef ORIG
    if (!strcmp(scen, "zap")) CHECK(zap_done && thr[3].status == TH_DORMANT && !thr[3].zap, "zap: terminated thread did not exit (done %d status %x zap %d)", zap_done, thr[3].status, thr[3].zap);
    if (!strcmp(scen, "cond")) CHECK(cond_ok > 0, "cond: the masked-release case never occurred");
#endif
    (void)zap_seen;
#ifndef ORIG
    long cio = cov_io;
#else
    long cio = 0;
#endif
    printf("\neesched %s: coverage: preempted-in-native-wait %ld, mutex-wait steps %ld, inherited %ld, zap %ld, mlost %ld, DI-deferred %ld, async %ld, io-section %ld",
           scen, cov_pre, cov_mutex, cov_inh, cov_zap, cov_mlost, cov_didefer, cov_async, cio);
    printf("\neesched %s: %d failures\n", scen, FAILS);
    return FAILS ? 1 : 0;
}
