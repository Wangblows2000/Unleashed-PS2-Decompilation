/* KOS heap spill into the ANON pool: malloc / memalign / calloc / realloc that find the KOS heap full are served from
 * spill arenas carved out of the ANON pool (dc_vm_anon_carve), freed back to it when their last block goes.
 *
 * Why: the KOS heap keeps PSHEAP_RESERVE_ANON free at psmem init for everything allocated after it (thread stacks,
 * IOP / ADXF / AICA tables, stage-load transients). The reserve has to cover the worst low point of the whole run, so
 * most of it sits unused in gameplay while the pool pages to zram. With a spill path the reserve no longer has to
 * cover the worst case: a shortfall costs pool frames only while it lasts, instead of a failed allocation. i21 cuts the
 * reserve by 256 KiB (src/platform/dc_psmem.c); "kosspill:" (after the "heaprel:" line) shows how much was spilled.
 *
 * Every caller of the KOS allocator goes through these wraps (ld --wrap: KOS, newlib's _malloc_r family via
 * koslib's newlib_malloc.o, libstdc++, port code); the real allocator is tried first, always. A spill block is told
 * apart from a KOS block by its address (arena ranges). Arenas: 64 KiB-multiple carve blocks, first fit with 16-byte
 * boundary-tag headers, coalescing on free; at most KSP_ARENAS at once. Locking: irq_disable around arena changes
 * (short walks); the carve itself runs outside it (it may compress pages), never in interrupt context. No pool yet
 * (boot), no carve slot or no room: NULL, as before.
 *
 * i24 (g62: 4.6 k / 14 k "Out of memory. Requested sbrk_base" lines in DR / night, ~100/s: the KOS heap sat at its top
 * and EVERY spilled allocation first ran the KOS allocator into a failing, printing mm_sbrk):
 *  - mm_sbrk is wrapped: an increment that would cross the KOS limit (_arch_mem_top - the 64 KiB kernel stack) fails
 *    silently (ENOMEM, counted), exactly where KOS would fail; anything else is KOS's own.
 *  - Refusal floor: the smallest size the KOS allocator refused since its last free. Requests at or above it go to
 *    the spill arenas directly (no doomed bin search + sbrk); any KOS free clears it.
 *  - A spill that finds another thread's carve running waits for it (thread context) and retries, instead of failing.
 *  - An arena that empties is kept KSP_KEEP_MS (one at a time) before it goes back, so a steady trickle of transient
 *    spills does not carve / uncarve on every allocation.
 *  - "kosspill:" status lines without a report build: on carve / uncarve (at most one per 2 s), every 4096 spills,
 *    and on every failure (first 16), with the top spilling callers (return address of the wrapped call). */
