/* Host test of build/game/wide_ind.c (tools/audit/gen_wide_ind.py): mips_resolve_w with its memo, and the miss path
 * of the per-site inline caches mips2c emits at hot computed calls (dc_ic_miss / dc_ic_miss_w, with the inline hit
 * paths mips_ic / mips_ic_w copied from the tools/mips2c.py prelude). tests/asm_c/test_resolve_w.sh builds it against
 * a generated wide_ind.c, the real src/game/wide_indirect.txt rows and stub targets that record their row index.
 * mips_resolve is modelled with its memo (dc_resolve_memo.h) and the answer classes the inline caches must respect:
 *   wide   the PS2 and the SH-4 form of each wide row's function: answer = that function (memoised)
 *   plain  game functions: answer = a fixed pointer (memoised)
 *   ovl    overlay code: the answer changes with residency (an epoch flipped every 997 calls), never memoised
 *   bad    corrupt targets: the bad-call stub, never memoised; and 0
 * Sites (96; 32 of them share a fill-budget word with another site): monomorphic, bimorphic, megamorphic, phased,
 * overlay-heavy, wide-target sites through mips_ic_w, and SH-4 forms through mips_ic. Every answer must equal the
 * model's; an answer that must be a W_ adapter (mips_ic_w / mips_resolve_w on a wide target) must differ from the raw
 * function, publish the call's upper halves in dc_wide_hi and reach the right row when called.
 * With a fill budget (IC_FILLS in wide_ind.c): megamorphic sites must refill on fewer than 25% of their misses and
 * monomorphic sites must hit on at least 95% of their calls. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define RMEMO_LOCK()   do {} while (0)
#define RMEMO_UNLOCK() do {} while (0)
#include RMEMO_HDR
dc_rmemo_t dc_rmemo[RMEMO_N];
extern volatile uint32_t dc_wide_hi[4];
void *mips_resolve_w(uint32_t addr, uint32_t h1, uint32_t h2, uint32_t h3);
typedef struct { volatile uint32_t key; void *volatile fn; } dc_ic_t;
void *dc_ic_miss(dc_ic_t *ic, uint32_t addr);
void *dc_ic_miss_w(dc_ic_t *ic, uint32_t addr, uint32_t h1, uint32_t h2, uint32_t h3);
static inline void *mips_ic(dc_ic_t *ic, uint32_t a) {   /* = tools/mips2c.py prelude */
    uint32_t k1 = ic->key; void *f = ic->fn; uint32_t k2 = ic->key;
    return __builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss(ic, a);
}
static inline void *mips_ic_w(dc_ic_t *ic, uint32_t a, uint32_t h1, uint32_t h2, uint32_t h3) {
    uint32_t k1 = ic->key; void *f = ic->fn; uint32_t k2 = ic->key;
    return __builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss_w(ic, a, h1, h2, h3);
}
extern void *t_wide[]; extern int t_nwide; extern volatile int t_hit;   /* test_resolve_w stubs (generated) */
typedef uint32_t (*ufn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                        float, float, float, float, float, float, float, float);

#define NP 400
#define NO 40
#define NB 20
static _Alignas(16) char plainbuf[2 * NP], ovlbuf[2 * 512], badbuf[2];
#define BAD ((void *)badbuf)
static uint32_t wa[64][2], pa[NP], oa[NO], ba[NB];   /* addresses per class */
static unsigned epoch;
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }

