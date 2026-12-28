/* Game heap allocator: a native shadow of the block heaps' free lists (docs/MEMORY_HEAPS.md section 2).
 *
 * The game's best-fit search (func_000D5BE0, heap 10: func_000D59A0) walks the free list through the block headers:
 * up to 8 blocks, then first fit over the rest. Every header it reads lies in a different, often cold, heap page, so a
 * search costs ANON restores for pages whose only use is a 64-byte header (g55 DR: page 0x00df, 29 of 29 restores in
 * D5BE0+0x1e; D5BE0 is 7.6% / 10.6% of the hot-page faults in DR / night). The frees (func_000D57A0, heap 10:
 * func_000D56E0) read the used bit of the physical neighbours, the previous one possibly far below.
 *
 * Here those four functions run natively against a shadow of each heap's free list: {address, size} per free block in
 * the in-heap list order, plus an address hash. The search and the neighbour checks read only the shadow. Every heap
 * word the originals write is still written with the same value (headers, list links, descriptor head and count), in
 * the same final state; only the reads move. Same block chosen, same bytes, same return values (host proof:
 * tests/mem/heapshadow_host, original decomp units against these functions on the same images).
 *
 * Sync: a heap's shadow is built from its in-heap list on first use (one walk) and dropped when the heap is laid out
 * again (func_000D5E20 / D5F50 wraps, func_000D61D0 via dc_heapshadow_reset). Each call first checks the descriptor's
 * list head, block count, base and size against the shadow's: a change made behind its back (the original free of a
 * stale block of an old layout, src/mem/dc_heaprel.c; an unwrapped caller) drops and rebuilds it. Bounded: HS_N blocks over all heaps; a heap whose list
 * does not fit, or any inconsistency, runs the original functions until its next layout.
 * Single-threaded like the originals (game code, EE token holder); never called from IRQ context. */
#include <stdint.h>
#ifdef HS_HOST                                                /* tests/mem/heapshadow_host (freestanding i386) */
void *memset(void *, int, unsigned);
#else
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif
#define DESC   0x00877280u /* 12 x 0x30 heap descriptors: +0xC block count, +0x14 free-list head */
#define NHEAP  12
#ifndef HS_N
#define HS_N   1024u       /* free blocks shadowed over all heaps (12 B each; g55 trace peak 357); host test: also 48 */
#endif
#define HS_HB  11          /* address hash: 2048 slots (<= 50% load); 16 KiB of KOS heap in all */
#define RD(a)    (*(volatile uint32_t *)(uintptr_t)(a))
#define WR(a, v) (*(volatile uint32_t *)(uintptr_t)(a) = (v))

typedef struct { uint32_t a, sz; uint16_t pv, nx; } hs_node;   /* pv / nx: node index + 1 in list order, 0 = none */
static hs_node *nd;
static uint16_t *ht;                                          /* node index + 1, linear probing */
static uint16_t nfree;                                        /* free nodes, linked through nx */
static int hs_init_done = 0, hs_on = 1;
static struct { uint32_t hd, cnt, base, size, n; uint16_t head; uint8_t st; } hp[NHEAP];   /* st 0 none, 1 valid, 2 original only */
static struct { uint32_t allocs, frees, builds, resyncs, full, bad, orig, nodes, peak, walk; } hs;

