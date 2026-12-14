/* Host test of the mips_resolve memo (src/platform/dc_resolve_memo.h; tests/asm_c/test_resolve_memo.sh builds it
 * against a given copy of the header and the real linked game: build/game/fnptr.c + the ELF's symbol table).
 * Reference = a model of mips_resolve's slow path with the same answer classes: a PS2 entry -> its SH-4 function
 * (binary search of game_funcs), an SH-4 entry -> itself, an SH-4 non-entry -> itself or the bad-call stub (the real
 * code reads the halfword before it; modelled by a fixed hash), outside both -> stub, a PS2 address not linked ->
 * NOT_LINKED (the real code exits). The memo wrapper is mips_resolve's (store only successful answers).
 * Queries: every fnptr word in PS2 and SH-4 form (fill, then hit), then random mixes of fnptr words, game functions,
 * random bad / non-entry / unlinked addresses and 0. Every answer must equal the reference.
 * Collision stress: groups of 3-5 addresses of one memo set (fnptr words and game functions), cycled and mixed, so
 * entries are stored, moved to way 1, dropped and found again in either way.
 * -DMUTANT=1: the lookup ignores the key; =2 (2-way): a way-1 hit returns way 0's function; =3 (2-way): the move to
 * way 1 stores the new function under the moved key. Each must FAIL (the test can see a wrong hit). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define RMEMO_LOCK()   do {} while (0)
#define RMEMO_UNLOCK() do {} while (0)
#include RMEMO_HDR
#ifndef RMEMO_SETS   /* direct-mapped header (before P3): one way per set */
#define RMEMO_SETS RMEMO_N
#define RMEMO_WAYS 1
#else
#define RMEMO_WAYS 2
#endif
#if MUTANT == 1   /* lookup ignores the key: accepts any filled way-0 slot */
#define dc_rmemo_get mutant_get
static void *mutant_get(uint32_t a) { dc_rmemo_t *e = &dc_rmemo[RMEMO_WAYS * dc_rmemo_hash(a)]; return e->key ? e->fn : 0; }
#elif MUTANT == 2   /* way-1 hit returns way 0's function */
#define dc_rmemo_get mutant_get
static void *mutant_get(uint32_t a) {
    dc_rmemo_t *e = &dc_rmemo[2 * dc_rmemo_hash(a)];
    if (e[0].key == a) return e[0].fn;
    return e[1].key == a ? e[0].fn : 0;
}
#elif MUTANT == 3   /* the move to way 1 stores the new function under the moved key */
#define dc_rmemo_put mutant_put
static void mutant_put(uint32_t a, void *f) {
    dc_rmemo_t *e = &dc_rmemo[2 * dc_rmemo_hash(a)];
    uint32_t k = e[0].key;
    if (k && k != a) { e[1].key = 0; e[1].fn = f; e[1].key = k; }
    e[0].key = 0; e[0].fn = f; e[0].key = a;
}
#endif
dc_rmemo_t dc_rmemo[RMEMO_N];

typedef struct { uint32_t ps2, sh4; } fn_t;
static fn_t *fns; static unsigned nfn;        /* sorted by ps2 */
static uint32_t *ent; static unsigned nent;   /* SH-4 entries, sorted */
static uint32_t *fp; static unsigned nfp;     /* fnptr words (PS2 addresses) */
static uint32_t text_lo = ~0u, text_hi;
static char BAD_[1], NOTLINKED_[1];
#define BAD ((void *)BAD_)
#define NOTLINKED ((void *)NOTLINKED_)

static int cmp_fn(const void *a, const void *b) { uint32_t x = ((const fn_t *)a)->ps2, y = ((const fn_t *)b)->ps2; return x < y ? -1 : x > y; }
static int cmp_u(const void *a, const void *b) { uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b; return x < y ? -1 : x > y; }
static void *ref(uint32_t a) {
    if (a == 0) return BAD;
    if (a >= text_lo && a < text_hi) {
        unsigned lo = 0, hi = nent;
        while (lo < hi) { unsigned m = (lo + hi) / 2; if (ent[m] < a) lo = m + 1; else hi = m; }
        if (lo < nent && ent[lo] == a) return (void *)(uintptr_t)a;
        return ((a * 2654435761u) >> 31) ? BAD : (void *)(uintptr_t)a;   /* "return address" shape or a callback */
    }
    if (a < 0x000D0000u || a >= 0x008CEA00u) return BAD;
    unsigned lo = 0, hi = nfn;
    while (lo < hi) { unsigned m = (lo + hi) / 2; if (fns[m].ps2 < a) lo = m + 1; else hi = m; }
    return lo < nfn && fns[lo].ps2 == a ? (void *)(uintptr_t)fns[lo].sh4 : NOTLINKED;
}
static unsigned long hits, stores;
static void *resolve(uint32_t a) {   /* = mips_resolve */
    void *f;
    if (a && (f = dc_rmemo_get(a))) { hits++; return f; }
    f = ref(a);
    if (a && f && f != BAD && f != NOTLINKED) { dc_rmemo_put(a, f); stores++; }
    return f;
}
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }

