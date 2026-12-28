/* Host test: sparse pages leave by parts (lk_step, lk_take, zr_reclaim_ cut out of src/mem/dc_vmem.c by sparse_host.sh).  TEST ONLY.
 * The touches are recorded ones (4 whole updates of a trace window, played round 30 times); kinds of pages are drawn: a quarter file pages, a fifth
 * refused by the codec (the window's own shares; which page is which the trace does not say).  Residency by parts is modelled here (slots by colour in
 * slabs, a part not touched for an update leaves), its bytes are deltatest.c's business.  Costs as the statistics serial of c25 has them.
 * Before = the same code without the looks (lkm = NULL). */
#include "victim_host.c"
#include <stdlib.h>
#define K_ANON 1
#define DC_ZR_MAXLEN 32768u
#define TRK64 3u
static struct { uint32_t rs; } rts;
static uint32_t ftrk_[ZN], *ftrk = ftrk_, lkm_[ZN]; static uint16_t ftrt_[ZN], *ftrt = ftrt_;
static uint8_t v_spi[NPG], v_spx[NPG], aes[NPG]; static void *apool;
static int uses_sp[NPG];
static void zr_unkeep(region_t *r, uint32_t p) { (void)r; (void)p; }
static uint32_t pt_make_to(uint32_t f, uint32_t m, uint32_t *ab, uint8_t *d, uint32_t c, int s) { (void)f; (void)m; (void)ab; (void)d; (void)c; (void)s; return 20000; }
static double ms; static uint32_t nst, nsp, nrs, npart, nflat, nlook;
static uint8_t clean[NPG];
static int st_sp(unsigned i, int sp) {
    const uint32_t p = fown[i];
    nst++; stored[p]++; aes[p] = 1; inz[p] = 1; zs.stored++;
    if (sp) { v_spi[p] = 0xFF; nsp++; ms += 4.2; } else { if (v_spx[p]) v_spx[p]--; ms += 3.0; }   /* whole: 2 in 5 leave unchanged or as a patch */
    leave(i); return 1;
}
#define zr_store_p(i, m, pre, n, ab, sp) st_sp(i, (pre) ? (sp) : !frec(i) && !v_spx[fown[i]] && aes[fown[i]])
#include "sparse_body.inc"
/* ---- parts ---- */
static uint16_t res[NPG]; static uint32_t last[NPG][16]; static int col[4], slabs;
static uint32_t upd;
static void whole(uint32_t p) { for (int k = 0; k < 16; k++) if (res[p] >> k & 1) col[k & 3]--; res[p] = 0; v_spi[p] = 0; }
static void slabcut(void) { int m = 0; for (int c = 0; c < 4; c++) if ((col[c] + 3) / 4 > m) m = (col[c] + 3) / 4; while (slabs > m) { slabs--; for (unsigned i = 0; i < ZN; i++) if (fown[i] == NPG + 1) { fown[i] = NOWN; afree[nafree++] = F(i) | 0x80000000u; break; } } }
static uint8_t knd[NPG];
static void in(uint32_t p, int flat) {
    const uint32_t f = anon_frame(); if (!f) { printf("no frame\n"); exit(1); }
    const unsigned i = fidx(f);
    v_apt[p] = f & 0x1FFFFFFFu; fown[i] = p; fprot[i] = 0; flr[i] = zs.stored; fseen[i] = use64(); fref[i] = FR_REF; ftrk[i] = 0;
    if (flat) { v_spx[p] = SP_DENSE; fref[i] |= FR_CNT1; nflat++; ms += 1.5; return; }
    if (inz[p]) { nrs++; zs.restored++; ms += 1.4; const uint32_t du = zs.stored - alu[p]; if (du < 2 * zn) prot_admit(i, du); }
    if (knd[p] == 1) { v_pst[p] = PST_CLEAN; fref[i] |= FR_RR; }
    if (knd[p] == 2) fref[i] |= FR_NZ;
}
static uint32_t slow;
static void touch(uint32_t p, unsigned k) {
    last[p][k] = upd;
    if (v_spi[p]) {
        if (res[p] >> k & 1) return;
        if (__builtin_popcount(res[p]) + 1 >= SP_PROMOTE) { whole(p); slabcut(); in(p, 1); return; }
        if (col[k & 3] + 1 > slabs * 4) {
            int q = -1, j = 0;
            for (int x = 0; x < NPG && q < 0; x++) for (int y = k & 3; y < 16; y += 4) if ((res[x] >> y & 1) && last[x][y] + 1 < upd) { q = x; j = y; break; }
            if (q >= 0) { res[q] &= ~(1u << j); col[k & 3]--; }
            else { const uint32_t f = anon_frame(); if (!f) { printf("no slab\n"); exit(1); } fown[fidx(f)] = NPG + 1; fref[fidx(f)] = 0; slabs++; }
        }
        res[p] |= 1u << k; col[k & 3]++; npart++; ms += 0.23;
        return;
    }
    if (!v_apt[p]) in(p, 0);
    const unsigned i = fidx(v_apt[p]);
    fref[i] |= FR_REF;
    if (ftrk[i] && !(ftrk[i] >> k & 1)) { ftrk[i] |= 1u << k; slow++; }
}
static double run(const char *name, int look, uint32_t *o) {
    static uint16_t t[20000]; char fn[200]; snprintf(fn, sizeof fn, "tests/mem/touches/%s", name);
    FILE *h = fopen(fn, "rb"); if (!h) { perror(fn); exit(1); } const int n = (int)fread(t, 2, 20000, h); fclose(h);
    static int16_t id[4096]; memset(id, -1, sizeof id); int np = 0;
    for (int i = 0; i < n; i++) if (t[i] != 0xFFFF && id[t[i] >> 4] < 0) id[t[i] >> 4] = np++;
    double tot = 0; uint32_t c[7] = {0}; enum { SEEDS = 6, ROUNDS = 30 };
    reg[0].kind = K_ANON; reg[0].ashift = 16; reg[0].spi = v_spi; reg[0].spx = v_spx;
    for (int s = 1; s <= SEEDS; s++) {
        srand(s); memset(v_apt, 0, sizeof v_apt); memset(ever, 0, sizeof ever); memset(inz, 0, sizeof inz); memset(aes, 0, sizeof aes); memset(fprot_, 0, ZN); memset(v_spi, 0, NPG); memset(v_spx, 0, NPG);
        memset(res, 0, sizeof res); memset(last, 0, sizeof last); memset(col, 0, sizeof col); memset(ftrk_, 0, sizeof ftrk_); memset(lkm_, 0, sizeof lkm_); memset(&lk, 0, sizeof lk);
        slabs = 0; nafree = 0; zhand = 0; zs.stored = zs.restored = 0; upd = 0; lkm = look ? lkm_ : NULL;
        for (int p = 0; p < NPG; p++) { const int r = rand() % 100; knd[p] = r < 25 ? 1 : r < 45 ? 2 : 0; v_sa[p] = knd[p] == 1 ? 100 + p : 0; v_pst[p] = v_sa[p] ? PST_CLEAN : PST_NONE; slot[p] = 0; }
        for (unsigned i = 0; i < ZN; i++) { fown[i] = NOWN; fref[i] = 0; afree[nafree++] = F(i) | 0x80000000u; }
        ms = 0; nst = nsp = nrs = npart = nflat = slow = 0;
        for (int r = 0; r < ROUNDS; r++) for (int i = 0; i < n; i++) {
            if (t[i] == 0xFFFF) { upd++; use_update(); lk_step(); continue; }
            if (i % 17 == 0) clk++;
            touch((uint32_t)id[t[i] >> 4], t[i] & 15u);
            if (i % 60 == 0 && nafree < BG_RESERVE) {
                unsigned v = ~0u; uint32_t hh; const uint32_t f = zr_reclaim_(&v, &hh);
                if (f) afree[nafree++] = f;
                if (v != ~0u && !(fref[v] & FR_REF)) zr_store_p(v, 1, NULL, 0, NULL, 0);
            }
        }
        tot += ms; c[0] += nst; c[1] += nrs; c[2] += npart; c[3] += nflat; c[4] += nsp; c[5] += slow; c[6] += lk.looks;
    }
    const double u = SEEDS * ROUNDS * 4.0;
    printf("  %-6s %3u frames, %3d pages, %s: %5.2f stores (%4.2f by parts) %5.2f returns %5.2f parts %4.2f made whole = %6.2f ms an update; %4.1f misses of looks\n", name, zn, np, look ? "after " : "before",
           c[0] / u, c[4] / u, c[1] / u, c[2] / u, c[3] / u, tot / u, c[5] / u);
    for (int k = 0; k < 7; k++) o[k] = c[k];
    return tot / u;
}
int main(void) {
    static const char *w[3] = {"f4E.1", "k18", "k18.1"};
    for (int i = 0; i < 3; i++) {
        uint32_t a[7], b[7]; const double x = run(w[i], 0, a), y = run(w[i], 1, b);
        CHECK(y <= x * 1.05 + 0.1, "%s: %.2f ms before, %.2f after", w[i], x, y);
        CHECK(x < 5 || y < 0.8 * x, "%s: %.2f ms before, %.2f after: too little", w[i], x, y);
    }
    printf("sparse_host: %u frames, %d failures\n", zn, fails);
    return fails != 0;
}