/* class of an address: 'w' (index = row), 'p', 'o', 'b', 0 = never used */
static int cls(uint32_t a, int *ix) {
    for (int i = 0; i < t_nwide; i++) for (int j = 0; j < 2; j++) if (wa[i][j] == a) { *ix = i; return 'w'; }
    for (int i = 0; i < NP; i++) if (pa[i] == a) { *ix = i; return 'p'; }
    for (int i = 0; i < NO; i++) if (oa[i] == a) { *ix = i; return 'o'; }
    *ix = 0; return 'b';
}
static void *ref(uint32_t a) {   /* mips_resolve's answer */
    int i, c = a ? cls(a, &i) : 'b';
    switch (c) {
    case 'w': return t_wide[i];
    case 'p': return plainbuf + 2 * i;
    case 'o': return ovlbuf + 2 * ((i * 7 + epoch * 13) % 512);
    default: return BAD;
    }
}
void *mips_resolve(uint32_t a) {   /* model: memo, slow path, store only memoisable answers (dc_mips_rt.c) */
    void *f;
    if (a && (f = dc_rmemo_get(a))) return f;
    f = ref(a);
    int i; int c = a ? cls(a, &i) : 'b';
    if (a && f && f != BAD && (c == 'w' || c == 'p')) dc_rmemo_put(a, f);
    return f;
}

#define NS 96
static dc_ic_t icmem[2048];
static dc_ic_t *site[NS];
static uint32_t sa[NS][64]; static int sn[NS], styp[NS], sphase[NS];
static unsigned long smiss[NS], sfill[NS], scall[NS], shit[NS];
static unsigned long n, bad, nadapt;
static uint32_t pick(int s, unsigned long k) {
    switch (styp[s]) {
    case 0: case 1: case 7: return sa[s][0];                       /* monomorphic */
    case 2: return sa[s][k & 1];                                   /* bimorphic, alternating */
    case 4: if (rnd() % 500 == 0) sphase[s] = rnd() % sn[s]; return sa[s][sphase[s]];   /* phased */
    default: return sa[s][rnd() % sn[s]];                          /* megamorphic, overlay-heavy */
    }
}
static void fail(const char *what, int s, uint32_t a, void *got, void *exp) {
    if (bad++ < 8) printf("FAIL %s: site %d addr %08x: got %p expected %p\n", what, s, a, got, exp);
}
static void check_w(int s, uint32_t a, void *r, uint32_t h1, uint32_t h2, uint32_t h3) {   /* resolve_w answer */
    int i, c = a ? cls(a, &i) : 'b';
    if (c != 'w') { if (r != ref(a)) fail("plain answer", s, a, r, ref(a)); return; }
    nadapt++;
    if (r == t_wide[i]) { fail("raw function instead of the W_ adapter", s, a, r, 0); return; }
    if (dc_wide_hi[1] != h1 || dc_wide_hi[2] != h2 || dc_wide_hi[3] != h3) { fail("dc_wide_hi not published", s, a, r, 0); return; }
    t_hit = -1;
    ((ufn)r)(1, 2, 3, 4, 5, 6, 7, 8, 0, 0, 0, 0, 0, 0, 0, 0);
    if (t_hit != i) fail("adapter reaches another row", s, a, r, t_wide[i]);
}