int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "r"); if (!f) { perror(argv[1]); return 2; }
    char t[8]; uint32_t x, y;
    fns = malloc(40000 * sizeof *fns); ent = malloc(40000 * 4); fp = malloc(80000 * 4);
    while (fscanf(f, "%7s %x %x", t, &x, &y) == 3) {
        if (t[0] == 'G') {
            fns[nfn].ps2 = x; fns[nfn].sh4 = y; ent[nent++] = y; nfn++;
            if (y < text_lo) text_lo = y;
            if (y + 2 > text_hi) text_hi = y + 2;
        }
        else if (t[0] == 'P') fp[nfp++] = x;
    }
    fclose(f);
    qsort(fns, nfn, sizeof *fns, cmp_fn); qsort(ent, nent, 4, cmp_u);
    text_hi += 0x1000;
    unsigned long n = 0, bad = 0;
#define Q(a) do { uint32_t q_ = (a); void *r_ = resolve(q_), *e_ = ref(q_); n++; \
    if (r_ != e_) { if (bad++ < 5) printf("FAIL %08x: memo %p ref %p\n", q_, r_, e_); } } while (0)
    for (int pass = 0; pass < 2; pass++)   /* every fnptr word: PS2 form, then its SH-4 form (after dc_psmem_init) */
        for (unsigned i = 0; i < nfp; i++) { Q(fp[i]); void *s = ref(fp[i]); if (s != NOTLINKED && s != BAD) Q((uint32_t)(uintptr_t)s); }
    for (unsigned long k = 0; k < 4000000; k++) {
        uint32_t r = rnd() % 100;
        if (r < 40) Q(fp[rnd() % nfp]);
        else if (r < 60) { void *s = ref(fp[rnd() % nfp]); Q(s == NOTLINKED || s == BAD ? 0 : (uint32_t)(uintptr_t)s); }
        else if (r < 75) Q(fns[rnd() % nfn].ps2);
        else if (r < 80) Q(fns[rnd() % nfn].sh4);
        else if (r < 85) Q(text_lo + (rnd() % (text_hi - text_lo)));              /* SH-4 non-entries (mostly) */
        else if (r < 90) Q(0x000D0000u + (rnd() % (0x008CEA00u - 0x000D0000u)));  /* PS2 range, mostly unlinked */
        else if (r < 99) Q(rnd());                                                 /* anything */
        else Q(0);
    }
    {   /* game-like working set: 300 hot targets (fnptr words and their SH-4 forms), mostly memo hits */
        uint32_t hot[300];
        for (int i = 0; i < 300; i++) { uint32_t w = fp[rnd() % nfp]; void *s = ref(w); hot[i] = (i & 1) && s != NOTLINKED && s != BAD ? (uint32_t)(uintptr_t)s : w; }
        for (unsigned long k = 0; k < 2000000; k++) Q(hot[rnd() % 300]);
    }
    {   /* collision stress: per memo set, the queryable addresses (fnptr words, game functions, their SH-4 forms) */
        static uint32_t grp[RMEMO_SETS][6]; static unsigned ng[RMEMO_SETS];
        for (unsigned i = 0; i < nfn; i++) {
            uint32_t c[2] = {fns[i].ps2, fns[i].sh4};
            for (int j = 0; j < 2; j++) { uint32_t h = dc_rmemo_hash(c[j]); if (ng[h] < 6) grp[h][ng[h]++] = c[j]; }
        }
        unsigned long full = 0;
        for (unsigned h = 0; h < RMEMO_SETS; h++) full += ng[h] >= 3;
        for (unsigned long k = 0; k < 3000000; k++) {
            uint32_t h = rnd() % RMEMO_SETS; if (ng[h] < 3) continue;
            unsigned m = 3 + rnd() % (ng[h] - 2);          /* group of 3..ng addresses of set h */
            if (rnd() & 1) for (unsigned j = 0; j < m; j++) Q(grp[h][j]);       /* cycle */
            else for (unsigned j = 0; j < 2 * m; j++) Q(grp[h][rnd() % m]);     /* mix */
        }
        printf("collision stress: %lu sets with >= 3 addresses\n", full);
    }
    printf("resolve memo: %u game functions, %u fnptr words, %lu queries, %lu memo hits, %lu stores, %u slots (%u-way): %lu "
           "mismatches; %s\n", nfn, nfp, n, hits, stores, (unsigned)RMEMO_N, (unsigned)RMEMO_WAYS, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
