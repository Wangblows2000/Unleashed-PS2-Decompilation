/* Host test: IOP hard-timer ticks and IOP threads (src/aica/iop_env.c: the tick duty, SleepThread, DelayThread, the
 * iop-timer thread, sceSifRpcLoop, RPC calls) on POSIX threads (hoststub_iop/kos.h). A fake module shaped like SNDFI.IRX
 * (IOP_SRC = the iop_env.c under test): a sound thread that sleeps until the 5 ms timer handler wakes it, sometimes
 * delays 50 us or 30 ms (ticks fall into the long delays), an RPC server thread parked in sceSifRpcLoop with "EE"
 * calls arriving at random, then the sound thread returning, the timer stopped and restarted. Checked:
 *   - every tick runs once, never early, at most LATE_US late; no IOP code ever runs concurrently with other IOP code;
 *   - the handler runs at the timer's KOS priority, the threads' own code at the IOP thread priority;
 *   - one sound-thread iteration per tick; ticks go on after the sound thread returns (the timer thread again), none
 *     run while the timer is stopped (the base ran one more if it was asleep for it), and they resume after a restart.
 * Run by tests/aica/host_eq.sh for the base and the new iop_env.c (both must pass) and for mutants (each must fail). */
#define _GNU_SOURCE
#include "kos.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include <sys/mman.h>
#include <stdatomic.h>
/* IOP addresses are 32-bit: all IOP memory (stacks, buffers, parameter blocks) from a low mapping */
static uint8_t *lo_base; static size_t lo_off;
static pthread_mutex_t lo_m = PTHREAD_MUTEX_INITIALIZER;
static void *lo_memalign(size_t a, size_t n) {
    pthread_mutex_lock(&lo_m);
    lo_off = (lo_off + a - 1) & ~(a - 1);
    void *p = lo_base + lo_off; lo_off += n;
    pthread_mutex_unlock(&lo_m);
    return p;
}
#define memalign(a, n) lo_memalign((a), (n))
#define malloc(n) lo_memalign(16, (n))
#define free(p) ((void)(p))
#include IOP_SRC
#undef malloc
#undef free

static __thread kthread_t *self;
static kthread_t main_k = { .prio = PRIO_DEFAULT };
kthread_t *thd_get_current(void) { return self ? self : &main_k; }
static void *tramp(void *p) { kthread_t *k = p; self = k; return k->fn(k->arg); }
kthread_t *thd_create_ex(const kthread_attr_t *a, void *(*fn)(void *), void *arg) {
    kthread_t *k = calloc(1, sizeof *k);
    k->prio = a->prio; k->fn = fn; k->arg = arg;
    pthread_attr_t pa; pthread_attr_init(&pa); pthread_attr_setdetachstate(&pa, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&k->t, &pa, tramp, k)) return NULL;
    return k;
}
u8 sndfi_img[64]; const u32 sndfi_size = 64, sndfi_lo = 0, sndfi_dm_lo = 0;
u8 iop_dm[1312];
void sndfi_relocate(void) {}
u32 sndfi_entry(void) { return 1; }
int sndfi_idle(u32 ask[2]) { ask[0] = ask[1] = 0; return 0; }
int sndfi_skip(u32 k) { (void)k; return 0; }
const void *sndfi_batch0(const void *send) { (void)send; return NULL; }
uint32_t aica_sd_left(uint32_t v) { (void)v; return 0; }