#include <stdint.h>
#include <stddef.h>
#ifdef KSP_HOST                    /* tests/mem/kosspill_host.c supplies the real allocator, carve, locking, clock */
#include <string.h>
#include <stdio.h>
void *ksp_carve(uint32_t bytes);
int ksp_uncarve(void *p);
size_t ksp_usable(void *p);
extern uint32_t ksp_host_ms;
#define KSP_UPD()     0u
#define KSP_QUIET()   (ksp_host_ms - kept_ms >= KSP_KEEP_MS)
#define KSP_LOCK()    0
#define KSP_UNLOCK(o) ((void)(o))
#define KSP_IN_IRQ()  0
#define KSP_NOW_MS()  ksp_host_ms
#define KSP_WAIT()    ((void)0)
#define KSP_SELF()    ((void *)0)
#define KSP_SAY       0          /* status lines: not in the host test */
#else
#include <string.h>
#include <stdio.h>
#include <malloc.h>
#include <arch/irq.h>
#include "dc_vmem.h"
#define ksp_carve(b)   dc_vm_anon_carve(b)
#define ksp_uncarve(p) dc_vm_anon_uncarve(p)
#define ksp_usable(p)  malloc_usable_size(p)
#define KSP_LOCK()     irq_disable()
#define KSP_UNLOCK(o)  irq_restore(o)
#define KSP_IN_IRQ()   irq_inside_int()   /* no carve (page eviction) in interrupt context */
#include <errno.h>
#include <arch/arch.h>
#include <arch/stack.h>   /* THD_KERNEL_STACK_SIZE: sbrk stops this far below _arch_mem_top */
#include <arch/timer.h>
#include <kos/thread.h>
#define KSP_NOW_MS()   ((uint32_t)timer_ms_gettime64())
#define KSP_UPD()      dc_vm_updates()
#define KSP_QUIET()    dc_vm_quiet(kept_ms, kept_u, KSP_KEEP_MS)   /* a spill in every update keeps it */
#define KSP_WAIT()     thd_sleep(1)
#define KSP_SELF()     ((void *)thd_current)
#define KSP_SAY        1
#endif
#define KSP_KEEP_MS 2000u    /* an emptied arena stays this long (one at a time) */
#define KSP_NPC     8u       /* spilling callers tracked */
#define KSP_ARENAS 6u        /* carve blocks are shared (dc_vmem NCARVE 16: overlays, ADXF, AICA, SNDF staging) */
#define KSP_MAGIC  0x4B535053u     /* 'KSPS' */
#define KSP_GRAIN  0x10000u
#define H(b, i)    (((volatile uint32_t *)(uintptr_t)(b))[i])   /* header words: 0 size|used, 1 prev size, 2 magic */
static struct { uint32_t lo, size; } ar[KSP_ARENAS];          /* size 0 = empty slot */
static volatile uint32_t nar;                                 /* arenas in use (free(): 0 = nothing to check) */
static volatile int carving;                                  /* a carve is running: no second one (re-entry) */
static struct { uint32_t spills, fails, carves, uncarves, live, peak, arenas_peak, bytes_peak, direct, waits, sbrk_fails; } ks;
static void *carver;                                         /* thread running the carve */
static volatile uint32_t ksp_floor = 0xFFFFFFFFu;            /* smallest size the KOS allocator refused since its last free */
static int kept = -1;                                         /* emptied arena kept for reuse, since kept_ms */
static uint32_t kept_ms, kept_u;
static struct { uint32_t pc, n, kib; } kpc[KSP_NPC];          /* spilling callers (space-saving top list) */