int main(int argc, char **argv) {
    int budget = argc > 1 && atoi(argv[1]);
    if (t_nwide < 2 || t_nwide > 64) { printf("FAIL: %d wide rows\n", t_nwide); return 1; }
    for (int i = 0; i < t_nwide; i++) { wa[i][0] = 0x00100000u + 0x40u * (uint32_t)i; wa[i][1] = 0x8C100000u + 0x40u * (uint32_t)i; }
    /* plain addresses: many share memo sets with each other and with the wide ones */
    for (int i = 0; i < NP; i++) pa[i] = (i & 1 ? 0x00200000u : 0x8C200000u) + 4u * (rnd() % 0x20000u) + (i % 3 ? 0 : 0x40000u * (uint32_t)(i % 7));
    for (int i = 0; i < NO; i++) oa[i] = 0x01000000u + 4u * (rnd() % 0x4000u);
    for (int i = 0; i < NB; i++) ba[i] = 0x02000000u + 4u * (rnd() % 0x4000u);
    for (int s = 0; s < NS; s++) {
        site[s] = s < 64 ? &icmem[s] : &icmem[256 + (s - 64)];   /* 64..95 share a budget word with 0..31 */
        styp[s] = s % 8; sn[s] = 1;
        switch (styp[s]) {
        case 0: sa[s][0] = pa[rnd() % NP]; break;
        case 1: sa[s][0] = wa[rnd() % t_nwide][rnd() & 1]; break;
        case 2: sn[s] = 2; sa[s][0] = pa[rnd() % NP]; sa[s][1] = pa[rnd() % NP]; break;
        case 3: sn[s] = 60; for (int j = 0; j < 60; j++) sa[s][j] = j % 10 ? pa[rnd() % NP] : wa[rnd() % t_nwide][rnd() & 1]; break;
        case 4: sn[s] = 8; for (int j = 0; j < 8; j++) sa[s][j] = pa[rnd() % NP]; break;
        case 5: sn[s] = 30; for (int j = 0; j < 30; j++) sa[s][j] = j % 3 ? oa[rnd() % NO] : pa[rnd() % NP]; break;
        case 6: sn[s] = 64; for (int j = 0; j < 64; j++) { uint32_t r = rnd() % 10;
                    sa[s][j] = r < 5 ? pa[rnd() % NP] : r < 8 ? wa[rnd() % t_nwide][rnd() & 1] : r < 9 ? oa[rnd() % NO] : ba[rnd() % NB]; } break;
        case 7: sa[s][0] = wa[rnd() % t_nwide][1]; break;
        }
    }
    for (unsigned long k = 0; k < 3000000; k++) {
        if (k % 997 == 0) epoch++;
        int s = rnd() % NS; uint32_t a = (rnd() % 50000 == 0) ? 0u : pick(s, scall[s]);
        if (a == 0 && styp[s] != 6) a = pick(s, scall[s]);   /* 0 only at the mixed wide sites */
        dc_ic_t *ic = site[s]; uint32_t k0 = ic->key; void *f0 = ic->fn;
        int hit = k0 == a && a != 0; n++; scall[s]++; shit[s] += hit; smiss[s] += !hit;
        uint32_t h1 = rnd(), h2 = rnd(), h3 = rnd(); void *r;
        if (styp[s] == 1 || styp[s] == 6) { r = mips_ic_w(ic, a, h1, h2, h3); check_w(s, a, r, h1, h2, h3); }
        else { r = mips_ic(ic, a); if (r != ref(a)) fail("answer", s, a, r, ref(a)); }
        if (!hit && (ic->key != k0 || ic->fn != f0)) sfill[s]++;
        if (rnd() % 8 == 0) {   /* the plain resolve_w path (sites without an inline cache) */
            uint32_t b = pick(rnd() % NS, 0); h1 = rnd(); r = mips_resolve_w(b, h1, h2, h3); check_w(-1, b, r, h1, h2, h3);
        }
    }
    unsigned long mm = 0, mf = 0, mc = 0, mh = 0;
    for (int s = 0; s < NS; s++) {
        if (styp[s] == 3 || styp[s] == 6) { mm += smiss[s]; mf += sfill[s]; }
        if (styp[s] == 0 || styp[s] == 7) { mc += scall[s]; mh += shit[s]; }
    }
    printf("resolve_w: %d wide rows, %lu calls (%lu W_ adapters), %lu mismatches; megamorphic sites: %lu misses, %lu refills "
           "(%.1f%%); monomorphic sites: %.2f%% hits\n", t_nwide, n, nadapt, bad, mm, mf, mm ? 100.0 * mf / mm : 0.0, mc ? 100.0 * mh / mc : 0.0);
    int ok = bad == 0;
    if (budget) {
        if (mf * 4 >= mm) { printf("FAIL budget: megamorphic sites refill on %.1f%% of misses\n", 100.0 * mf / mm); ok = 0; }
        if (mh * 100 < mc * 95) { printf("FAIL budget: monomorphic sites hit on %.2f%% of calls\n", 100.0 * mh / mc); ok = 0; }
    }
    printf("%s\n", ok ? "PASS" : "FAIL");
    return !ok;
}
