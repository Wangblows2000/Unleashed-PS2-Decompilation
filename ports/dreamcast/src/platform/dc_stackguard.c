/* Stack guards + high-water tracking for every thread that runs translated game code.
 * Translated (mips2c) frames are much larger than the original EE frames, so stack demand must be MEASURED:
 *  - main ([kernel]) KOS stack: fixed 64 KiB at [_arch_mem_top - 64 KiB, _arch_mem_top) directly above the KOS
 *    heap top (mm_sbrk limit), so an overflow silently writes into the newest heap blocks;
 *  - EE threads (dc_ps2k_thread.c): own canary-filled stacks.
 * Whole stacks are pre-filled with a canary; the lowest GUARD bytes are checked on every EE syscall and in the
 * watchdog, so the FIRST breach is reported with the thread that was running and its pc/stack. */
#include <kos.h>
#include <kos/thread.h>
#include <stdio.h>
#include <stdint.h>
#include <malloc.h>
#include <stdlib.h>
#include <unistd.h>
#include "dc_stackguard.h"

#define CANARY 0xDEADBEEFu
#define GUARD  256u
#define MAX_STK 72

static struct { uintptr_t lo, hi; const char *name; int id; } stk[MAX_STK];
static int nstk, breached;
/* htop = the RAM between the KOS heap and the main stack. KOS malloc owns it up to the CURRENT brk (it grows by
 * sbrk into it: the b10 RAM32 boot carved a 192 KiB block out of it at 8de30000 and was reported as a FOREIGN
 * WRITE), so only [brk, main stack) is checked: a write there is a wild pointer, never a malloc block. */
static uintptr_t htop_lo;
static uintptr_t chk_lo(int i) {
    if (!htop_lo || stk[i].lo != htop_lo) return stk[i].lo;
    uintptr_t b = (((uintptr_t)sbrk(0) | 0x80000000u) + 15) & ~(uintptr_t)15;
    return b <= stk[i].lo ? stk[i].lo : b < stk[i].hi ? b : stk[i].hi;
}

void dc_stack_register(uintptr_t lo, uintptr_t hi, const char *name, int id, int fill) {
    if (fill) for (uint32_t *p = (uint32_t *)lo; (uintptr_t)p < hi; p++) *p = CANARY;
    for (int i = 0; i < nstk; i++) if (stk[i].lo == lo) { stk[i].hi = hi; stk[i].name = name; stk[i].id = id; return; }
    if (nstk < MAX_STK) { stk[nstk].lo = lo; stk[nstk].hi = hi; stk[nstk].name = name; stk[nstk].id = id; nstk++; }
}
void dc_stack_unregister(uintptr_t lo) {
    for (int i = 0; i < nstk; i++) if (stk[i].lo == lo) { stk[i] = stk[--nstk]; return; }
}
int dc_stack_is_registered(uintptr_t lo) {
    for (int i = 0; i < nstk; i++) if (stk[i].lo == lo) return 1;
    return 0;
}
/* Guarded platform thread (dc_stackguard.h). The stack is filled before thd_create_ex, so no frame of the new thread
 * can be overwritten, and the hot-path / watchdog checks catch an overflow of a stack cut below its old KOS default. */
