/* Function coverage + PS2 heap high-water profile for an audit game build (build-mem only, never shipped).
 *
 * Coverage: tests/mem/covpatch.py rewrites the first instruction of every selected function in the linked ELF to
 * `trapa #COV_TRAP` and stores (address, original instruction) pairs in dc_cov_tab (sorted by address). The first
 * execution traps here: the original instruction is put back (P1 write + operand-cache write-back + I-cache
 * invalidate), the hit is recorded with its first-execution sequence number, and the trap returns to the function
 * start. One exception per executed function; nothing changes afterwards. Game code runs in threads only (never
 * in a KOS IRQ, dc_ps2k_intc.c), so the trap never nests inside an exception.
 *
 * Heap profile: --wrap of the game's block/pool allocators func_000D53D0 / func_000D5460 and of the free path
 * func_000D54F0; after each call the used bytes of the affected heap descriptor (D_00877280, 12 x 0x30) are
 * recomputed with the game's own total-free walker func_000D5360 and the high-water mark is kept.
 *
 * Output (serial, from a 5 s dump thread): "COVN <hits> / <patched>", "COV <seq> <addr> ..." (new hits, 8 per line),
 * "HEAPP <id> <name> size <bytes> used <now> peak <max> allocs <n> fails <n> maxreq <bytes>".
 *
 * COV_REARM_MS (optional): once that many ms after boot, every function hit so far is patched again (IRQs off for the
 * loop) and the hit list restarts: "COVREARM <ms> <n>", then COV lines from sequence 1 again. The hits after it are
 * the functions executed in the later phase (title / gameplay loop), not only the first-ever executions.
 *
 * COV_WIN_MS (optional, item 6 phase coverage): every COV_WIN_MS ms the hits of the window are printed and re-armed:
 * "COVW <window> <ms> <mode word 0x0087099C or ffffffff> <hits>", then "COVI <table index hex> ..." (16 per line).
 * Each window lists exactly the armed functions entered in it; tests/mem/covphase.py maps windows to pad phases. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <kos.h>
#include <arch/irq.h>
#include <arch/cache.h>
#ifdef COV_WIN_MS
#include "mem/dc_vmem.h"
#endif

#define COV_TRAP  0xC8
#define COV_MAGIC 0xC0DEC0DEu
#ifndef COV_MAX
#define COV_MAX   32768   /* -DCOV_MAX=N: 12-14 B per entry (a 16 MiB run arms the resident set only) */
#endif
/* [0] magic, [1] count, then count x {addr, orig16}; filled in the ELF file by covpatch.py (lives in .data) */
uint32_t dc_cov_tab[2 + 2 * COV_MAX] = { COV_MAGIC };
static uint16_t cov_seq[COV_MAX];        /* first-hit sequence (<= COV_MAX <= 32768) */
static volatile uint32_t cov_hits, cov_bad, cov_bad_pc;
static uint32_t cov_dumped;
static uint16_t cov_order[COV_MAX];      /* index of the n-th hit function */

static void cov_trap(irq_t code, irq_context_t *ctx, void *data) {
    (void)code; (void)data;
    uint32_t pc = ctx->pc - 2;           /* TRAPA: saved PC is the next instruction */
    uint32_t lo = 0, hi = dc_cov_tab[1];
    const uint32_t *e = &dc_cov_tab[2];
    while (lo < hi) {
        uint32_t mid = (lo + hi) >> 1;
        if (e[mid * 2] < pc) lo = mid + 1; else hi = mid;
    }
    if (lo < dc_cov_tab[1] && e[lo * 2] == pc) {
        *(volatile uint16_t *)pc = (uint16_t)e[lo * 2 + 1];
        icache_sync_range(pc & ~31u, 32);           /* ocbwb + I-cache invalidate of the line */
        if (!cov_seq[lo]) { cov_order[cov_hits] = lo; cov_seq[lo] = ++cov_hits; }
        ctx->pc = pc;                               /* re-execute the restored instruction */
    } else {
        cov_bad++; cov_bad_pc = pc;                 /* not a patched site: report, skip the trapa */
    }
}