static inline uint32_t hslot(uint32_t a) { return ((a >> 5) * 2654435761u) >> (32 - HS_HB); }
static int hs_init(void) {
    if (hs_init_done) return hs_on;
    hs_init_done = 1;
#ifdef HS_HOST
    static hs_node nd_s[HS_N]; static uint16_t ht_s[1u << HS_HB];
    nd = nd_s; ht = ht_s;
#else
    nd = malloc(HS_N * sizeof *nd); ht = calloc(1u << HS_HB, sizeof *ht);
    if (!nd || !ht) { free(nd); free(ht); nd = 0; ht = 0; hs_on = 0; printf("heapshadow: no memory, original walks\n"); return 0; }
#endif
    memset(ht, 0, (1u << HS_HB) * sizeof *ht);
    for (uint32_t k = 0; k < HS_N; k++) nd[k].nx = k + 1 < HS_N ? (uint16_t)(k + 2) : 0;
    nfree = 1;
    return 1;
}
static uint16_t hs_find(uint32_t a) {
    for (uint32_t s = hslot(a);; s = (s + 1) & ((1u << HS_HB) - 1)) {
        uint16_t k = ht[s];
        if (!k) return 0;
        if (nd[k - 1].a == a) return k;
    }
}
static void hs_hput(uint16_t k) {
    uint32_t s = hslot(nd[k - 1].a);
    while (ht[s]) s = (s + 1) & ((1u << HS_HB) - 1);
    ht[s] = k;
}
static void hs_hdel(uint32_t a) {                             /* backward-shift deletion */
    uint32_t m = (1u << HS_HB) - 1, i = hslot(a);
    while (ht[i] && nd[ht[i] - 1].a != a) i = (i + 1) & m;
    if (!ht[i]) return;
    ht[i] = 0;
    for (uint32_t j = i;;) {
        j = (j + 1) & m;
        if (!ht[j]) return;
        uint32_t h = hslot(nd[ht[j] - 1].a);
        if (((j - h) & m) >= ((j - i) & m)) { ht[i] = ht[j]; ht[j] = 0; i = j; }
    }
}
static uint16_t hs_take(int i, uint32_t a, uint32_t sz) {    /* caller checked nfree */
    uint16_t k = nfree;
    nfree = nd[k - 1].nx;
    nd[k - 1].a = a; nd[k - 1].sz = sz; nd[k - 1].pv = nd[k - 1].nx = 0;
    hs_hput(k);
    if (++hs.nodes > hs.peak) hs.peak = hs.nodes;
    hp[i].n++;
    return k;
}
static void hs_give(int i, uint16_t k) {
    hs_hdel(nd[k - 1].a);
    nd[k - 1].nx = nfree; nfree = k;
    hs.nodes--; hp[i].n--;
}
static void hs_unlink(int i, uint16_t k) {
    uint16_t p = nd[k - 1].pv, x = nd[k - 1].nx;
    if (p) nd[p - 1].nx = x; else hp[i].head = x;
    if (x) nd[x - 1].pv = p;
}
static void hs_drop(int i, uint8_t st) {
    uint16_t k = hp[i].head;
    while (k) { uint16_t x = nd[k - 1].nx; hs_give(i, k); k = x; }
    hp[i].head = 0; hp[i].st = st;
}
static void hs_sync(int i, uint32_t d) { hp[i].hd = RD(d + 0x14); hp[i].cnt = RD(d + 0xC); hp[i].base = RD(d); hp[i].size = RD(d + 4); }
static int hs_build(int i, uint32_t d) {
    uint16_t last = 0;
    for (uint32_t a = RD(d + 0x14); a; a = RD(a + 0xC)) {
        if (!nfree || hs_find(a)) { hs.full += !nfree; hs.bad += !!nfree; hs_drop(i, 2); return 0; }   /* full / cycle */
        uint16_t k = hs_take(i, a, RD(a + 0x10) >> 1);
        nd[k - 1].pv = last;
        if (last) nd[last - 1].nx = k; else hp[i].head = k;
        last = k;
    }
    hp[i].st = 1; hs.builds++;
    hs_sync(i, d);
    return 1;
}
static int hidx(uint32_t d) {
    return d >= DESC && d < DESC + NHEAP * 0x30u && !((d - DESC) % 0x30u) ? (int)((d - DESC) / 0x30u) : -1;
}
static int hs_ready(int i, uint32_t d) {
    if (i < 0 || !hs_init()) return 0;
    if (hp[i].st == 1) {
        if (RD(d + 0x14) == hp[i].hd && RD(d + 0xC) == hp[i].cnt && RD(d) == hp[i].base && RD(d + 4) == hp[i].size) return 1;
        hs_drop(i, 0); hs.resyncs++;                         /* changed behind the shadow: rebuild */
    }
    return hp[i].st == 2 ? 0 : hs_build(i, d);
}
/* D5860 / D5900 (h, a, b): physical successor b (free, node B) joins a (node A) */
static void hs_merge(int i, uint32_t o, uint32_t a, uint16_t A, uint32_t b, uint16_t B) {
    uint16_t bp = nd[B - 1].pv, bn = nd[B - 1].nx;
    uint32_t bpa = bp ? nd[bp - 1].a : 0, bna = bn ? nd[bn - 1].a : 0, bx, s;
    if (hp[i].head == B) WR(o + 0x14, bna);
    if (bpa) WR(bpa + 0xC, bna);
    if (bna) WR(bna + 8, bpa);
    bx = RD(b + 4);
    if (bx) WR(bx, a);
    WR(a + 4, bx);
    s = (nd[A - 1].sz + nd[B - 1].sz) & 0x7FFFFFFFu;
    WR(a + 0x10, s << 1 | (RD(a + 0x10) & 1));
    nd[A - 1].sz = s;
    hs_unlink(i, B); hs_give(i, B);
}

