/* Host test of src/mem/dc_kosspill.c (KOS heap spill into the ANON pool). The "real" KOS allocator is glibc malloc
 * under a byte budget (brk only: 32-bit addresses like the DC), the pool is a fixed mapping carved in 64 KiB frames
 * with NCARVE-like slots and a frame limit. Random malloc / memalign / calloc / realloc / free through the wraps;
 * every live block carries a pattern that is checked on free, on realloc (the kept prefix) and in full sweeps; spill
 * blocks are checked for alignment and overlap; a carve block is poisoned when it goes back. At the end everything is
 * freed: no arena, no carve and no live spill byte may remain. i24: a clock (1 ms per op) drives the kept-arena
 * release; the refusal floor sends requests straight to the arenas (counted), the end advances the clock so the kept
 * arena goes back too.   make -C tests/mem kosspill_host */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <sys/mman.h>
#define KSP_HOST
/* ---- the "real" allocator: glibc under a budget; size and raw pointer kept in front of the block ---- */
static size_t budget = 768u << 10, inuse;
static void *ra(size_t n, size_t a) {
    if (a < 16) a = 16;
    if (inuse + n > budget) return NULL;
    char *raw = malloc(n + a + 32);
    if (!raw) return NULL;
    uintptr_t p = ((uintptr_t)raw + 32 + a - 1) & ~(uintptr_t)(a - 1);
    ((size_t *)p)[-1] = n; ((void **)p)[-2] = raw;
    inuse += n;
    return (void *)p;
}
size_t ksp_usable(void *p) { return ((size_t *)p)[-1]; }
void *__real_malloc(size_t n) { return ra(n, 16); }
void *__real_memalign(size_t a, size_t n) { return ra(n, a); }
void *__real_calloc(size_t m, size_t n) { void *p = ra(m * n, 16); if (p) memset(p, 0, m * n); return p; }
void __real_free(void *p) { if (!p) return; inuse -= ((size_t *)p)[-1]; free(((void **)p)[-2]); }
void *__real_realloc(void *p, size_t n) {
    if (!p) return ra(n, 16);
    if (!n) { __real_free(p); return NULL; }
    void *q = ra(n, 16);
    if (!q) return NULL;   /* the original stays */
    size_t o = ksp_usable(p); memcpy(q, p, o < n ? o : n); __real_free(p);
    return q;
}
/* ---- the pool: 64 KiB frames at 0x30000000, at most 16 carve blocks, FRAMES frames ---- */
#define POOL 0x30000000u
#define FRAMES 24
static uint8_t fused[FRAMES];
static struct { uint32_t f, n; } cvb[16];
static int ncv, carves_live;
void *ksp_carve(uint32_t bytes) {
    uint32_t n = (bytes + 0xFFFF) >> 16;
    if (ncv >= 16) return NULL;
    for (uint32_t f = 0; f + n <= FRAMES; f++) {
        uint32_t k = 0;
        while (k < n && !fused[f + k]) k++;
        if (k < n) continue;
        for (k = 0; k < n; k++) fused[f + k] = 1;
        for (int i = 0; i < 16; i++) if (!cvb[i].n) { cvb[i].f = f; cvb[i].n = n; break; }
        ncv++; carves_live++;
        return (void *)(uintptr_t)(POOL + (f << 16));
    }
    return NULL;
}
int ksp_uncarve(void *p) {
    uint32_t f = ((uint32_t)(uintptr_t)p - POOL) >> 16;
    for (int i = 0; i < 16; i++) if (cvb[i].n && cvb[i].f == f) {
        memset(p, 0xDD, cvb[i].n << 16);
        for (uint32_t k = 0; k < cvb[i].n; k++) fused[f + k] = 0;
        cvb[i].n = 0; ncv--; carves_live--;
        return 1;
    }
    printf("FAIL: uncarve of %p, not a carve block\n", p); exit(1);
}
uint32_t ksp_host_ms;
#include "../../src/mem/dc_kosspill.c"
void ksp_stats(uint32_t *v);