static int ksp_slot(uint32_t p) {
    for (uint32_t i = 0; i < KSP_ARENAS; i++)
        if (ar[i].size && p - ar[i].lo < ar[i].size) return (int)i;
    return -1;
}
static void ksp_init_arena(uint32_t lo, uint32_t size) {      /* one free block + the end sentinel */
    H(lo, 0) = size - 16; H(lo, 1) = 0; H(lo, 2) = KSP_MAGIC;
    uint32_t e = lo + size - 16;
    H(e, 0) = 1; H(e, 1) = size - 16; H(e, 2) = KSP_MAGIC;    /* size 0, used */
}
/* first fit in arena i for need bytes (header included) with the payload aligned to al; 0 = no room */
static uint32_t ksp_fit(int i, uint32_t need, uint32_t al) {
    uint32_t b = ar[i].lo;
    for (;;) {
        uint32_t w = H(b, 0), sz = w & ~15u;
        if (!sz) return 0;                                     /* sentinel */
        if (!(w & 1)) {
            uint32_t pay = b + 16, pad = ((pay + al - 1) & ~(al - 1)) - pay;
            while (pad && pad < 32) pad += al;                 /* a leading free block needs room for its header */
            if (pad + need <= sz) {
                if (pad) {                                     /* leading free remainder */
                    uint32_t b2 = b + pad;
                    H(b2, 0) = sz - pad; H(b2, 1) = pad; H(b2, 2) = KSP_MAGIC;
                    H(b, 0) = pad;
                    H(b2 + (sz - pad), 1) = sz - pad;
                    b = b2; sz -= pad;
                }
                if (sz - need >= 32) {                         /* trailing free remainder */
                    uint32_t t = b + need;
                    H(t, 0) = sz - need; H(t, 1) = need; H(t, 2) = KSP_MAGIC;
                    H(t + (sz - need), 1) = sz - need;
                    sz = need;
                }
                H(b, 0) = sz | 1;
                ks.live += sz;
                if (ks.live > ks.peak) ks.peak = ks.live;
                return b + 16;
            }
        }
        b += sz;
    }
}
/* frees block b of arena i; returns 1 when the arena is now one free block */
static int ksp_release(int i, uint32_t b) {
    uint32_t sz = H(b, 0) & ~15u, nx = b + sz;
    ks.live -= sz;
    if (!(H(nx, 0) & 1)) { sz += H(nx, 0) & ~15u; }           /* merge the next block */
    uint32_t pv = H(b, 1);
    if (pv && !(H(b - pv, 0) & 1)) { b -= pv; sz += pv; }     /* merge into the previous block */
    H(b, 0) = sz; H(b + sz, 1) = sz;
    return b == ar[i].lo && sz == ar[i].size - 16;
}
static void ksp_say(const char *why, uint32_t n, uint32_t pc);
static void ksp_note(uint32_t pc, uint32_t n) {               /* under the lock */
    uint32_t m = 0;
    for (uint32_t i = 0; i < KSP_NPC; i++) {
        if (kpc[i].pc == pc) { kpc[i].n++; kpc[i].kib += (n + 1023) >> 10; return; }
        if (kpc[i].n < kpc[m].n) m = i;
    }
    kpc[m].pc = pc; kpc[m].n++; kpc[m].kib = (n + 1023) >> 10;   /* space-saving: the newcomer inherits the minimum */
}
static int ksp_empty(int i) { return ar[i].size && H(ar[i].lo, 0) == ar[i].size - 16; }
static void *ksp_alloc(size_t n, size_t al, uint32_t pc) {
    if (al < 16) al = 16;
    if (n > 0x7FFF0000u || (al & (al - 1)) || al > KSP_GRAIN) return NULL;
    uint32_t need = (((uint32_t)n + 15) & ~15u) + 16, r = 0, waited = 0;
    int o, claim;
again:
    o = KSP_LOCK(); claim = 0;
    for (uint32_t i = 0; i < KSP_ARENAS && !r; i++) if (ar[i].size) r = ksp_fit((int)i, need, (uint32_t)al);
    if (r) {
        ks.spills++; ksp_note(pc, (uint32_t)n);
        if (kept >= 0 && r - ar[kept].lo < ar[kept].size) kept = -1;   /* the kept arena is in use again */
        KSP_UNLOCK(o);
        if (KSP_SAY && !(ks.spills & 4095)) ksp_say("4096 more spills", (uint32_t)n, pc);
        return (void *)(uintptr_t)r;
    }
    if (carving && carver != KSP_SELF() && !KSP_IN_IRQ() && waited < 5000) {   /* another thread's carve: wait, fit again */
        KSP_UNLOCK(o);
        if (!waited++) ks.waits++;
        KSP_WAIT();
        goto again;
    }
    void *drop = NULL;
    if (!carving && nar >= KSP_ARENAS && kept >= 0 && ksp_empty(kept) && !KSP_IN_IRQ()) {   /* slots full: the kept */
        drop = (void *)(uintptr_t)ar[kept].lo; ar[kept].size = 0; ar[kept].lo = 0; nar--; ks.uncarves++; kept = -1;   /* empty one goes */
    }
    if (!carving && nar < KSP_ARENAS && !KSP_IN_IRQ()) { carving = claim = 1; carver = KSP_SELF(); }   /* one at a time; re-entry fails */
    if (!claim) ks.fails++;
    KSP_UNLOCK(o);
    if (drop) ksp_uncarve(drop);
    if (!claim) { if (KSP_SAY) ksp_say("FAILED", (uint32_t)n, pc); return NULL; }
    uint32_t size = (need + (uint32_t)al + 32 + KSP_GRAIN - 1) & ~(KSP_GRAIN - 1);
    void *m = ksp_carve(size);
    o = KSP_LOCK();
    carving = 0; carver = 0;
    int s = -1;
    for (uint32_t i = 0; m && i < KSP_ARENAS && s < 0; i++) if (!ar[i].size) s = (int)i;
    if (s < 0) {
        ks.fails++; KSP_UNLOCK(o);
        if (m) ksp_uncarve(m);
        if (KSP_SAY) ksp_say("FAILED (no carve)", (uint32_t)n, pc);
        return NULL;
    }
    ar[s].lo = (uint32_t)(uintptr_t)m; ar[s].size = size;
    ksp_init_arena(ar[s].lo, size);
    nar++; ks.carves++;
    if (nar > ks.arenas_peak) ks.arenas_peak = nar;
    uint32_t tot = 0;
    for (uint32_t i = 0; i < KSP_ARENAS; i++) tot += ar[i].size;
    if (tot > ks.bytes_peak) ks.bytes_peak = tot;
    r = ksp_fit(s, need, (uint32_t)al);
    if (r) { ks.spills++; ksp_note(pc, (uint32_t)n); } else ks.fails++;
    KSP_UNLOCK(o);
    if (KSP_SAY) ksp_say(r ? "carved an arena" : "FAILED (fresh arena)", (uint32_t)n, pc);
    return (void *)(uintptr_t)r;
}
/* the kept arena goes back once it has been empty for KSP_KEEP_MS (lazily, from the wraps) */
static void ksp_trim(void) {
    void *gone = NULL;
    int o = KSP_LOCK();
    if (kept >= 0 && !carving && KSP_QUIET()) {
        if (ksp_empty(kept)) { gone = (void *)(uintptr_t)ar[kept].lo; ar[kept].size = 0; ar[kept].lo = 0; nar--; ks.uncarves++; }
        kept = -1;
    }
    KSP_UNLOCK(o);
    if (gone) { ksp_uncarve(gone); if (KSP_SAY) ksp_say("arena back to the pool", 0, 0); }
}
static void ksp_free(void *p) {
    uint32_t b = (uint32_t)(uintptr_t)p - 16;
    void *gone = NULL;
    int o = KSP_LOCK();
    int i = ksp_slot(b);
    if (i >= 0 && H(b, 2) == KSP_MAGIC && (H(b, 0) & 1) && ksp_release(i, b)) {   /* empty arena */
        if (kept < 0 || kept == i) { kept = i; kept_ms = KSP_NOW_MS(); kept_u = KSP_UPD(); }   /* kept a while for the next spills */
        else if (kept != i) { gone = (void *)(uintptr_t)ar[i].lo; ar[i].size = 0; ar[i].lo = 0; nar--; ks.uncarves++; }
    }
    KSP_UNLOCK(o);
    if (gone) { ksp_uncarve(gone); if (KSP_SAY) ksp_say("arena back to the pool", 0, 0); }
}
static size_t ksp_size(void *p) { return (H((uint32_t)(uintptr_t)p - 16, 0) & ~15u) - 16; }
static int ksp_owns(void *p) { return nar && ksp_slot((uint32_t)(uintptr_t)p) >= 0; }