/* D5BE0 (H 0x40, owner +0x3C) / D59A0 (H 0x20, owner +0x1C) */
static uint32_t hs_alloc(uint32_t d, uint32_t n, uint32_t H, uint32_t OW, uint32_t (*real)(uint32_t, uint32_t)) {
    int i = hidx(d);
    if (!hs_ready(i, d)) { hs.orig++; return real(d, n); }
    uint32_t sz = (n + 2 * H - 1) & ~(H - 1), k;
    uint16_t b = hp[i].head, best = 0;
    for (k = 0; b && k < 8; k++) {                           /* best fit over the first 8 */
        uint32_t s = nd[b - 1].sz;
        hs.walk++;
        if (s >= sz && (!best || s < nd[best - 1].sz)) { best = b; if (s == sz) break; }
        b = nd[b - 1].nx;
    }
    if (!best) for (; b; b = nd[b - 1].nx) { hs.walk++; if (nd[b - 1].sz >= sz) { best = b; break; } }   /* first fit after */
    if (!best) return 0;
    uint32_t B = nd[best - 1].a, bsz = nd[best - 1].sz;
    uint16_t fp = nd[best - 1].pv, fn = nd[best - 1].nx;
    uint32_t fpa = fp ? nd[fp - 1].a : 0, fna = fn ? nd[fn - 1].a : 0;
    if (bsz <= sz + H) {                                     /* whole block */
        if (hp[i].head == best) WR(d + 0x14, fna);
        if (fpa) WR(fpa + 0xC, fna);
        if (fna) WR(fna + 8, fpa);
        hs_unlink(i, best); hs_give(i, best);
    } else {                                                 /* split: the rest takes the block's list place */
        uint32_t nb = B + sz, nx = RD(B + 4);
        WR(nb + OW, d);
        WR(nb + 0x10, (bsz - sz) << 1);
        WR(nb + 0x14, 0); WR(nb + 0x18, 0);
        WR(nb, B);
        WR(nb + 4, nx);
        if (nx) WR(nx, nb);
        WR(B + 4, nb);
        WR(B + 0x10, sz << 1 | (RD(B + 0x10) & 1));
        WR(nb + 8, fpa); WR(nb + 0xC, fna);
        if (hp[i].head == best) WR(d + 0x14, nb);
        if (fpa) WR(fpa + 0xC, nb);
        if (fna) WR(fna + 8, nb);
        hs_hdel(B);
        nd[best - 1].a = nb; nd[best - 1].sz = bsz - sz;
        hs_hput(best);
    }
    WR(B + 0x10, RD(B + 0x10) | 1);
    WR(B + 8, 0); WR(B + 0xC, 0);
    WR(d + 0xC, RD(d + 0xC) + 1);
    hs_sync(i, d); hs.allocs++;
    return B + H;
}

/* D57A0 (H 0x40, owner +0x3C) / D56E0 (H 0x20, owner +0x1C) for block p. 1 = freed here, *m / *msz = the free block it
 * ended in (after merges); 0 = not handled: the caller runs the original free. */
