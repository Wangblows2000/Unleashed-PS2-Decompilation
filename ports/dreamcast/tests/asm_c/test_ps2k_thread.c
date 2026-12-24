/* Host test: src/platform/dc_ps2k_thread.c (included below, statics visible) driven by a seeded random sequence of EE
 * thread/semaphore syscalls from changing contexts (token holder, foreign KOS thread, interrupt). After every call it
 * prints the return value and the whole scheduler state (cur, pending, dispatch, sequence counters, every thread and
 * semaphore slot) -- tests/asm_c/test_ps2k_thread.sh runs two copies of the file with the same seed and requires the
 * traces to be identical. Threads are created up to high slot numbers and deleted again, so the table is sparse. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <sys/mman.h>
#include <malloc.h>
#define printf(...) ((void)0)          /* the file's diagnostics (kthread pointers differ between runs) */
#include PS2KT_SRC
#undef printf

kthread_t *sg_cur_k; int sg_in_int;
static kthread_t kpool[100000], main_k, foreign_k; static int nk;
static jmp_buf jb; static int jumped;
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*f)(void *), void *p) { (void)a; (void)f; (void)p; return &kpool[nk++]; }
int thd_destroy(kthread_t *k) { (void)k; return 0; }
void thd_exit(void *rv) { (void)rv; jumped = 1; longjmp(jb, 1); }
void dc_ps2k_fatal(const char *what, int num) { (void)what; (void)num; jumped = 2; longjmp(jb, 1); }
void dc_stack_register(uintptr_t lo, uintptr_t hi, const char *name, int id, int fill) { (void)lo; (void)hi; (void)name; (void)id; (void)fill; }
void dc_stack_report(void) {}
void *mips_resolve(uint32_t addr) { (void)addr; return 0; }
volatile uint32_t dc_mips_argsp;
volatile uint32_t dc_wide_hi[4];
uint32_t dc_ee_sa;
int dc_host_async_inject(int id, kthread_t *k) { (void)id; (void)k; return 0; }   /* no game code: never redirected */

static uint64_t rs = 1;
static long nlzshow;     /* states printed with a lazy CRI lock pending (route 2) */
static uint32_t cri_srv, cri_svp; static int cri_lk;   /* the last CRI lock's server and stored priority (routes) */
static uint32_t cri_la0, cri_la1; static int cri_lhave, cri_pair;   /* the last lock's arguments; the last call was an unlock */
#ifdef PS2KT_ROUTE
static long ncombo[3];   /* CRI sequences by how far the combined call got (route 2) */
static long nidle[2];    /* 0xC4 pairs: made by dc_ps2k_ee_cri_idle / not (route 2) */
/* cri_adxlock_dc.c lock (lprio, server) / unlock (saved priority, server) as the native code issues them: route 1 =
 * every syscall through dc_ps2k_thread_call; 2 = dc_ps2k_ee_cri_lock / _unlock, the rest through the fast entry points.
 * Returns how far the combined call got (route 2). */
static int cri_lock_seq(uint32_t lprio, uint32_t srv, int32_t *svp, int32_t *svt) {
    int k = 0;
#if PS2KT_ROUTE == 2   /* route 1 may be built from a file without them (test_ps2k_fastcalls.sh BASE_SRC) */
    k = dc_ps2k_ee_cri_lock(lprio, srv, svp, svt);
#endif
    if (!k) { *svt = (int32_t)(PS2KT_ROUTE == 1 ? dc_ps2k_thread_call(0x2F, 0, 0) : dc_ps2k_ee_get_tid());
              *svp = (int32_t)(PS2KT_ROUTE == 1 ? dc_ps2k_thread_call(0x29, (uint32_t)*svt, lprio) : dc_ps2k_ee_change_prio((uint32_t)*svt, lprio)); }
    if (k < 2 && srv) {
        int32_t st = (int32_t)(PS2KT_ROUTE == 1 ? dc_ps2k_thread_call(0x30, srv, 0) : dc_ps2k_ee_refer(srv, 0));
        if (st == 8 || st == 0xC) PS2KT_ROUTE == 1 ? dc_ps2k_thread_call(0x39, srv, 0) : dc_ps2k_ee_resume(srv);
    }
    return k;
}
static int cri_unlock_seq(uint32_t srv, uint32_t svprio) {
    int k = 0;
#if PS2KT_ROUTE == 2
    k = dc_ps2k_ee_cri_unlock(srv, svprio);
#endif
    if (!k && srv) {
        int32_t st = (int32_t)(PS2KT_ROUTE == 1 ? dc_ps2k_thread_call(0x30, srv, 0) : dc_ps2k_ee_refer(srv, 0));
        if (st != 8 && st != 0xC) PS2KT_ROUTE == 1 ? dc_ps2k_thread_call(0x37, srv, 0) : dc_ps2k_ee_suspend(srv);
    }
    if (k < 2) { uint32_t id = PS2KT_ROUTE == 1 ? dc_ps2k_thread_call(0x2F, 0, 0) : dc_ps2k_ee_get_tid();
                 PS2KT_ROUTE == 1 ? dc_ps2k_thread_call(0x29, id, svprio) : dc_ps2k_ee_change_prio(id, svprio); }
    return k;
}
/* native KOS mutex waits of EE threads (pseudo-calls 0xC2 begin / 0xC3 end): fake mutexes whose holder is an EE thread's
 * kthread, a foreign one or none; mxw[i] = mutex index + 1 of waiter i (driver bookkeeping) */