extern void *__real_malloc(size_t n);
extern void __real_free(void *p);
extern void *__real_calloc(size_t m, size_t n);
extern void *__real_realloc(void *p, size_t n);
extern void *__real_memalign(size_t a, size_t n);
/* the KOS allocator first unless it refused this size (or less) since its last free; on a refusal the floor drops */
#define KSP_PC() ((uint32_t)(uintptr_t)__builtin_return_address(0))
enum { K_MALLOC, K_CALLOC, K_MEMALIGN };
static void *ksp_get(size_t n, size_t a, uint32_t pc, int kind) {
    void *p = NULL;
    size_t al = a < 16 ? 16 : a;
    if (kept >= 0) ksp_trim();
    if (n >= ksp_floor) {                                     /* refused before: straight to the arenas */
        if ((p = ksp_alloc(n, al, pc))) { ks.direct++; if (kind == K_CALLOC) memset(p, 0, n); return p; }
    }
    p = kind == K_MEMALIGN ? __real_memalign(a, n) : kind == K_CALLOC ? __real_calloc(1, n) : __real_malloc(n);
    if (p) return p;
    if (n < ksp_floor) ksp_floor = (uint32_t)n;
    if ((p = ksp_alloc(n, al, pc)) && kind == K_CALLOC) memset(p, 0, n);
    return p;
}
void *__wrap_malloc(size_t n) {
    return n ? ksp_get(n, 16, KSP_PC(), K_MALLOC) : __real_malloc(n);
}
void *__wrap_memalign(size_t a, size_t n) {
    return n && a <= KSP_GRAIN && !(a & (a - 1)) ? ksp_get(n, a, KSP_PC(), K_MEMALIGN) : __real_memalign(a, n);
}
void *__wrap_calloc(size_t m, size_t n) {
    if (!m || !n || n > 0x7FFF0000u / m) return __real_calloc(m, n);
    return ksp_get(m * n, 16, KSP_PC(), K_CALLOC);
}
void __wrap_free(void *p) {
    if (p && ksp_owns(p)) ksp_free(p);
    else { __real_free(p); if (p) ksp_floor = 0xFFFFFFFFu; }   /* KOS room again: try it first */
    if (kept >= 0) ksp_trim();
}
void *__wrap_realloc(void *p, size_t n) {
    if (p && ksp_owns(p)) {
        if (!n) { ksp_free(p); return NULL; }
        size_t old = ksp_size(p);
        if (n <= old) return p;                                /* spill blocks never shrink in place */
        void *q = ksp_get(n, 16, KSP_PC(), K_MALLOC);
        if (q) { memcpy(q, p, old); ksp_free(p); }
        return q;
    }
    if (!p) return n ? ksp_get(n, 16, KSP_PC(), K_MALLOC) : __real_realloc(p, n);
    void *q = n < ksp_floor ? __real_realloc(p, n) : NULL;
    if (q || !n) { if (!n) ksp_floor = 0xFFFFFFFFu; return q; }
    if (n < ksp_floor) ksp_floor = (uint32_t)n;
    size_t old = ksp_usable(p);
    if ((q = ksp_alloc(n, 16, KSP_PC()))) { memcpy(q, p, old < n ? old : n); __real_free(p); ksp_floor = 0xFFFFFFFFu; }
    return q;
}
#ifndef KSP_HOST
void dc_kosspill_report(void) {
    uint32_t tot = 0;
    for (uint32_t i = 0; i < KSP_ARENAS; i++) tot += ar[i].size;
    char b[160]; int k = 0;
    uint8_t taken[KSP_NPC] = { 0 };
    b[0] = 0;
    for (uint32_t j = 0; j < 4; j++) {                        /* top spilling callers: pc:count/KiB */
        int m = -1;
        for (uint32_t i = 0; i < KSP_NPC; i++) if (kpc[i].n && !taken[i] && (m < 0 || kpc[i].n > kpc[m].n)) m = (int)i;
        if (m < 0) break;
        taken[m] = 1;
        k += snprintf(b + k, sizeof b - (size_t)k, " %08lx:%lu/%luK", (unsigned long)kpc[m].pc, (unsigned long)kpc[m].n,
                      (unsigned long)kpc[m].kib);
    }
    printf("kosspill: %lu KiB in %lu arenas from the ANON pool (peak %lu KiB, %lu arenas); %lu allocations spilled "
           "(%lu straight past a refusal), %lu failed, %lu waited on a carve; live %lu KiB (peak %lu KiB); KOS sbrk "
           "refusals %lu; callers%s\n", (unsigned long)(tot >> 10), (unsigned long)nar,
           (unsigned long)(ks.bytes_peak >> 10), (unsigned long)ks.arenas_peak, (unsigned long)ks.spills,
           (unsigned long)ks.direct, (unsigned long)ks.fails, (unsigned long)ks.waits, (unsigned long)(ks.live >> 10),
           (unsigned long)(ks.peak >> 10), (unsigned long)ks.sbrk_fails, b);
}
/* status line from the allocation path: after the lock, never in an interrupt or inside itself; at most one per 2 s
 * except failures (the first 16 of them) */