kthread_t *dc_thd_create_guarded(const kthread_attr_t *attr, void *(*fn)(void *), void *arg) {
    kthread_attr_t a = *attr;
    size_t n = (a.stack_size + 31u) & ~(size_t)31u;
    void *s = n ? aligned_alloc(32, n) : NULL;
    if (!s) return thd_create_ex(attr, fn, arg);
    a.stack_ptr = s; a.stack_size = n;
    dc_stack_register((uintptr_t)s, (uintptr_t)s + n, a.label ? a.label : "thd", 0, 1);
    kthread_t *t = thd_create_ex(&a, fn, arg);
    if (!t) { dc_stack_unregister((uintptr_t)s); free(s); return NULL; }
    dc_stack_register((uintptr_t)s, (uintptr_t)s + n, a.label ? a.label : "thd", (int)t->tid, 0);   /* id = tid */
    return t;
}
/* main: fill from the stack bottom up to just below the live sp */
void dc_stack_guard_main(void) {
    uintptr_t hi = (uintptr_t)_arch_mem_top, lo = hi - THD_KERNEL_STACK_SIZE, sp;
    __asm__ volatile("mov r15, %0" : "=r"(sp));
    kthread_t *t = thd_get_current();
    printf("STK main: sp %08lx, kthread stack %p size %u, KOS kernel-stack region [%08lx,%08lx)\n", (unsigned long)sp,
           t->stack, (unsigned)t->stack_size, (unsigned long)lo, (unsigned long)hi);
    if (t->stack && t->stack_size) { lo = (uintptr_t)t->stack; hi = lo + t->stack_size; }
    if (sp <= lo + 1024 || sp > hi) { printf("STK main: sp outside its stack, not guarded\n"); return; }
    for (uint32_t *p = (uint32_t *)lo; (uintptr_t)p < sp - 1024; p++) *p = CANARY;
    dc_stack_register(lo, hi, "main", 1, 0);
    { extern uint32_t *dc_stack_main_word; dc_stack_main_word = (uint32_t *)lo; }
    {   /* DIAG: free KOS heap between the PS2 heap end and the main stack; nothing should write it.
         * The fill starts above the KOS malloc TOP chunk, never at the PS2 heap end alone: blocks malloc'd after the
         * PS2 heap (thread stacks, the dc_vmem frame pool and its alignment slack, COLD=1) can lie above
         * dc_psheap_phys_end, and filling them destroys live stacks and malloc chunk headers (mallinfo in the
         * watchdog then follows a NULL bin link). The top chunk ends at the current brk; keepcost is its size. */
        extern uintptr_t dc_psheap_phys_end;
        struct mallinfo mi = mallinfo();
        uintptr_t top = ((uintptr_t)sbrk(0) | 0x80000000u) - (uintptr_t)mi.keepcost;
        uintptr_t brk = (((uintptr_t)sbrk(0) | 0x80000000u) + 15) & ~(uintptr_t)15;
        uintptr_t he = (top > dc_psheap_phys_end ? top : dc_psheap_phys_end) + 16;
        if (he < brk) he = brk;
        if (he < lo) {
            extern uint32_t dc_vm_phys(uint32_t va, uint32_t *run) __attribute__((weak));
            extern int dc_vm_anon_peek(uint32_t va, uint32_t *pa) __attribute__((weak));
            extern uint32_t dc_psheap_end(void);
            uint32_t run = 0, last = dc_psheap_end() - 4, pa = 0xFFFFFFFFu;
            int ab = dc_vm_anon_peek ? dc_vm_anon_peek(last, &pa) : -1;   /* ANON heap: peek, never back the page */
            if (ab < 0) pa = dc_vm_phys ? dc_vm_phys(last, &run) : 0xFFFFFFFFu;
            else if (!ab) pa = 0xFFFFFFFFu;
            dc_stack_register(he, lo, "htop", 0, 1); htop_lo = he;
            printf("STK htop [%08lx,%08lx) guarded above kos brk %08lx; PS2 heap last word %08lx -> phys %08lx (heap phys end %08lx)\n",
                   (unsigned long)he, (unsigned long)lo, (unsigned long)brk, (unsigned long)last, (unsigned long)pa,
                   (unsigned long)dc_psheap_phys_end);
        }
        /* UTLB dump: VPN/PPN/size of every valid entry */
        for (int e = 0; e < 64; e++) {
            uint32_t aa = *(volatile uint32_t *)(0xF6000000u | (e << 8)), da = *(volatile uint32_t *)(0xF7000000u | (e << 8));
            if (!(da & 0x100)) continue;
            static const char *const sz[4] = {"1K", "4K", "64K", "1M"};
            printf("UTLB %2d va %08lx pa %08lx %s\n", e, (unsigned long)(aa & 0xFFFFFC00u), (unsigned long)(da & 0x1FFFFC00u),
                   sz[((da >> 6) & 2) | ((da >> 4) & 1)]);
        }
    }
}
extern void dc_prof_stk_report(const char *why) __attribute__((weak));   /* PROF=1: every KOS thread (src/prof) */
void dc_stack_report(void) {
    if (dc_prof_stk_report) dc_prof_stk_report("fault");
    for (int i = 0; i < nstk; i++) {
        uintptr_t lo = chk_lo(i);   /* htop: from the current KOS brk */
        const uint32_t *p = (const uint32_t *)lo;
        uint32_t n = (uint32_t)((stk[i].hi - lo) / 4), sz = n * 4, b = 0, t;
        while (b < n && p[b] != CANARY) b++;            /* intrusion from BELOW (foreign writes at the bottom) */
        t = b; while (t < n && p[t] == CANARY) t++;      /* untouched run: above it = used by the stack itself */
        printf("STK %-5s %2d [%08lx,%08lx) size %u: stack used %u (deepest sp %08lx), untouched %u, bottom intrusion %u bytes%s\n",
               stk[i].name, stk[i].id, (unsigned long)lo, (unsigned long)stk[i].hi, (unsigned)sz, (unsigned)((n - t) * 4),
               (unsigned long)(lo + t * 4), (unsigned)((t - b) * 4), (unsigned)(b * 4), b ? "  FOREIGN WRITE" : "");
        if (b) {
            printf("   bottom words:"); for (uint32_t k = 0; k < 8 && k < b; k++) printf(" %08lx", (unsigned long)p[k]); printf("\n");
            /* extent of the same fill BELOW the stack (what lies under it is the KOS heap top) */
            const uint32_t *q = p; uint32_t below = 0;
            while (below < 65536 && q[-1 - (int)below] == p[0]) below++;
            printf("   same word continues %u bytes below lo (%08lx); words below that:", (unsigned)(below * 4),
                   (unsigned long)(lo - below * 4));
            for (int k = 1; k <= 4; k++) printf(" %08lx", (unsigned long)q[-(int)below - k]);
            printf("\n");
            /* run-length map of the 320 KiB under the stack (KOS heap top): locate the block that overflowed */
            const uint32_t *r = (const uint32_t *)(lo - 0x50000); int lines = 0;
            while (r < (const uint32_t *)(lo + b * 4) && lines < 60) {
                const uint32_t *e = r + 1; while (e < (const uint32_t *)(lo + b * 4) && *e == *r) e++;
                if (e - r >= 16) { printf("   run %08lx..%08lx = %08lx\n", (unsigned long)r, (unsigned long)e, (unsigned long)*r); lines++; }
                r = e;
            }
        }
    }
}
/* Fast test of stack i's guard: XOR-OR of its GUARD/4 lowest words against the canary, no early exit, 8 words per
 * step (about half the instructions of the reporting loop below, which then locates the word). */