uint32_t dc_cov_hits(void) { return cov_hits; }
uint32_t dc_cov_bad(void) { return cov_bad; }

#ifndef COV_NO_HEAP
/* ---- heap profile ---- */
#define HEAP_DESC 0x00877280u
#define NHEAP 12
#define W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
static const char *const hname[NHEAP] = { "HSM", "STATIC", "MESSAGE", "PLAYER", "CSD", "PARTICLE",
                                          "AREA1", "AREA2", "AREA3", "AREA4", "TEMP_SMALL", "TEMP" };
static struct { uint32_t size, used, peak, allocs, fails, maxreq, frees; } hp[NHEAP];
extern int func_000D5360(void *desc);
static void heap_update(uint32_t desc, uint32_t req, uint32_t r, int is_alloc) {
    uint32_t i = (desc - HEAP_DESC) / 0x30;
    if (desc < HEAP_DESC || i >= NHEAP) return;
    uint32_t size = W32(desc + 4);
    int32_t fr = func_000D5360((void *)(uintptr_t)desc);
    uint32_t used = size - (uint32_t)fr;
    if (size != hp[i].size) { hp[i].size = size; hp[i].peak = 0; }   /* heap re-initialised (mode switch) */
    hp[i].used = used;
    if (used > hp[i].peak && (int32_t)used >= 0) hp[i].peak = used;
    if (is_alloc) { hp[i].allocs++; if (!r) hp[i].fails++; if (req > hp[i].maxreq) hp[i].maxreq = req; }
    else hp[i].frees++;
}
extern void *__real_func_000D53D0(char *s, int n, int f);
void *__wrap_func_000D53D0(char *s, int n, int f) {
    void *r = __real_func_000D53D0(s, n, f); heap_update((uint32_t)(uintptr_t)s, (uint32_t)n, (uint32_t)(uintptr_t)r, 1); return r;
}
extern void *__real_func_000D5460(char *s, int n, int f);
void *__wrap_func_000D5460(char *s, int n, int f) {
    void *r = __real_func_000D5460(s, n, f); heap_update((uint32_t)(uintptr_t)s, (uint32_t)n, (uint32_t)(uintptr_t)r, 1); return r;
}
/* free path: the word before the object is the descriptor backpointer of its block header (header 0x40 -> +0x3C,
 * heap 10 header 0x20 -> +0x1C) or the 0xFEFEFEFE tag of a TEMP_SMALL pool object */
extern uint32_t __real_func_000D54F0(uint32_t p);
uint32_t __wrap_func_000D54F0(uint32_t p) {
    uint32_t desc = 0;
    if (p >= 0x40 && p < 0x02000000u) {
        uint32_t d = W32(p - 4);
        if (d - HEAP_DESC < NHEAP * 0x30) desc = d;
        else if (d == 0xFEFEFEFEu) desc = HEAP_DESC + 10 * 0x30;
    }
    uint32_t r = __real_func_000D54F0(p);
    if (desc) heap_update(desc, 0, 0, 0);
    return r;
}

#endif

static mutex_t dump_mtx = MUTEX_INITIALIZER;
void dc_mem_dump(void) {
    mutex_lock(&dump_mtx);
    uint32_t n = cov_hits;
    printf("COVN %lu / %lu bad %lu (last %08lx)\n", (unsigned long)n, (unsigned long)dc_cov_tab[1],
           (unsigned long)cov_bad, (unsigned long)cov_bad_pc);
    while (cov_dumped < n) {
        char line[128]; int o = snprintf(line, sizeof line, "COV %lu", (unsigned long)(cov_dumped + 1));
        for (int k = 0; k < 8 && cov_dumped < n; k++, cov_dumped++)
            o += snprintf(line + o, sizeof line - o, " %08lx", (unsigned long)dc_cov_tab[2 + cov_order[cov_dumped] * 2]);
        printf("%s\n", line);
    }
#ifndef COV_NO_HEAP
    for (int i = 0; i < NHEAP; i++) if (hp[i].allocs || hp[i].size)
        printf("HEAPP %d %s size %lu used %lu peak %lu allocs %lu frees %lu fails %lu maxreq %lu\n", i, hname[i],
               (unsigned long)hp[i].size, (unsigned long)hp[i].used, (unsigned long)hp[i].peak, (unsigned long)hp[i].allocs,
               (unsigned long)hp[i].frees, (unsigned long)hp[i].fails, (unsigned long)hp[i].maxreq);
#endif
    mutex_unlock(&dump_mtx);
}

