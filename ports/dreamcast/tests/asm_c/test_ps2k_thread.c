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
static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }

static void state(FILE *o) {
    fprintf(o, " cur=%d pend=%d disp=%d bs=%lld fs=%lld ws=%lld nz=%d |", cur, pending, dispatch_off, (long long)back_seq,
            (long long)front_seq, (long long)wait_seq, nzombie);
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
    /* parameter blocks the syscalls take as 32-bit addresses */
    uint8_t *lo = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (lo == MAP_FAILED || (uintptr_t)lo > 0xFFFFF000u) { fprintf(stderr, "no 32-bit mapping\n"); return 2; }
    ps2_thread_param *tp = (ps2_thread_param *)lo; ps2_sema_param *sp = (ps2_sema_param *)(lo + 256);
    ps2_thread_status *ts = (ps2_thread_status *)(lo + 512);
    sg_cur_k = &main_k;
    FILE *o = stdout;
    static const int calls[] = { 0x20, 0x20, 0x20, 0x21, 0x22, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x29, 0x2A,
        0x2B, 0x2C, 0x2D, 0x2F, 0x30, 0x32, 0x33, 0x34, 0x35, 0x37, 0x38, 0x39, 0x3A, 0x40, 0x41, 0x42, 0x42, 0x43, 0x44,
        0x44, 0x45, 0x47, 0x49 };
    for (long s = 0; s < steps; s++) {
        int n = calls[rnd(sizeof calls / sizeof *calls)];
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
        case 0x30: a[0] = rnd(hi); a[1] = rnd(2) ? (uint32_t)(uintptr_t)ts : 0; break;
        case 0x40: memset(sp, 0, sizeof *sp); sp->init_count = rnd(3); sp->max_count = 1 + rnd(4); sp->attr = rnd(2);
                   a[0] = (uint32_t)(uintptr_t)sp; break;
        case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x49: a[0] = rnd(12); break;
        case 0x47: a[0] = rnd(12); a[1] = (uint32_t)(uintptr_t)sp; break;
        default: a[0] = rnd(hi); a[1] = rnd(1000); break;
        }
        uint32_t ret = 0xDEADDEAD; jumped = 0;
        if (!setjmp(jb)) {
#ifdef PS2KT_ROUTE   /* test_ps2k_fastcalls.sh: the CRI fast entry points (2) against dc_ps2k_thread_call (1), same source */
            if (n == 0x2F || n == 0x29 || n == 0x30 || n == 0x37 || n == 0x39) {
                if (PS2KT_ROUTE == 1) ret = dc_ps2k_thread_call(n, a[0], a[1]);
                else ret = n == 0x2F ? dc_ps2k_ee_get_tid() : n == 0x29 ? dc_ps2k_ee_change_prio(a[0], a[1])
                         : n == 0x30 ? dc_ps2k_ee_refer(a[0], a[1]) : n == 0x37 ? dc_ps2k_ee_suspend(a[0]) : dc_ps2k_ee_resume(a[0]);
            } else
#endif
            if (!dc_ps2k_thread(n, n, a, &ret)) ret = 0xBADBAD;
        }
        uint32_t L = (uint32_t)(uintptr_t)lo, a0 = a[0] - L < 4096 ? a[0] - L : a[0], a1 = a[1] - L < 4096 ? a[1] - L : a[1];
        fprintf(o, "%ld %02x %x %x c%d j%d r%08x", s, n, a0, a1, ctx, jumped, ret);   /* parameter blocks as offsets */
        if (n == 0x30 && a[1]) fprintf(o, " st%x,%x", ts->p.status, ts->p.cur_prio);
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
            "at end %d\n", steps, cap, nk, ever, hiwater);
    return 0;
}