static void ksp_say(const char *why, uint32_t n, uint32_t pc) {
    static volatile int saying;
    static uint32_t last_ms, nfail;
    int fail = why[0] == 'F';
    if (saying || KSP_IN_IRQ()) return;
    if (fail ? nfail++ >= 16 : (uint32_t)(KSP_NOW_MS() - last_ms) < 2000u) return;
    saying = 1;
    last_ms = KSP_NOW_MS();
    if (n) printf("kosspill: %s: %lu bytes from %08lx\n", why, (unsigned long)n, (unsigned long)pc);
    else printf("kosspill: %s\n", why);
    dc_kosspill_report();
    saying = 0;
}
/* mm_sbrk (KOS kernel/mm/mm.c) prints "Out of memory. Requested sbrk_base ..." on every refused increment; the
 * allocator asks again on every allocation that does not fit once the heap is at its top. Same limit, no print. */
extern void *__real_mm_sbrk(ptrdiff_t increment);
void *__wrap_mm_sbrk(ptrdiff_t increment) {
    if (increment > 0) {
        uintptr_t base = (uintptr_t)__real_mm_sbrk(0), lim = (uintptr_t)_arch_mem_top - THD_KERNEL_STACK_SIZE;
        if (base + (((uintptr_t)increment + 3u) & ~(uintptr_t)3u) >= lim) { ks.sbrk_fails++; errno = ENOMEM; return (void *)-1; }
    }
    return __real_mm_sbrk(increment);
}
#else
static void ksp_say(const char *why, uint32_t n, uint32_t pc) { (void)why; (void)n; (void)pc; }
void ksp_stats(uint32_t *v) { v[0] = ks.spills; v[1] = ks.fails; v[2] = ks.carves; v[3] = ks.uncarves; v[4] = ks.live;
                              v[5] = ks.peak; v[6] = nar; v[7] = ks.arenas_peak; v[8] = ks.direct; v[9] = kept >= 0; }
#endif