enum { E_LOAD = 1, E_TIMER, E_MAIN, E_RPC, E_SRV };
#define PER_US 5000u
#define COMPARE 720u                      /* 720 * 256 / 36.864 MHz = 5 ms */
#define LATE_US 15000u                    /* host scheduling noise reaches a few ms; a missed tick in a 30 ms delay is ~25 ms late */
static u32 main_tid, rpc_tid, rpc_buf;
static int inside, stop_main;            /* under the IOP lock (all IOP code runs under it) */
static long main_done;
static long ticks, tick_base, loops, bad_conc, bad_tprio, bad_mprio, early;
static uint64_t t_start, max_late;
static void enter(void) { if (inside) bad_conc++; inside = 1; }
static void leave(void) { inside = 0; }
static u32 param(u32 entry) {
    u32 p = (u32)(uintptr_t)lo_memalign(16, 32);
    MW(p + 8) = entry; MW(p + 12) = 0x1000; MW(p + 16) = 40;
    return p;
}
u32 sndfi_call(u32 addr, u32 a0, u32 a1, u32 a2, u32 a3, u32 sp) {
    (void)a0; (void)a1; (void)a2; (void)a3;
    switch (addr) {
    case E_LOAD:                          /* module entry: sound thread, RPC thread, 5 ms hard timer */
        enter();
        main_tid = IMP_thbase_4(param(E_MAIN), 0, 0, 0, sp); IMP_thbase_6(main_tid, 0, 0, 0, sp);
        rpc_tid = IMP_thbase_4(param(E_RPC), 0, 0, 0, sp); IMP_thbase_6(rpc_tid, 0, 0, 0, sp);
        IMP_timrman_4(0, 0, 256, 0, sp); IMP_timrman_22(0, 0, 0, 256, sp); IMP_timrman_20(0, COMPARE, E_TIMER, 0, sp);
        t_start = timer_us_gettime64(); tick_base = ticks;
        IMP_timrman_23(0, 0, 0, 0, sp);
        leave();
        return 0;
    case E_TIMER: {                       /* the handler: wakes the sound thread */
        enter();
        if (thd_get_current()->prio != PRIO_DEFAULT - 2) bad_tprio++;
        uint64_t now = timer_us_gettime64(), due = t_start + (uint64_t)(ticks - tick_base + 1) * PER_US;
        if (now + 1000 < due) early++;
        if (now > due && now - due > max_late) max_late = now - due;
        ticks++;
        IMP_thbase_26(main_tid, 0, 0, 0, sp);
        leave();
        return COMPARE;
    }
    case E_MAIN:                          /* the sound thread */
        for (;;) {
            enter();
            if (thd_get_current()->prio != PRIO_DEFAULT - 1) bad_mprio++;
            loops++;
            if (stop_main) { main_done = 1; leave(); return 0; }
            u32 d = loops % 41 == 0 ? 30000 : loops % 5 == 0 ? 50 : 0;
            leave();
            if (d) IMP_thbase_33(d, 0, 0, 0, sp);
            IMP_thbase_24(0, 0, 0, 0, sp);
        }
    case E_RPC:                           /* RPC server thread */
        enter();
        rpc_buf = (u32)(uintptr_t)lo_memalign(64, 64);
        IMP_sifcmd_17(0, 0x1234, E_SRV, rpc_buf, sp);
        leave();
        IMP_sifcmd_22(0, 0, 0, 0, sp);    /* parks */
        return 0;
    case E_SRV: {                         /* RPC server function: some work under the lock */
        enter();
        uint64_t t = timer_us_gettime64(); while (timer_us_gettime64() - t < 150) ;
        leave();
        return rpc_buf;
    }
    }
    return 0;
}
static volatile int ee_run = 1;
static void *ee_traffic(void *p) {        /* "EE" RPC calls at random */
    (void)p; unsigned r = 1; uint8_t snd[16] = { 1 }, rcv[16];
    while (ee_run) { r = r * 1103515245u + 12345u; thd_sleep(r >> 16 & 3); iop_rpc_call(0x1234, 1, snd, 16, rcv, 16); }
    return NULL;
}
static int fails;
static void check(int ok, const char *what, long a, long b) { if (!ok) { fails++; fprintf(stderr, "FAIL %s (%ld, %ld)\n", what, a, b); } }
static long snap(long *v) { iop_lock(); long x = *v; iop_unlock(); return x; }
int main(void) {
    lo_base = mmap(NULL, 8 << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (lo_base == MAP_FAILED) { fprintf(stderr, "no 32-bit mapping\n"); return 2; }
    setvbuf(stdout, NULL, _IONBF, 0);
    iop_sndfi_start();
    pthread_t ee; pthread_create(&ee, NULL, ee_traffic, NULL);
    thd_sleep(2500);                      /* 1. sound thread + RPC traffic + delays */
    iop_lock();
    uint64_t el = timer_us_gettime64() - t_start; long t1 = ticks - tick_base, l1 = loops;
    iop_unlock();
    long want = (long)(el / PER_US);
    check(t1 >= want - 1 - (long)(max_late / PER_US) && t1 <= want, "ticks in phase 1", t1, want);
    check(l1 >= t1 - 1 && l1 <= t1 + 1, "sound-thread iterations per tick", l1, t1);
    ee_run = 0; pthread_join(ee, NULL);
    iop_lock(); stop_main = 1; iop_unlock();
    thd_sleep(400);                       /* 2. the sound thread has returned: ticks go on */
    check(snap(&main_done) == 1, "sound thread returned", 0, 0);
    long t2 = snap(&ticks);
    thd_sleep(300);
    long d2 = snap(&ticks) - t2;
    check(d2 >= 300000 / PER_US - 3 && d2 <= 300000 / PER_US + 1, "ticks after the sound thread returned", d2, 300000 / PER_US);
    iop_lock(); IMP_timrman_6(0, 0, 0, 0, 0); long t3 = ticks; iop_unlock();   /* 3. timer stopped */
    thd_sleep(200);
    check(snap(&ticks) - t3 <= 1, "no ticks while stopped (but one already due)", snap(&ticks) - t3, 0);   /* base: one */
    t3 = snap(&ticks);
    iop_lock(); t_start = timer_us_gettime64(); tick_base = ticks; IMP_timrman_23(0, 0, 0, 0, 0); iop_unlock();   /* 4. restart */
    thd_sleep(300);
    long d4 = snap(&ticks) - t3;
    check(d4 >= 300000 / PER_US - 3 && d4 <= 300000 / PER_US, "ticks after a restart", d4, 300000 / PER_US);
    iop_lock();
    check(!bad_conc, "IOP code concurrent with IOP code", bad_conc, 0);
    check(!bad_tprio, "handler not at the timer priority", bad_tprio, ticks);
    check(!bad_mprio, "sound thread not at the IOP thread priority", bad_mprio, loops);
    check(!early, "ticks early", early, 0);
    check(max_late <= LATE_US, "tick lateness (us)", (long)max_late, LATE_US);
    fprintf(stderr, "host_iop_tick: %s: %ld ticks, %ld sound-thread iterations, latest tick %lu us late, iop_timer_ticks %u\n",
            fails ? "FAIL" : "PASS", ticks, loops, (unsigned long)max_late, (unsigned)iop_timer_ticks());
    iop_unlock();
    return fails ? 1 : 0;
}