static inline int guard_dirty(int i) {
    const uint32_t *p = (const uint32_t *)chk_lo(i);
    uintptr_t n = (stk[i].hi - (uintptr_t)p) / 4;
    uint32_t acc = 0, k = 0;
    if (n >= GUARD / 4) {
        for (; k < GUARD / 4; k += 8)
            acc |= (p[k] ^ CANARY) | (p[k + 1] ^ CANARY) | (p[k + 2] ^ CANARY) | (p[k + 3] ^ CANARY)
                 | (p[k + 4] ^ CANARY) | (p[k + 5] ^ CANARY) | (p[k + 6] ^ CANARY) | (p[k + 7] ^ CANARY);
    } else for (; k < n; k++) acc |= p[k] ^ CANARY;
    return acc != 0;
}
/* Guard check of stack i: its GUARD lowest bytes must still hold the canary. Reports the first breach once (thread
 * running now + its sp) and returns 1. */
static int check_one(int i, const char *where) {
    if (!guard_dirty(i)) return 0;
    const uint32_t *p = (const uint32_t *)chk_lo(i);
    for (uint32_t k = 0; k < GUARD / 4 && (uintptr_t)(p + k) < stk[i].hi; k++) if (p[k] != CANARY) {
        uintptr_t sp; __asm__ volatile("mov r15, %0" : "=r"(sp));
        breached = 1;
        printf("STACK GUARD BREACHED: %s %d [%08lx,%08lx) word +%u = %08lx; detected at %s in thread '%s' sp %08lx\n",
               stk[i].name, stk[i].id, (unsigned long)(uintptr_t)p, (unsigned long)stk[i].hi, (unsigned)(k * 4),
               (unsigned long)p[k], where, thd_get_current()->label, (unsigned long)sp);
        dc_stack_report();
        {   /* DIAG: code-address words on the current stack, innermost first (offline: symbolize, count frames) */
            int n = 0;
            printf("STK scan sp %08lx..%08lx:", (unsigned long)sp, (unsigned long)stk[i].hi);
            for (uint32_t *w = (uint32_t *)(sp & ~3u); (uintptr_t)w < stk[i].hi && n < 4000; w++)
                if (*w >= 0x8c010000u && *w < (uint32_t)(uintptr_t)&_etext && (*w & 1) == 0) { printf(" %lx", (unsigned long)*w); n++; }
            printf("\n");
        }
        { extern void dc_trace_dump(void); dc_trace_dump(); }
        return 1;
    }
    return 0;
}
/* Every stack (watchdog, and the computed-call quick check once the main stack's first guard word changed). */
void dc_stack_check_all(const char *where) {
    if (breached) return;
    for (int i = 0; i < nstk; i++) if (check_one(i, where)) return;
}
/* Hot paths (every EE syscall, sceSifCallRpc, the PS2 sbrk): DC_STACK_RR stacks per call, round robin, so every guard
 * word of every stack is still checked within nstk / DC_STACK_RR calls (a canary, once overwritten, stays changed, so
 * a breach is still caught, at most that many calls later; the report names the breached stack either way). Checking
 * all stacks on every call cost 64 words x nstk per syscall: 12.5 ms per frame, 23 % of the SH-4, on the b17 no-card
 * dialog (build-sh4/prof/b17, docs/SH4_PERF.md). Plus the caller's own stack (own_stack). */