static mutex_t fmx[3]; static int mxw[MAX_THR]; static long nmxb, nmxe, mxmax;
#endif
static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }

static void state_(FILE *o);
/* The state the game would see: with a lazy CRI lock recorded (integration11) it is printed as applied (on copies of
 * the table and counters, restored after), so the scheduler itself keeps the lock lazy for the next calls, which must
 * apply it first wherever they look at or change thread state. */
static void state(FILE *o) {
#ifdef LZ
    if (lz.on) {
        static struct ps2k_thr_copy { char b[sizeof thr]; } tc; uint32_t sm[MAX_THR / 32]; int64_t bs = back_seq; int on = lz.on;
        memcpy(&tc, thr, sizeof thr); memcpy(sm, selm, sizeof selm);
        lz_apply(); nlzshow++;
        state_(o);
        memcpy(thr, &tc, sizeof thr); memcpy(selm, sm, sizeof selm); back_seq = bs; lz.on = on;
        return;
    }
#endif
    state_(o);
}
static void state_(FILE *o) {
    fprintf(o, " cur=%d pend=%d disp=%d bs=%lld fs=%lld ws=%lld nz=%d mw=%d,%d |", cur, pending, dispatch_off, (long long)back_seq,
            (long long)front_seq, (long long)wait_seq, nzombie, n_mutex_wait, n_mlost);
    for (int i = 1; i < MAX_THR; i++) if (thr[i].used || thr[i].status)
        fprintf(o, " t%d:%d,%x,%d/%d,%lld,%d,%d,%d,%lld,%d,%d,%c", i, thr[i].used, thr[i].status, thr[i].prio, thr[i].init_prio,
                (long long)thr[i].seq, thr[i].wakeups, thr[i].wait_type, thr[i].wait_id, (long long)thr[i].wseq,
                thr[i].wake_ret, thr[i].gate.count, thr[i].k ? 'k' : '-');
    fprintf(o, " |");
    for (int i = 1; i < MAX_SEMA; i++) if (sema[i].used) fprintf(o, " s%d:%d/%d", i, sema[i].count, sema[i].max);
    fputc('\n', o);
}

