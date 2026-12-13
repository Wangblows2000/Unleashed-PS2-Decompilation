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
 * (boot), no carve slot or no room: NULL, as before. */
#include <stdint.h>
#include <stddef.h>
#ifdef KSP_HOST                    /* tests/mem/kosspill_host.c supplies the real allocator, carve and locking */
#include <string.h>
void *ksp_carve(uint32_t bytes);
int ksp_uncarve(void *p);
size_t ksp_usable(void *p);
#define KSP_LOCK()    0
#define KSP_UNLOCK(o) ((void)(o))
#define KSP_IN_IRQ()  0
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
#endif
#define KSP_ARENAS 6u        /* carve blocks are shared (dc_vmem NCARVE 16: overlays, ADXF, AICA, SNDF staging) */
#define KSP_MAGIC  0x4B535053u     /* 'KSPS' */
#define KSP_GRAIN  0x10000u
#define H(b, i)    (((volatile uint32_t *)(uintptr_t)(b))[i])   /* header words: 0 size|used, 1 prev size, 2 magic */
static struct { uint32_t lo, size; } ar[KSP_ARENAS];          /* size 0 = empty slot */
static volatile uint32_t nar;                                 /* arenas in use (free(): 0 = nothing to check) */
static volatile int carving;                                  /* a carve is running: no second one (re-entry) */
static struct { uint32_t spills, fails, carves, uncarves, live, peak, arenas_peak, bytes_peak; } ks;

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
static void *ksp_alloc(size_t n, size_t al) {
    if (al < 16) al = 16;
    if (n > 0x7FFF0000u || (al & (al - 1)) || al > KSP_GRAIN) return NULL;
    uint32_t need = (((uint32_t)n + 15) & ~15u) + 16, r = 0;
    int o = KSP_LOCK(), claim = 0;
    ks.spills++;
    for (uint32_t i = 0; i < KSP_ARENAS && !r; i++) if (ar[i].size) r = ksp_fit((int)i, need, (uint32_t)al);
    if (!r && !carving && nar < KSP_ARENAS && !KSP_IN_IRQ()) carving = claim = 1;   /* one carve at a time (also blocks re-entry) */
    if (!r && !claim) ks.fails++;
    KSP_UNLOCK(o);
    if (r || !claim) return (void *)(uintptr_t)r;
    uint32_t size = (need + (uint32_t)al + 32 + KSP_GRAIN - 1) & ~(KSP_GRAIN - 1);
    void *m = ksp_carve(size);
    o = KSP_LOCK();
    carving = 0;
    int s = -1;
    for (uint32_t i = 0; m && i < KSP_ARENAS && s < 0; i++) if (!ar[i].size) s = (int)i;
    if (s < 0) { ks.fails++; KSP_UNLOCK(o); if (m) ksp_uncarve(m); return NULL; }
    ar[s].lo = (uint32_t)(uintptr_t)m; ar[s].size = size;
    ksp_init_arena(ar[s].lo, size);
    nar++; ks.carves++;
    if (nar > ks.arenas_peak) ks.arenas_peak = nar;
    uint32_t tot = 0;
    for (uint32_t i = 0; i < KSP_ARENAS; i++) tot += ar[i].size;
    if (tot > ks.bytes_peak) ks.bytes_peak = tot;
    r = ksp_fit(s, need, (uint32_t)al);
    KSP_UNLOCK(o);
    return (void *)(uintptr_t)r;
}
static void ksp_free(void *p) {
    uint32_t b = (uint32_t)(uintptr_t)p - 16;
    void *gone = NULL;
    int o = KSP_LOCK();
    int i = ksp_slot(b);
    if (i >= 0 && H(b, 2) == KSP_MAGIC && (H(b, 0) & 1) && ksp_release(i, b)) {   /* empty arena: back to the pool */
        gone = (void *)(uintptr_t)ar[i].lo; ar[i].size = 0; ar[i].lo = 0; nar--; ks.uncarves++;
    }
    KSP_UNLOCK(o);
    if (gone) ksp_uncarve(gone);
}
static size_t ksp_size(void *p) { return (H((uint32_t)(uintptr_t)p - 16, 0) & ~15u) - 16; }
static int ksp_owns(void *p) { return nar && ksp_slot((uint32_t)(uintptr_t)p) >= 0; }

extern void *__real_malloc(size_t n);
extern void __real_free(void *p);
extern void *__real_calloc(size_t m, size_t n);
extern void *__real_realloc(void *p, size_t n);
extern void *__real_memalign(size_t a, size_t n);
void *__wrap_malloc(size_t n) {
    void *p = __real_malloc(n);
    return p || !n ? p : ksp_alloc(n, 16);
}
void *__wrap_memalign(size_t a, size_t n) {
    void *p = __real_memalign(a, n);
    return p || !n ? p : ksp_alloc(n, a);
}
void *__wrap_calloc(size_t m, size_t n) {
    void *p = __real_calloc(m, n);
    if (p || !m || !n || n > 0x7FFF0000u / m) return p;
    if ((p = ksp_alloc(m * n, 16))) memset(p, 0, m * n);
    return p;
}
void __wrap_free(void *p) {
    if (p && ksp_owns(p)) ksp_free(p);
    else __real_free(p);
}
void *__wrap_realloc(void *p, size_t n) {
    if (p && ksp_owns(p)) {
        if (!n) { ksp_free(p); return NULL; }
        size_t old = ksp_size(p);
        if (n <= old) return p;                                /* spill blocks never shrink in place */
        void *q = __wrap_malloc(n);
        if (q) { memcpy(q, p, old); ksp_free(p); }
        return q;
    }
    void *q = __real_realloc(p, n);
    if (q || !n) return q;
    if (!p) return ksp_alloc(n, 16);
    size_t old = ksp_usable(p);
    if ((q = ksp_alloc(n, 16))) { memcpy(q, p, old < n ? old : n); __real_free(p); }
    return q;
}
#ifndef KSP_HOST
void dc_kosspill_report(void) {
    uint32_t tot = 0;
    for (uint32_t i = 0; i < KSP_ARENAS; i++) tot += ar[i].size;
    printf("kosspill: %lu KiB in %lu arenas from the ANON pool (peak %lu KiB, %lu arenas); %lu allocations spilled, %lu "
           "failed; live %lu KiB (peak %lu KiB)\n", (unsigned long)(tot >> 10), (unsigned long)nar,
           (unsigned long)(ks.bytes_peak >> 10), (unsigned long)ks.arenas_peak, (unsigned long)ks.spills,
           (unsigned long)ks.fails, (unsigned long)(ks.live >> 10), (unsigned long)(ks.peak >> 10));
}
#else
void ksp_stats(uint32_t *v) { v[0] = ks.spills; v[1] = ks.fails; v[2] = ks.carves; v[3] = ks.uncarves; v[4] = ks.live;
                              v[5] = ks.peak; v[6] = nar; v[7] = ks.arenas_peak; }
#endif