int dc_heapshadow_free(uint32_t p, uint32_t H, uint32_t OW, uint32_t *m, uint32_t *msz) {
    uint32_t n = p - H, o = RD(n + OW);
    int i = hidx(o);
    if (!hs_ready(i, o)) { hs.orig++; return 0; }
    uint32_t nx = RD(n + 4), pv = RD(n), w = RD(n + 0x10);
    uint16_t Bn = nx ? hs_find(nx) : 0, Pv = pv ? hs_find(pv) : 0;
    /* checks before any write: a node to push, n not already free, found neighbours really free (their pages are
     * written by the merge anyway) */
    if (!nfree || hs_find(n) || (Bn && (RD(nx + 0x10) & 1)) || (Pv && (RD(pv + 0x10) & 1))) {
        hs.full += !nfree; hs.bad += !!nfree;
        hs_drop(i, nfree ? 0 : 2); hs.orig++;
        return 0;
    }
    uint16_t h0 = hp[i].head, N;
    uint32_t head = h0 ? nd[h0 - 1].a : 0;
    WR(n + 0x10, w & ~1u);                                   /* push n at the list head */
    WR(n + 8, 0);
    WR(n + 0xC, head);
    if (head) WR(head + 8, n);
    WR(o + 0x14, n);
    N = hs_take(i, n, w >> 1);
    nd[N - 1].nx = h0;
    if (h0) nd[h0 - 1].pv = N;
    hp[i].head = N;
    if (Bn) hs_merge(i, o, n, N, nx, Bn);                    /* free successor joins n */
    if (Pv) hs_merge(i, o, pv, Pv, n, N);                    /* n joins its free predecessor */
    WR(o + 0xC, RD(o + 0xC) - 1);
    hs_sync(i, o); hs.frees++;
    if (m) { *m = Pv ? pv : n; *msz = nd[(Pv ? Pv : N) - 1].sz; }
    return 1;
}
void dc_heapshadow_reset(void) {                             /* every heap laid out again (func_000D61D0) */
    if (!hs_init_done || !hs_on) return;
    for (int i = 0; i < NHEAP; i++) hs_drop(i, 0);
}
#ifdef HS_HOST
void hs_stats(uint32_t *v) {
    v[0] = hs.allocs; v[1] = hs.frees; v[2] = hs.builds; v[3] = hs.resyncs; v[4] = hs.full; v[5] = hs.bad; v[6] = hs.orig;
    v[7] = hs.nodes; v[8] = hs.peak; v[9] = hs.walk;
}
#endif
void dc_heapshadow_report(void) {
#ifndef HS_HOST
    uint32_t n = 0;
    for (int i = 0; i < NHEAP; i++) n += hp[i].st == 2;
    printf("heapshadow: %s; %lu allocs + %lu frees native (%lu header reads moved), %lu original (%lu heaps original-only);"
           " %lu builds, %lu resyncs, %lu full, %lu inconsistent; blocks %lu (peak %lu of %u)\n", hs_on ? "on" : "off",
           (unsigned long)hs.allocs, (unsigned long)hs.frees, (unsigned long)hs.walk, (unsigned long)hs.orig, (unsigned long)n, (unsigned long)hs.builds,
           (unsigned long)hs.resyncs, (unsigned long)hs.full, (unsigned long)hs.bad, (unsigned long)hs.nodes,
           (unsigned long)hs.peak, HS_N);
#endif
}

extern uint32_t __real_func_000D5BE0(uint32_t d, uint32_t n);
extern uint32_t __real_func_000D59A0(uint32_t d, uint32_t n);
extern void __real_func_000D5E20(uint32_t t, uint32_t base, uint32_t size);
extern void __real_func_000D5F50(uint32_t t, uint32_t base, uint32_t size);
uint32_t __wrap_func_000D5BE0(uint32_t d, uint32_t n) { return hs_alloc(d, n, 0x40u, 0x3Cu, __real_func_000D5BE0); }
uint32_t __wrap_func_000D59A0(uint32_t d, uint32_t n) { return hs_alloc(d, n, 0x20u, 0x1Cu, __real_func_000D59A0); }
extern void dc_csdarena_relaid(uint32_t t) __attribute__((weak));   /* src/mem/dc_csdarena.c: TEMP's lifetime */
static void hs_relaid(uint32_t t) {
    int i = hidx(t);
    if (i >= 0 && hs_init_done && hs_on) hs_drop(i, 0);
    if (dc_csdarena_relaid) dc_csdarena_relaid(t);
}
extern void dc_csdmemo_freed(uint32_t lo, uint32_t hi) __attribute__((weak));   /* src/mem/dc_csdmemo.c */
extern void dc_heaprel_empty(uint32_t t);   /* src/mem/dc_heaprel.c: the file being read may live in this heap */
void __wrap_func_000D5E20(uint32_t t, uint32_t base, uint32_t size) {
    dc_heaprel_empty(t);
    if (dc_csdmemo_freed) dc_csdmemo_freed(base, base + size);   /* heap (re)initialised: its blocks are gone */
    __real_func_000D5E20(t, base, size); hs_relaid(t);
}
void __wrap_func_000D5F50(uint32_t t, uint32_t base, uint32_t size) {
    dc_heaprel_empty(t);
    if (dc_csdmemo_freed) dc_csdmemo_freed(base, base + size);
    __real_func_000D5F50(t, base, size); hs_relaid(t);
}