#ifndef DC_STACK_RR
#define DC_STACK_RR 2
#endif
/* The calling thread's own stack (the one an overflow in the running code breaches) is checked on every call as
 * well: detected at the first hot-path call after the overflow, with the culprit thread running. Found from sp; a
 * small cache keyed by the KOS thread avoids the range scan (validated by the range test, so a stale entry after
 * dc_stack_unregister only costs the scan). */
static int own_stack(void) {
    uintptr_t sp; __asm__ volatile("mov r15, %0" : "=r"(sp));
    static struct { const void *t; int i; } oc[8];
    const void *t = thd_get_current();
    unsigned h = ((uintptr_t)t >> 4) & 7;
    int i = oc[h].i;
    if (oc[h].t == t && i < nstk && sp >= stk[i].lo && sp < stk[i].hi) return i;
    for (i = 0; i < nstk; i++) if (sp >= stk[i].lo && sp < stk[i].hi) { oc[h].t = t; oc[h].i = i; return i; }
    return -1;
}
void dc_stack_check(const char *where) {
    static int rr;
    if (breached) return;
    int own = own_stack();
    if (own >= 0 && check_one(own, where)) return;
    for (int j = 0; j < DC_STACK_RR && j < nstk; j++) {
        if (rr >= nstk) rr = 0;
        if (check_one(rr++, where)) return;
    }
}
/* very cheap: first guard word of the main stack only (called on every computed call) */
uint32_t *dc_stack_main_word;
void dc_stack_quick(uint32_t where_pc) {
    if (breached || !dc_stack_main_word || *dc_stack_main_word == CANARY) return;
    char b[48]; snprintf(b, sizeof b, "computed call to %08lx", (unsigned long)where_pc);
    dc_stack_check_all(b);
}

/* abort() override: newlib/KOS abort is silent ("arch: aborting the system"); name the caller and thread so the
 * cause is identifiable (KOS assert/new-failure/terminate all end here). */
void abort(void) {
    void *ra = __builtin_return_address(0);
    kthread_t *t = thd_get_current();
    dbgio_printf("ABORT: called from %p thread %d (%s)\n", ra, t ? (int)t->tid : -1, t ? t->label : "?");
    extern void dc_trace_dump(void); dc_trace_dump();
    arch_abort();
    for (;;) {}
}