static uint32_t rs = 777;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
#define NL 600
static struct { uint8_t *p; size_t n, al; uint32_t seed; int zero; } L[NL];
static long fails;
static void fill(int i) { for (size_t k = 0; k < L[i].n; k++) L[i].p[k] = (uint8_t)(L[i].seed + k * 131); }
static int check(int i, size_t upto) {
    for (size_t k = 0; k < upto; k++) if (L[i].p[k] != (uint8_t)(L[i].seed + k * 131)) return 0;
    return 1;
}
static int spilled(void *p) { return (uintptr_t)p >= POOL && (uintptr_t)p < POOL + (FRAMES << 16); }
int main(void) {
    mallopt(M_MMAP_MAX, 0);   /* brk only: 32-bit addresses */
    if (mmap((void *)(uintptr_t)POOL, FRAMES << 16, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0)
        != (void *)(uintptr_t)POOL) return 2;
    long ops = 0, nsp = 0, nnull = 0;
    for (long it = 0; it < 2000000; it++) {
        int i = rnd() % NL;
        ksp_host_ms++;
        if (it % 200000 == 100000) budget = budget == (768u << 10) ? (256u << 10) : (768u << 10);   /* pressure swings */
        if (L[i].p) {
            uint32_t r = rnd() % 4;
            if (!check(i, L[i].n) && fails++ < 10) printf("FAIL it %ld: block %d (%zu B, %s) corrupted\n", it, i, L[i].n,
                                                          spilled(L[i].p) ? "spill" : "kos");
            if (r == 0) {                                     /* realloc: keep the prefix */
                size_t n2 = rnd() % 3 ? 1 + rnd() % 3000 : 1 + rnd() % 90000;
                uint8_t *q = __wrap_realloc(L[i].p, n2);
                ops++;
                if (!q) { nnull++; continue; }               /* the original stays valid */
                L[i].p = q;
                size_t keep = L[i].n < n2 ? L[i].n : n2;
                if (!check(i, keep) && fails++ < 10) printf("FAIL it %ld: realloc lost the prefix\n", it);
                L[i].n = n2; L[i].al = 16; fill(i);
            } else {
                __wrap_free(L[i].p); ops++; L[i].p = NULL;
            }
            continue;
        }
        uint32_t r = rnd() % 10;
        size_t n = rnd() % 4 ? 1 + rnd() % 2048 : 1 + rnd() % 70000, al = 16;
        void *p;
        if (r < 6) p = __wrap_malloc(n);
        else if (r < 8) { al = (size_t)16 << (rnd() % 9); p = __wrap_memalign(al, n); }   /* 16 .. 4096 */
        else if (r < 9) { p = __wrap_calloc(1 + n % 7, (n + 6) / 7); if (p) { n = (1 + n % 7) * ((n + 6) / 7); L[i].zero = 1; } }
        else p = __wrap_realloc(NULL, n);
        ops++;
        if (!p) { nnull++; continue; }
        if (((uintptr_t)p & (al - 1)) && fails++ < 10) printf("FAIL it %ld: %p not aligned to %zu\n", it, p, al);
        if (L[i].zero) {
            size_t k = 0;
            while (k < n && !((uint8_t *)p)[k]) k++;
            if (k < n && fails++ < 10) printf("FAIL it %ld: calloc byte %zu of %zu not zero (%s)\n", it, k, n, spilled(p) ? "spill" : "kos");
            L[i].zero = 0;
        }
        nsp += spilled(p);
        L[i].p = p; L[i].n = n; L[i].al = al; L[i].seed = rnd(); fill(i);
        if (it % 50000 == 0) {                               /* sweep: every block intact, spill blocks disjoint */
            for (int a = 0; a < NL; a++) if (L[a].p && !check(a, L[a].n) && fails++ < 10) printf("FAIL sweep block %d\n", a);
            for (int a = 0; a < NL; a++) for (int b = a + 1; b < NL; b++)
                if (L[a].p && L[b].p && spilled(L[a].p) && spilled(L[b].p) && L[a].p < L[b].p + L[b].n && L[b].p < L[a].p + L[a].n
                    && fails++ < 10) printf("FAIL overlap %d %d\n", a, b);
        }
    }
    for (int i = 0; i < NL; i++) if (L[i].p) {
        if (!check(i, L[i].n) && fails++ < 10) printf("FAIL final block %d\n", i);
        __wrap_free(L[i].p); L[i].p = NULL;
    }
    uint32_t v[10]; ksp_stats(v);
    if (v[6] != (uint32_t)v[9] && fails++ < 10) printf("FAIL end: %u arenas with everything freed, kept %u\n", v[6], v[9]);
    ksp_host_ms += 10000; __wrap_free(NULL);                 /* the kept arena's time is up */
    ksp_stats(v);
    if ((v[6] || v[4] || v[9] || carves_live) && fails++ < 10) printf("FAIL end: %u arenas, %u live bytes, %d carves left\n", v[6], v[4], carves_live);
    if (!v[8] && fails++ < 10) printf("FAIL: the refusal floor never sent a request straight to the arenas\n");
    printf("kosspill_host: %ld ops, %ld blocks spilled, %ld NULL (pool and KOS full); spills %u (%u past a refusal, failed %u), "
           "carves %u, uncarves %u, live peak %u KiB, arenas peak %u; %s (%ld failures)\n", ops, nsp, nnull, v[0], v[8], v[1],
           v[2], v[3], v[5] >> 10, v[7], fails ? "FAIL" : "PASS", fails);
    return fails != 0;
}
