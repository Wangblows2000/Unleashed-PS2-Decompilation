/* Host test: which page goes when every page of the pool is in use.  TEST ONLY.  tests/mem/victim_host.sh cuts prot_admit and zr_reclaim_ out
 * of src/mem/dc_vmem.c (the stand-ins are those of filedrop_host.c).  A pool of 160 frames, a few pages more in use in every update than fit,
 * in one fixed order: 62 % compressed pages, 12 % file pages with their bytes in VRAM, 12 % file pages compressed since a re-read, 14 % refused.
 *  1. the evictor (3 free frames wanted) stores no protected page for its reserve;
 *  2. file pages with a copy in VRAM go first: their return is a copy, a compressed page costs a store and a restore. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
static int fails;
#define CHECK(c, ...) do { if (!(c) && fails++ < 20) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define DC_VM_FRAME 65536u
#define NOWN 0xFFFFFFFFu
#ifndef ZN
#define ZN 160u
#endif
#define NPG 260u
#define PIN_MS 100u
#define PF_TTL64 8u
#define PROT_COLD (4u*zn)
#define RF_WAIT_MS 200u
#define PRIO_DEFAULT 10
#define DBG_ERROR 0
#define NSUBB 16u
#define FHOT_N 8u
#define SDM_AD 0x80000000u
#define DC_STAT_NS() 0ull
enum { PST_NONE, PST_CLEAN, PST_DIRTIED, PST_TEX };
typedef struct { uint32_t va, *fsa, *fsb, *feo, *fhs, *apt; uint8_t *pst, *rti; uint16_t *fsi, *czh, *ars; uint32_t *apc; int kind, ashift; uint8_t *spi, *spx; } region_t;
typedef struct { int tid; } kthread_t; typedef int mutex_t, condvar_t, semaphore_t, tcg_t;
static uint32_t v_sa[NPG], v_sb[NPG], v_eo[NPG], v_hs[NPG], v_apt[NPG]; static uint8_t v_pst[NPG]; static uint16_t v_fsi[NPG], v_czh[NPG];
static region_t reg[1] = { { 0, v_sa, v_sb, v_eo, v_hs, v_apt, v_pst, NULL, v_fsi, v_czh, NULL, NULL } };
static uint32_t fown[ZN], fpin[ZN], flr_[ZN], pown_[ZN], *flr = flr_, *pown = pown_, afree[512], nafree, zn = ZN, zhand; static uint8_t fref[ZN], fprot_[ZN], *fprot = fprot_, *fnzw; static uint16_t fseen[ZN];
static uint8_t zscratch[16];
static uint32_t f_word[ZN + 1], clk = 100000, play = 1, sdm[4], sdh[4], adv[4]; static uint16_t adh[4]; static uint8_t adq[4]; static uint32_t fhot[FHOT_N], fhotn;
static struct { uint32_t stored, restored, nzref, nzskip, full, pcur, zcur, bytes, refused, squeeze, squeezed, dcur, dbytes; uint64_t max_recl; } zs;
static struct { uint32_t kept, add; } fh; static struct { uint32_t adm, swap, rej, cold, np, ret; } prs; static struct { uint32_t cur, bytes; } ad;
static struct { uint32_t drops, keep, rereads, rr_bad, rr_fail, rr_wait, rr_retry, vrr, drr, own, warm; uint64_t rr_ns, rr_max; } fs;
static struct { uint32_t anon_pages; } dc_vm_stats;
static struct { uint32_t va, pc; int tid; } rre[16]; static uint32_t rren;
static struct { region_t *r; uint32_t pg, t1, t2, on, sa, eo, wait; } ra; static uint32_t dc_vm_ahead_asked, dc_vm_ahead_stop; static mutex_t ra_mtx, refill_mtx; static condvar_t ra_cv; static semaphore_t ra_sem;
static kthread_t *ra_thd, *thd_current; static uint32_t abytes = 32u << 16, aused = 32u << 16, dc_lz_why, dc_lz_est;
static int irq; static int irq_disable(void) { return irq++; } static void irq_restore(int o) { irq = o; }
static uint32_t now_ms(void) { return clk; } static uint16_t now64(void) { return (uint16_t)((uint64_t)clk * 1000000u >> 26); }
static uint64_t timer_ns_gettime64(void) { return 0; }
static int play_raw(void) { return (int)play; }
/* frame i is address (i + 1) << 16 */
static uint32_t F(unsigned i) { return (i + 1) << 16; } static uint32_t fidx(uint32_t f) { return ((f & 0x1FFFFFFFu) >> 16) - 1; }
static int frec(unsigned i) { return fown[i] != NOWN && v_sa[fown[i]] && v_pst[fown[i]]; }
static int ffile(unsigned i) { return frec(i) && v_pst[fown[i]] == PST_CLEAN; }
static int fhot_has(uint32_t sa) { (void)sa; return 0; } static int adpend(unsigned i) { (void)i; return 0; } static int ad_stay(unsigned i) { (void)i; return 0; } static void play_edge(void) {} static int file_keep(unsigned i, uint32_t *f) { (void)i; (void)f; return 0; } static int rt_room(void) { return 0; } static int rt_store(unsigned i) { (void)i; return 0; }
static void fforget(region_t *r, uint32_t p) { (void)r; v_sa[p] = 0; } static int zr_cheap(unsigned i, uint32_t *h, uint32_t *ab) { (void)i; (void)h; (void)ab; return 0; }
static uint32_t dropped[NPG], stored[NPG];
static uint32_t alu[NPG]; static uint8_t ever[NPG];
static void leave(unsigned i) { alu[fown[i]] = flr[i]; ever[fown[i]] = 1; v_apt[fown[i]] = 0; fown[i] = NOWN; fref[i] = 0; afree[nafree++] = F(i) | 0x80000000u; }
static uint8_t inz[NPG];
static int fdrop(unsigned i, int m) { (void)m; if (!frec(i)) return 0; dropped[fown[i]]++; inz[fown[i]]=0; fs.drops++; v_pst[fown[i]] = PST_NONE; leave(i); return 1; }
static int zr_store(unsigned i, int m) { (void)m; inz[fown[i]]=1; stored[fown[i]]++; zs.stored++; leave(i); return 1; }
static int zr_store_p(unsigned i, int m, uint8_t *p, uint32_t n, const uint32_t *ab, int sp) { (void)p; (void)n; (void)ab; (void)sp; return zr_store(i, m); }
static void tlb_flush_dyn(void) {} static uint32_t dc_zr_frames(void) { return 0; }
static uint32_t anon_frame_raw(void) { return nafree ? afree[--nafree] : 0; }
static uint32_t zr_reclaim_(unsigned *bgv, uint32_t *bgh);
static uint32_t zr_reclaim(void) { return zr_reclaim_(NULL, NULL); }
static uint32_t taken; static uint32_t anon_frame(void) { uint32_t f = anon_frame_raw(); taken++; return f ? f : zr_reclaim(); }
static void anon_used_update(void) {} static int ra_give(void) { return 0; } static int ra_next(const region_t *r, uint32_t p) { (void)r; (void)p; return 0; }
static void tcg_save(tcg_t *t) { (void)t; } static void tcg_restore(tcg_t *t) { (void)t; }
static void mutex_lock(mutex_t *m) { ++*m; } static void mutex_unlock(mutex_t *m) { --*m; } static void cond_wait(condvar_t *c, mutex_t *m) { (void)c; (void)m; } static void thd_set_prio(kthread_t *t, int p) { (void)t; (void)p; }
static void sem_signal(semaphore_t *s) { (void)s; } static void thd_sleep(int ms) { clk += (uint32_t)ms; }
static int fdropped(const region_t *r, uint32_t p) { (void)r; return v_sa[p] && !v_apt[p]; }
static uint32_t slot[NPG]; static int lie, dmg, disc;    /* the page's bytes are in VRAM; the next look lies; the next copy is damaged */
static int dc_cold_file_held(uint32_t sa, uint32_t eo, int in) { (void)eo; (void)in; return slot[sa - 100] || lie; }
static int base_held(const region_t *r, uint32_t p, int in) { return dc_cold_file_held(r->fsa[p], 0, in); }
static int raw_delta(const region_t *r, uint32_t p) { (void)r; (void)p; return 0; } static int own_held(const region_t *r, uint32_t p, int in) { (void)r; (void)p; (void)in; return 0; }   /* (deltatest.c play_own) */
static int dc_cold_file_get(uint32_t sa, uint32_t eo, void *d, int g) { (void)eo; (void)g; if (irq) CHECK(0, "a copy with the interrupts masked"); if (!slot[sa - 100]) return -1; f_word[fidx((uint32_t)(uintptr_t)d)] = v_hs[sa - 100] + (uint32_t)dmg; dmg = 0; return 0; }
static void dc_cold_file_put(uint32_t sa, uint32_t eo, const void *s) { (void)eo; (void)s; slot[sa - 100] = 1; } static void dc_cold_file_missed(uint32_t a, uint32_t b) { (void)a; (void)b; }
static int asked; static void dc_fo_asked(uint32_t a, uint32_t b) { (void)a; (void)b; asked++; } static uint32_t fo_count(void) { return 0; }
static int refill_page(void *f, uint32_t sa, uint32_t sb, uint32_t eo, void *t1, void *t2) { (void)sb; (void)eo; CHECK(t1 && t2, "a disc read without temp frames"); disc++; f_word[fidx((uint32_t)(uintptr_t)f)] = v_hs[sa - 100]; return 0; }
static int (*refill_fn)(void *, uint32_t, uint32_t, uint32_t, void *, void *) = refill_page;
static int (*adxf_dc_refill_on)(void); static int dc_cold_file_ahead(uint32_t a, uint32_t b, const void *c) { (void)a; (void)b; (void)c; return 0; } static int dc_cold_playing(void) { return 1; }
static uint32_t fhash(uint32_t f) { return f_word[fidx(f)]; } static void dcache_wback_range(uint32_t f, uint32_t n) { (void)f; (void)n; }
static const uint8_t *dc_zr_data(uint16_t h, void *b, int *z) { (void)h; *z = 0; return b; } static uint32_t dc_zr_len(uint16_t h) { (void)h; return 0; } static uint32_t zr_len(uint16_t h) { (void)h; return 0; }
static void dc_lz_decompress(const uint8_t *s, uint32_t n, uint8_t *d) { (void)s; (void)n; (void)d; } static void dc_lz_decompress_bad(const uint8_t *s, uint32_t n, uint8_t *d, uint32_t m) { (void)s; (void)n; (void)d; (void)m; }
static void dz_free(region_t *r, uint32_t p) { (void)r; v_czh[p] = 0; } static void xc_free(region_t *r, uint32_t p) { (void)r; (void)p; } static void bg_mark(unsigned i) { (void)i; }
static void rd_note(region_t *r, uint32_t p, uint32_t n) { (void)r; (void)p; (void)n; }
#define FEV(r, p, k) ((void)0)
#define pev_add(r, p, e, x) ((void)0)
#define dbglog(l, ...) printf(__VA_ARGS__)
#ifndef LK_ZN
static int lk_take(uint32_t now) { (void)now; return 0; }   /* (sparse_host.c) */
#include "victim_body.inc"
#include <stdlib.h>
enum { ANON, FILEV, FILED, NZ };                       /* compressed / file in VRAM / file from disc / refused without record */
static uint32_t prott; static int kind[NPG]; static uint32_t rs, rv, rd;
static void in(uint32_t p) { 
    uint32_t f = anon_frame(); if (!f) { printf("no frame\n"); exit(1); }
    unsigned i = fidx(f);
    v_apt[p] = f & 0x1FFFFFFFu; fown[i] = p; fref[i] = 0; fprot[i] = 0; flr[i] = zs.stored; fseen[i] = use64();
    if (kind[p] == FILED && inz[p]) { rs++; v_pst[p] = PST_CLEAN; uint32_t du = zs.stored - alu[p]; fref[i] = FR_REF | FR_RR; if (du < 2 * zn) prot_admit(i, du); }
    else if (kind[p] == FILEV || kind[p] == FILED) { v_pst[p] = PST_CLEAN; fref[i] = FR_REF | (kind[p] == FILED ? FR_RR : 0); if (kind[p] == FILED) rd++; else rv++; }
    else { uint32_t du = ever[p] ? zs.stored - alu[p] : 65535; rs++; fref[i] = FR_REF; if (du < 2 * zn) prot_admit(i, du); if (kind[p] == NZ) fref[i] |= FR_NZ; }
}
static void touch(uint32_t p) { if (!v_apt[p]) in(p); fref[fidx(v_apt[p])] |= FR_REF; }
static int run(int upms, int bg, int over, int vram, double *out) {   /* per update, the last 60 of 120: stores, copies from VRAM, disc reads */
    uint32_t tot[3] = {0}; const int seeds = 4;
    prott = 0;
    for (int s = 1; s <= seeds; s++) {
        srand(s); memset(v_apt, 0, sizeof v_apt); memset(ever, 0, sizeof ever); memset(inz, 0, sizeof inz); memset(fprot_, 0, ZN); nafree = 0; zhand = 0; zs.stored = 0;
        const int n = ZN + over; uint32_t ord[700]; int m = 0;
        for (int p = 0; p < NPG; p++) {
            const int r = rand() % 100;
            kind[p] = r < 62 ? ANON : r < 74 ? (vram ? FILEV : ANON) : r < 86 ? FILED : NZ;
            v_sa[p] = kind[p] == FILEV || kind[p] == FILED ? 100 + p : 0; v_pst[p] = v_sa[p] ? PST_CLEAN : PST_NONE; slot[p] = kind[p] == FILEV;
        }
        for (unsigned i = 0; i < ZN; i++) { fown[i] = NOWN; fref[i] = 0; afree[nafree++] = F(i) | 0x80000000u; }
        for (int p = 0; p < n; p++) { ord[m++] = p; if (p % 3 == 0) { ord[m++] = p; ord[m++] = p; } }
        for (int k = m - 1; k > 0; k--) { const int j = rand() % (k + 1); const uint32_t t = ord[k]; ord[k] = ord[j]; ord[j] = t; }
        uint32_t s0 = 0, v0 = 0, d0 = 0; rs = rv = rd = 0;
        for (int u = 0; u < 120; u++) {
            if (u == 60) { s0 = zs.stored; v0 = rv; d0 = rd; }
            use_update();
            for (int k = 0; k < m; k++) {
                clk += upms / m + (rand() % m < upms % m);
                touch(ord[k]);
                if (bg && k % 20 == 0 && nafree < 3) {
                    unsigned v = ~0u; uint32_t h; const uint32_t f = zr_reclaim_(&v, &h);
                    if (f) afree[nafree++] = f;
                    if (v != ~0u && !(fref[v] & FR_REF)) { prott += fprot[v] == 1 && pown[v] == fown[v]; zr_store(v, 1); }
                }
            }
        }
        tot[0] += zs.stored - s0; tot[1] += rv - v0; tot[2] += rd - d0;
    }
    for (int k = 0; k < 3; k++) out[k] = tot[k] / (60.0 * seeds);
    return 0;
}
int main(void) {
    static const int over[4] = {-4, 2, 4, 8};
    for (int slow = 0; slow < 2; slow++) for (int bg = 0; bg < 2; bg++) for (int vram = 0; vram < 2; vram++) for (int k = 0; k < 4; k++) {
        double o[3]; run(slow ? 1500 : 190, bg, over[k], vram, o);
        printf("victim_host: %4d ms, evictor %d, files in VRAM %d, %2d pages over: %5.2f stores, %5.2f copies from VRAM, %4.2f disc reads an update\n", slow ? 1500 : 190, bg, vram, over[k], o[0], o[1], o[2]);
        CHECK(!prott, "the evictor stored %u protected pages", prott);
        CHECK(over[k] > 0 || o[0] + o[1] + o[2] == 0, "all pages fit, yet some go");
        CHECK(!vram || o[0] < 1, "%.2f stores an update beside file pages in VRAM", o[0]);
        CHECK(o[2] == 0, "disc reads");
    }
    printf("victim_host: %d failures\n", fails);
    return fails != 0;
}
#endif
