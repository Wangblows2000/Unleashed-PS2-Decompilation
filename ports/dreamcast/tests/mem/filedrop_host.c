/* Host test: file pages in use against the clock and the re-read.  TEST ONLY.
 * tests/mem/filedrop_host.sh cuts zr_reclaim_ and file_refill_ out of src/mem/dc_vmem.c.  A pool of ZN frames; the game touches its pages
 * once an update (100 ms), some pages are used no more.  bench29c (night Eggmanland): every file page has its bytes in VRAM, the pages
 * in use fit, the reserve of free frames beside them does not, and 20-45 a second went and came back for as long as the stage ran.
 *  1. all pages in use, one frame over: the evictor's wish for a reserve starts no such round; pages in no use leave first.
 *  2. no unused page at all: a file page goes all the same (never "no frame").
 *  3. a re-read with the bytes in VRAM takes one frame, not three; with the slot gone, or a damaged copy, it comes from the disc, once,
 *     with the temp frames; the frames are all accounted for.  (A page with an AD delta is not covered: it writes to the frame.) */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
static int fails;
#define CHECK(c, ...) do { if (!(c) && fails++ < 20) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define DC_VM_FRAME 65536u
#define NOWN 0xFFFFFFFFu
#define ZN 32u
#define NPG 64u
#define PIN_MS 100u
#define PF_TTL64 8u
#define PROT_COLD 256u
#define RF_WAIT_MS 200u
#define PRIO_DEFAULT 10
#define DBG_ERROR 0
#define NSUBB 16u
#define FHOT_N 8u
#define SDM_AD 0x80000000u
#define DC_STAT_NS() 0ull
enum { PST_NONE, PST_CLEAN, PST_DIRTIED, PST_TEX };
typedef struct { uint32_t va, *fsa, *fsb, *feo, *fhs, *apt; uint8_t *pst, *rti; uint16_t *fsi, *czh, *ars; uint32_t *apc; } region_t;
typedef struct { int tid; } kthread_t; typedef int mutex_t, condvar_t, semaphore_t, tcg_t;
static uint32_t v_sa[NPG], v_sb[NPG], v_eo[NPG], v_hs[NPG], v_apt[NPG]; static uint8_t v_pst[NPG]; static uint16_t v_fsi[NPG], v_czh[NPG];
static region_t reg[1] = { { 0, v_sa, v_sb, v_eo, v_hs, v_apt, v_pst, NULL, v_fsi, v_czh, NULL, NULL } };
static uint32_t fown[ZN], fpin[ZN], *flr, *pown, afree[64], nafree, zn = ZN, zhand; static uint8_t fref[ZN], *fprot, *fnzw; static uint16_t fseen[ZN];
static uint8_t zscratch[16];
static uint32_t f_word[ZN + 1], clk = 100000, play = 1, sdm[4], sdh[4], adv[4]; static uint16_t adh[4]; static uint8_t adq[4]; static uint32_t fhot[FHOT_N], fhotn;
static struct { uint32_t stored, nzref, nzskip, full, pcur, zcur, bytes, refused, squeeze, squeezed, dcur, dbytes; uint64_t max_recl; } zs;
static struct { uint32_t kept, add; } fh; static struct { uint32_t cold, ret; } prs; static struct { uint32_t cur, bytes; } ad;
static struct { uint32_t keep, drops, rereads, rr_bad, rr_fail, rr_wait, rr_retry, vrr, drr, own, warm; uint64_t rr_ns, rr_max; } fs;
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
static int fhot_has(uint32_t sa) { (void)sa; return 0; } static int adpend(unsigned i) { (void)i; return 0; } static int ad_stay(unsigned i) { (void)i; return 0; } static uint8_t adu[8]; static void play_edge(void) {} static int file_keep(unsigned i, uint32_t *f) { (void)i; (void)f; return 0; } static uint32_t dc_perf_gd[16], fhotb; static uint32_t fhot_bit(uint32_t s) { return 1u << (s & 31u); } static int playing(void) { return play_raw(); } static int rt_room(void) { return 0; } static int rt_store(unsigned i) { (void)i; return 0; }
static void fforget(region_t *r, uint32_t p) { (void)r; v_sa[p] = 0; } static int zr_cheap(unsigned i, uint32_t *h, uint32_t *ab) { (void)i; (void)h; (void)ab; return 0; }
static uint32_t dropped[NPG], stored[NPG];
static void leave(unsigned i) { v_apt[fown[i]] = 0; fown[i] = NOWN; fref[i] = 0; afree[nafree++] = F(i) | 0x80000000u; }
static int fdrop(unsigned i, int m) { (void)m; if (!frec(i)) return 0; dropped[fown[i]]++; fs.drops++; v_pst[fown[i]] = PST_NONE; leave(i); return 1; }
static int zr_store(unsigned i, int m) { (void)m; stored[fown[i]]++; zs.stored++; leave(i); return 1; }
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
static int lk_take(uint32_t now) { (void)now; return 0; }   /* (sparse_host.c) */
#include "filedrop_body.inc"
static void reset(uint32_t nfile, uint32_t nanon) {      /* pages 0.. with a file, then ANON ones, all resident */
    memset(v_apt, 0, sizeof v_apt); memset(fref, 0, sizeof fref); memset(dropped, 0, sizeof dropped); memset(stored, 0, sizeof stored); memset(v_czh, 0, sizeof v_czh);
    nafree = 0; zhand = 0; memset(&fs, 0, sizeof fs); disc = asked = lie = dmg = 0; taken = 0; zs.stored = 0;
    for (unsigned p = 0; p < NPG; p++) { v_sa[p] = p < nfile ? 100 + p : 0; v_hs[p] = 7000 + p; v_pst[p] = p < nfile ? PST_CLEAN : PST_NONE; slot[p] = p < nfile; }
    for (unsigned i = 0; i < ZN; i++) { fown[i] = i < nfile + nanon ? i : NOWN; if (fown[i] == NOWN) afree[nafree++] = F(i) | 0x80000000u; else { v_apt[i] = F(i); fseen[i] = now64(); f_word[i] = 7000 + i; } }
}
static void touch(uint32_t p) {
    if (!v_apt[p]) {
        if (v_sa[p]) file_refill_(reg, p, 0);
        else { const uint32_t f = anon_frame(); CHECK(f, "no frame"); if (!f) return; v_apt[p] = f & 0x1FFFFFFFu; fown[fidx(f)] = p; fref[fidx(f)] = 0; }
    }
    for (unsigned i = 0; i < ZN; i++) if (fown[i] == p) fref[i] |= p & 1 || v_sa[p] ? FR_REF : FR_REF | FR_CNT;   /* half of the ANON ones: used often (GCLOCK count) */
}
static uint32_t sum(const uint32_t *a, unsigned n) { uint32_t s = 0; while (n--) s += a[n]; return s; }
int main(void) {
    /* 27 file pages and 4 ANON pages, all in use, in 32 frames; the evictor (when the game is idle: once an update) wants 3 free */
    reset(27, 4);
    for (int u = 0; u < 100; u++) {
        unsigned v = ~0u; uint32_t h, f;
        clk += 100;
        for (uint32_t p = 0; p < 31; p++) touch(p);
        if (nafree && nafree < 3 && (f = zr_reclaim_(&v, &h))) afree[nafree++] = f;
        if (v != ~0u) { fref[v] = 0; zr_store(v, 1); }   /* its compress is committed */
    }
    printf("filedrop_host: all pages in use: %u file pages dropped in 100 updates, %d disc reads\n", (unsigned)fs.drops, disc);
    CHECK(fs.drops <= 3 && zs.stored <= 3 && !disc, "%u file pages in use dropped, %u ANON pages in use stored", (unsigned)fs.drops, (unsigned)zs.stored);
    /* 8 ANON pages no longer used: they leave, for a fault too */
    reset(20, 12);
    for (int u = 0; u < 100; u++) {
        clk += 100;
        for (uint32_t p = 0; p < 24; p++) touch(p);
        while (nafree < 3) { const uint32_t f = zr_reclaim(); CHECK(f, "no victim"); if (!f) break; afree[nafree++] = f; }
    }
    CHECK(fs.drops <= 1 && sum(stored + 24, 8) >= 2 && !disc, "unused: %u drops, %u stored", (unsigned)fs.drops, (unsigned)sum(stored + 24, 8));
    /* slow updates (2 s), pages in use two over the pool, sweeps all through the update: a page used once an update is in use. The one that
     * leaves is no file page as long as others can go (by the wall clock every file page was "1 s unseen": disc reads) */
    for (int slow = 0; slow < 2; slow++) {
        reset(16, 16);
        for (uint32_t p = 0; p < 16; p++) slot[p] = 0;   /* VRAM has none of them */
        for (int u = 0; u < 60; u++) {
            use_update();
            for (uint32_t p = 0; p < 34; p++) { clk += slow ? 60 : 3; touch(p < 32 ? p : p + 8); }
        }
        printf("filedrop_host: %s updates, 2 pages over: %u file pages in use dropped, %d disc reads\n", slow ? "slow" : "quick", (unsigned)fs.drops, disc);
        CHECK(!fs.drops && !disc, "%s updates: %u drops, %d disc reads", slow ? "slow" : "quick", (unsigned)fs.drops, disc);
    }
    play = 1;
    reset(32, 0);                                        /* nothing but file pages in use */
    for (uint32_t p = 0; p < 32; p++) touch(p);
    CHECK(zr_reclaim() && fs.drops == 1, "only file pages in use: no frame");
    for (int c = 0; c < 3; c++) {                        /* 0 in VRAM, 1 the slot went, 2 a damaged copy */
        reset(8, 0);
        fdrop(3, 0); v_pst[3] = PST_DIRTIED; taken = 0;
        const uint32_t n0 = nafree;
        if (c == 1) { slot[3] = 0; lie = 1; }
        if (c == 2) dmg = 5;
        CHECK(!file_refill_(reg, 3, 0) && v_apt[3] && f_word[fidx(v_apt[3])] == 7003, "re-read %d: failed", c);
        CHECK(nafree == n0 - 1 && !irq && !refill_mtx && asked == 1 && fs.rereads == 1, "re-read %d: %u frames of %u, irq %d, lock %d, asked %d", c, (unsigned)nafree, (unsigned)n0, irq, refill_mtx, asked);
        CHECK(disc == (c == 1 || c == 2) && taken == (c == 0 ? 1u : 4u), "re-read %d: %d disc reads, %u frames taken", c, disc, (unsigned)taken);
    }
    printf("filedrop_host: %d failures\n", fails);
    return fails != 0;
}