#ifdef COV_REARM_MS
static void cov_rearm(void) {
    const uint32_t n = dc_cov_tab[1], *e = &dc_cov_tab[2];
    uint32_t k = 0;
    mutex_lock(&dump_mtx);
    int o = irq_disable();
    cov_hits = 0; cov_dumped = 0;
    for (uint32_t i = 0; i < n; i++)
        if (cov_seq[i]) {
            cov_seq[i] = 0; k++;
            *(volatile uint16_t *)(uintptr_t)e[i * 2] = 0xC300u | COV_TRAP;
            icache_sync_range(e[i * 2] & ~31u, 32);
        }
    irq_restore(o);
    printf("COVREARM %lu %lu\n", (unsigned long)timer_ms_gettime64(), (unsigned long)k);
    mutex_unlock(&dump_mtx);
}
#endif

#ifdef COV_WIN_MS
static uint16_t cov_win[COV_MAX];
static void cov_window(void) {
    static uint32_t w;
    const uint32_t *e = &dc_cov_tab[2];
    mutex_lock(&dump_mtx);
    int o = irq_disable();
    uint32_t n = cov_hits;
    for (uint32_t i = 0; i < n; i++) {
        uint32_t x = cov_order[i];
        cov_win[i] = (uint16_t)x; cov_seq[x] = 0;
        *(volatile uint16_t *)(uintptr_t)e[x * 2] = 0xC300u | COV_TRAP;
        icache_sync_range(e[x * 2] & ~31u, 32);
    }
    cov_hits = 0; cov_dumped = 0;
    irq_restore(o);
    uint32_t mode = dc_vm_owns(0x0087099Cu) ? *(volatile uint32_t *)0x0087099Cu : 0xFFFFFFFFu;
    printf("COVW %lu %lu %lx %lu\n", (unsigned long)w++, (unsigned long)timer_ms_gettime64(), (unsigned long)mode, (unsigned long)n);
    for (uint32_t i = 0; i < n; ) {
        char line[96]; int k = snprintf(line, sizeof line, "COVI");
        for (int j = 0; j < 16 && i < n; j++, i++) k += snprintf(line + k, sizeof line - k, " %x", (unsigned)cov_win[i]);
        printf("%s\n", line);
    }
    mutex_unlock(&dump_mtx);
}
#endif

static void *dump_thread(void *a) {
    (void)a;
#ifdef COV_WIN_MS
    for (;;) { thd_sleep(COV_WIN_MS); cov_window(); }
#endif
    for (;;) {
        thd_sleep(5000);
#ifdef COV_REARM_MS
        static int rearmed;
        if (!rearmed && timer_ms_gettime64() >= (COV_REARM_MS)) { dc_mem_dump(); cov_rearm(); rearmed = 1; }
#endif
        dc_mem_dump();
    }
    return NULL;
}

/* --wrap=main: install the trap handler before any game code runs, start the dump thread (prio 1 = above the game
 * threads; thd_create's first argument is "detach", not a priority) and dump once more at exit (the heap-exhausted
 * and fatal paths end in arch_exit -> exit, so the final dump marks the farthest point the boot reached). */
extern int __real_main(int, char **);
int __wrap_main(int argc, char **argv) {
    irq_set_handler(IRQ_TRAP_CODE(COV_TRAP), cov_trap, NULL);
    if (dc_cov_tab[0] != COV_MAGIC) printf("COV: table not patched\n");
    printf("COV: %lu functions patched\n", (unsigned long)dc_cov_tab[1]);
    kthread_t *t = thd_create(1, dump_thread, NULL);
    if (t) thd_set_prio(t, 1);
    atexit(dc_mem_dump);
    return __real_main(argc, argv);
}