int main(int argc, char **argv) {
    long steps = argc > 1 ? atol(argv[1]) : 200000; rs = argc > 2 ? strtoull(argv[2], 0, 0) : 1;
    int cap = 4 + (int)(rs * 13 % 60);   /* live-thread cap: 4..63 by seed */
    const uint64_t seed0 = rs; (void)seed0;
    /* parameter blocks the syscalls take as 32-bit addresses */
    uint8_t *lo = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (lo == MAP_FAILED || (uintptr_t)lo > 0xFFFFF000u) { fprintf(stderr, "no 32-bit mapping\n"); return 2; }
    ps2_thread_param *tp = (ps2_thread_param *)lo; ps2_sema_param *sp = (ps2_sema_param *)(lo + 256);
    ps2_thread_status *ts = (ps2_thread_status *)(lo + 512);
    sg_cur_k = &main_k;
    FILE *o = stdout;
    static const int calls[] = { 0x20, 0x20, 0x20, 0x21, 0x22, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x29, 0x2A,
        0x2B, 0x2C, 0x2D, 0x2F, 0x30, 0x32, 0x33, 0x34, 0x35, 0x37, 0x38, 0x39, 0x3A, 0x40, 0x41, 0x42, 0x42, 0x43, 0x44,
        0x44, 0x45, 0x47, 0x49
#ifdef PS2KT_ROUTE   /* the CRI lock / unlock sequences (pseudo-calls 0xC0 / 0xC1, below) */
        , 0xC0, 0xC0, 0xC1, 0xC1, 0xC2, 0xC2, 0xC2, 0xC3
#endif
    };
    for (long s = 0; s < steps; s++) {
        int n = calls[rnd(sizeof calls / sizeof *calls)];
#ifdef PS2KT_ROUTE
        /* every third block of 4000 calls is CRI-like (as in the game: lock / unlock pairs with the server threads' sleep /
         * wakeup / semaphore traffic, priority changes, status reads, mutex waits inside the windows; no Terminate,
         * Delete or DisableDispatch), so locks are recorded lazily and kept across other calls */
        static const int cri_calls[] = { 0xC0, 0xC0, 0xC0, 0xC1, 0x29, 0x2B, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x33, 0x34, 0x34,
            0x34, 0x39, 0x42, 0x43, 0x43, 0x44, 0x45, 0xC2, 0xC3, 0xC3, 0x20, 0x22 };
        if (seed0 >= 100 || (s / 4000) % 3 == 2) n = cri_calls[rnd(sizeof cri_calls / sizeof *cri_calls)];   /* seeds >= 100: always */
        if (cri_lk && rnd(3) == 0) n = 0xC1;   /* a CRI unlock right after its lock, else other calls inside the window */
        else if (cri_pair && rnd(2) == 0) n = 0xC0;   /* back-to-back pairs (integration15 repeats), as the CRI server makes */
        if (n == 0xC0 && cri_pair && rnd(4) == 0) n = 0xC4;   /* the whole next pair in one call (integration20) */
#endif
        /* caller: mostly the token holder, else a foreign KOS thread or an interrupt */
        int ctx = rnd(100);
        sg_in_int = ctx >= 95;
        sg_cur_k = ctx < 85 ? (cur ? thr[cur].k : &foreign_k) : &foreign_k;
        if (ctx < 85 && cur == 1) sg_cur_k = &main_k;
        if ((n == 0x23 || n == 0x24) && (cur <= 1 || sg_cur_k != thr[cur].k || sg_in_int)) n = 0x2F;   /* never park main */
        /* table occupancy: at most `cap` live threads (per seed), alternating grow and shrink phases of 3000 calls,
         * so the highest slot ever used (b's thr_hi) stays below the table size for most seeds and live threads
         * sit below it with holes */
        int live = 0; for (int i = 1; i < MAX_THR; i++) live += thr[i].used;
        int grow = (s / 3000) % 2 == 0;
        if (n == 0x20 && (live >= cap || !grow)) n = rnd(2) ? 0x25 : 0x21;
        else if (!grow && rnd(3) == 0) n = rnd(2) ? 0x25 : 0x21;
        uint32_t a[8] = { 0 };
        int hi = rnd(4) ? 12 : MAX_THR;                     /* ids: mostly low, sometimes anywhere */
        switch (n) {
        case 0x20: memset(tp, 0, sizeof *tp); tp->func = 0x100000 + rnd(1000) * 8; tp->stack = 0x200000; tp->stack_size = 0x1000;
                   tp->init_prio = rnd(8) ? 1 + rnd(16) : 128 * (rnd(3) == 0); a[0] = (uint32_t)(uintptr_t)tp; break;
        case 0x29: case 0x2A: a[0] = rnd(5) ? rnd(hi) : 0; a[1] = rnd(10) ? 1 + rnd(16) : rnd(200); break;
        case 0x2B: case 0x2C: a[0] = rnd(10) ? 1 + rnd(16) : rnd(200); break;
        case 0x30: case 0x31: a[0] = rnd(hi); a[1] = rnd(2) ? (uint32_t)(uintptr_t)ts : 0; break;
        case 0x40: memset(sp, 0, sizeof *sp); sp->init_count = rnd(3); sp->max_count = 1 + rnd(4); sp->attr = rnd(2);
                   a[0] = (uint32_t)(uintptr_t)sp; break;
        case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x49: a[0] = rnd(12); break;
        case 0x47: a[0] = rnd(12); a[1] = (uint32_t)(uintptr_t)sp; break;
        case 0xC0: case 0xC1: case 0xC4: a[0] = rnd(5) ? rnd(hi) : rnd(3) ? 0 : 0xFFFFFFFFu; a[1] = rnd(10) ? 1 + rnd(16) : rnd(200);
                   if (n == 0xC1 && cri_lk) { uint32_t k = rnd(12);   /* the lock's own server and priority; its server only;
                                                                       * its priority with another server (integration18, 20) */
                       if (k < 8) { a[0] = cri_srv; a[1] = cri_svp; } else if (k == 8) a[0] = cri_srv; else if (k == 9) { if (rnd(2)) a[1] = cri_svp; }
                       else { a[1] = cri_svp; if (a[0] == cri_srv) a[0]++; } }
                   if ((n == 0xC0 || n == 0xC4) && cri_lhave && rnd(3)) {   /* the previous lock again; 0xC4: or its priority with
                                                                           * another server (integration20) */
                       a[0] = cri_la0; a[1] = cri_la1;
                       if (n == 0xC4 && rnd(4) == 0) a[0] = cri_la0 + 1 + rnd(3);
                   }
                   break;
        default: a[0] = rnd(hi); a[1] = rnd(1000); break;
        }
        uint32_t ret = 0xDEADDEAD; jumped = 0;
        if (!setjmp(jb)) {
#ifdef PS2KT_ROUTE   /* test_ps2k_fastcalls.sh: the CRI fast entry points (2) against dc_ps2k_thread_call (1), same source */
            if (n == 0xC2) {   /* the holder starts waiting for a KOS mutex (KOS mutex.c genwait message) */
                int m = (int)a[0] % 3, h = (int)(a[1] % 13);
                fmx[m].holder = a[1] % 4 == 0 ? &foreign_k : thr[h].used ? thr[h].k : NULL;
                ret = 0;
                if (!sg_in_int && cur && sg_cur_k == thr[cur].k && !mxw[cur]) {
                    sg_cur_k->state = STATE_WAIT; sg_cur_k->wait_obj = &fmx[m];
                    int me = dc_ps2k_nblock_begin(&fmx[m], "mutex_lock");
                    if (me) { mxw[me] = m + 1; nmxb++; } else { sg_cur_k->state = STATE_RUNNING; sg_cur_k->wait_obj = NULL; }
                    ret = (uint32_t)me;
                }
                int nw = 0; for (int i = 1; i < MAX_THR; i++) nw += mxw[i] != 0;
                if (nw > mxmax) mxmax = nw;
            } else if (n == 0xC3) {   /* a waiter gets its mutex: release hook (any context), then its own wait end */
                int w = 0;
                for (int j = 0, i0 = (int)(a[0] % MAX_THR); j < MAX_THR && !w; j++) { int i = (i0 + j) % MAX_THR; if (mxw[i]) w = i; }
                ret = 0;
                if (w && (!thr[w].used || !thr[w].k || !thr[w].nwait)) mxw[w] = 0;   /* slot freed or reused meanwhile */
                else if (w) {
                    mutex_t *m = &fmx[mxw[w] - 1];
                    thr[w].k->state = STATE_RUNNING; thr[w].k->wait_obj = NULL;
                    dc_ps2k_mutex_unlocked(m);
                    sg_cur_k = thr[w].k; sg_in_int = 0;
                    dc_ps2k_nblock_end(w);
                    mxw[w] = 0; nmxe++; ret = (uint32_t)w;
                }
            } else
            if (n == 0xC0 || n == 0xC1) {
                /* cri_adxlock_dc.c lock (0xC0: lprio a[1], server a[0]) / unlock (0xC1: saved priority a[1], server a[0]).
                 * ret = the stored old priority (lock) / -, sv = stored id */
                int32_t svp = -7, svt = -7;
                int k = n == 0xC0 ? cri_lock_seq(a[1], a[0], &svp, &svt) : cri_unlock_seq(a[0], a[1]);
                ret = (uint32_t)svp ^ (uint32_t)svt << 16;
                if (n == 0xC0) { cri_lk = 1; cri_srv = a[0]; cri_svp = (uint32_t)svp; cri_la0 = a[0]; cri_la1 = a[1]; cri_lhave = 1; } else cri_lk = 0;
                if (PS2KT_ROUTE == 2) ncombo[k]++;
            } else if (n == 0xC4) {
                /* cri_adxlock_dc.c CRI server step with an idle handle: the lock (lprio a[1], server a[0]), at once the
                 * unlock with the priority that lock stored. Route 2: dc_ps2k_ee_cri_idle, then the poll the native step
                 * makes; else the sequences as 0xC0 / 0xC1. */
                int32_t svp = -7, svt = -7; int k = 0, np = 1 + (int)(s % 3 == 0 ? s % 32 : 0);   /* np pairs in a row */
#if PS2KT_ROUTE == 2
                k = dc_ps2k_ee_cri_idle(a[1], a[0], (uint32_t)np, &svp, &svt);
                nidle[!k]++;
                if (k && pending) dc_ps2k_thread_poll();
#endif
                for (; !k && np > 0; np--) { cri_lock_seq(a[1], a[0], &svp, &svt); cri_unlock_seq(a[0], (uint32_t)svp); }
                ret = (uint32_t)svp ^ (uint32_t)svt << 16;
                cri_lk = 0;
            } else
            if (n == 0x2F || n == 0x29 || n == 0x30 || n == 0x37 || n == 0x39) {
                if (PS2KT_ROUTE == 1) ret = dc_ps2k_thread_call(n, a[0], a[1]);
                else ret = n == 0x2F ? dc_ps2k_ee_get_tid() : n == 0x29 ? dc_ps2k_ee_change_prio(a[0], a[1])
                         : n == 0x30 ? dc_ps2k_ee_refer(a[0], a[1]) : n == 0x37 ? dc_ps2k_ee_suspend(a[0]) : dc_ps2k_ee_resume(a[0]);
            } else
#endif
            if (!dc_ps2k_thread(n, n, a, &ret)) ret = 0xBADBAD;
        }
        cri_pair = n == 0xC1 || n == 0xC4;
        uint32_t L = (uint32_t)(uintptr_t)lo, a0 = a[0] - L < 4096 ? a[0] - L : a[0], a1 = a[1] - L < 4096 ? a[1] - L : a[1];
        fprintf(o, "%ld %02x %x %x c%d j%d r%08x", s, n, a0, a1, ctx, jumped, ret);   /* parameter blocks as offsets */
        if ((n == 0x30 || n == 0x31) && a[1]) fprintf(o, " st%x,%x", ts->p.status, ts->p.cur_prio);
#ifdef EE_SELM   /* the scheduler's selectable-thread mask equals the table after every call */
        { uint32_t m[MAX_THR / 32] = { 0 };
          for (int i = 1; i < MAX_THR; i++) if (selectable(i)) m[i >> 5] |= 1u << (i & 31);
          if (memcmp(m, selm, sizeof m)) { fprintf(stderr, "selm mismatch at step %ld (call %02x)\n", s, n); exit(3); } }
#endif
        if (n == 0x47) fprintf(o, " sw%d", sp->wait_threads);
        state(o);
        if (jumped == 1 && rnd(2)) { /* an exited thread's slot may be reused: keep going */ }
    }
    int hiwater = 0; for (int i = 1; i < MAX_THR; i++) if (thr[i].used) hiwater = i;
    int ever = 0; for (int i = 1; i < MAX_THR; i++) if (thr[i].used || thr[i].status) ever = i;
    fprintf(stderr, "ps2k_thread host test: %ld steps, cap %d live, %d kthreads created, highest slot used %d, highest live "
            "at end %d", steps, cap, nk, ever, hiwater);
#ifdef PS2KT_ROUTE
    if (PS2KT_ROUTE == 2) fprintf(stderr, ", CRI sequences combined none / part / all %ld / %ld / %ld, whole pairs in one step %ld"
                                  " (not %ld)", ncombo[0], ncombo[1], ncombo[2], nidle[0], nidle[1]);
    fprintf(stderr, ", mutex waits begun / ended %ld / %ld (at most %ld at once)", nmxb, nmxe, mxmax);
#ifdef LZ
    if (PS2KT_ROUTE == 2) fprintf(stderr, ", lazy CRI locks %lu, unlocks cancelling one %lu, states shown with one pending %ld",
                                  (unsigned long)st_lzl, (unsigned long)st_lzu, nlzshow);
#if PS2KT_ROUTE == 2 && defined(LZ_REPEAT)
    fprintf(stderr, ", repeated pairs %lu", (unsigned long)st_lzr);
#endif
#endif
#endif
    fputc('\n', stderr);
    return 0;
}
