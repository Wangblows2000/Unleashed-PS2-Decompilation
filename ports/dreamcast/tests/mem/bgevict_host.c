/* Host test of the background evictor's loop (src/mem/dc_vmem.c anon_evict).  TEST ONLY.
 * tests/mem/bgevict_host.sh cuts bg_yield .. anon_evict out of dc_vmem.c into build-mem/bgevict_body.inc; the clock, the codec and the
 * store are stand-ins that count.  Each thd_sleep is one wake (3 ms).  Cases: a pool in use all over (every page picked is touched while
 * it is compressed), pages the codec refuses: with 2 frames free and nobody asking for one, no more than BG_WASTE picks in BG_WAIT_MS; a
 * thread that is READY again during every compress says nothing about the page: no wait, and the last free frame is used.  Then every page
 * goes cold with the number of free frames unchanged: the reserve is filled all the same (read-ahead needs it).  Lent head slots waiting for
 * room raise the goal out of play only (bg_goal). */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <setjmp.h>
#define DC_VM_FRAME 65536u
#define BG_RESERVE 3u
#define NOWN 0xFFFFFFFFu
#define FR_REF 1u
#define FR_NZ 2u
#define FR_RR 4u
#define FR_PF 0x80u
#define PF_TTL64 8u
#define PF_MAX 2u
#define PST_NONE 0
#define PIN_MS 100u
#define NSUBB 16u
#define DC_ZR_MAXLEN 32768u
#define ZT_AB 64u
#define PE_BGCOMMIT 0
#define ZC_SLACK 48u
#define PRIO_MAX 11
enum { STATE_READY = 1 };
typedef struct { int state, prio; } kthread_t;
typedef struct { uint8_t *spi, *rti, *pst; uint32_t *apt, *anx; uint16_t *czh; } region_t;
static region_t reg[1];
#define ZN 16u
static uint32_t fown[ZN], fpin[ZN], zn = ZN; static uint8_t fref[ZN], *fnzw; static uint16_t fseen[ZN];
static uint32_t afree[64], nafree, pf_left, pf_cur, nslab, dc_lz_why, dc_lz_est, agrain = DC_VM_FRAME;
static uint8_t *apool;
static struct { uint32_t ev, cheap, sync, raced, nz, compact, zfill, yield, held; uint64_t ns; } bg;
static struct { uint32_t bg; } tfs;
static kthread_t me, game, *thd_current = &me, *bg_thd = &me;
static unsigned bg_v = ~0u; static volatile uint8_t bg_touched;
static void (*bg_mid)(unsigned v);
static int dc_lz_aborted; static int (*dc_lz_yield)(void);
static enum { COLD, HOT, READY, REFUSED, INUSE } mode;   /* INUSE: a sweep finds every page in use, no victim */
static uint32_t picks, squeezed, fails;
static jmp_buf out; static uint32_t wakes, clk = 5000, upd_n, upd_ms;   /* upd_ms: length of an update, 0 = none ever ends */
static int irq_disable(void) { return 0; }
static void irq_restore(int o) { (void)o; }
static void thd_sleep(int ms) { clk += (uint32_t)ms; if (upd_ms) upd_n = clk / upd_ms; game.state = 0; if (!wakes--) longjmp(out, 1); }
static int thd_each(int (*cb)(kthread_t *, void *), void *d) { return cb(&me, d) || cb(&game, d); }
static uint8_t clean[ZN]; static uint16_t *fjd; static int jref, jswap; static uint32_t comps;   /* bg_judge: a file page; the codec refuses; the page goes meanwhile */
static int ffile(unsigned i) { return fown[i] != NOWN && clean[i]; }
static uint32_t frames_free(void) { return nafree; }
static uint32_t anon_frame_raw(void) { return nafree ? afree[--nafree] : 0; }
static int kept_frame(void) { return 0; }
static int in_play = 1;
static int play_raw(void) { return in_play; }
static uint32_t zr_reclaim(void) { squeezed++; return 0x100000u; }
static uint32_t zr_reclaim_(unsigned *v, uint32_t *h) { if (mode == INUSE) { picks++; return 0; } *v = picks++ % ZN; *h = 1; fref[*v] = 0; return 0; }
static uint16_t use64(void) { return 0; }
static uint32_t now_ms(void) { return clk; }
static uint64_t timer_ns_gettime64(void) { return 0; }
static uint32_t dc_zr_free_blocks(void) { return 0; }
static int dc_zr_compact(void) { return 0; }
static uint32_t dc_zr_reap(void) { return 0; }
static void anon_used_update(void) {}
static int sp_compact(void) { return 0; }
static int sp_ok(const region_t *r, uint32_t p) { (void)r; (void)p; return 0; }
static int sp_prefetch(region_t *r, uint32_t p) { (void)r; (void)p; return 0; }
static int rt_restore(region_t *r, uint32_t p, int a, int b) { (void)r; (void)p; (void)a; (void)b; return 0; }
static int zr_restore(region_t *r, uint32_t p, int a, int b) { (void)r; (void)p; (void)a; (void)b; return 0; }
static int fdropped(const region_t *r, uint32_t p) { (void)r; (void)p; return 0; }
static void fforget(region_t *r, uint32_t p) { (void)r; (void)p; }
static void xc_free(region_t *r, uint32_t p) { (void)r; (void)p; }
static void fhash_ab(uint32_t f, uint32_t *ab) { (void)f; (void)ab; }
static uint32_t ab_hash(const uint32_t *ab, void *x) { (void)ab; (void)x; return 1; }
static uint32_t pt_make_to(uint32_t f, uint32_t m, uint32_t *ab, uint8_t *d, uint32_t n, int s) { (void)f; (void)m; (void)ab; (void)d; (void)n; (void)s; return 0; }
static void pev_add(region_t *r, uint32_t p, int e, int x) { (void)r; (void)p; (void)e; (void)x; }
static void tlb_flush_dyn(void) {}
static uint32_t polls;                                    /* of one compress: 8 pieces */
static uint32_t dc_lz_compress(const uint8_t *s, uint8_t *d, uint32_t n) {
    (void)s; (void)d; (void)n; comps++;
    for (int k = 0; k < 8; k++) {
        if (k == 2 && jswap) { jswap = 0; fown[0] += 100; }
        if (k == 2 && mode == HOT) bg_touched = 1;
        if (k == 2 && mode == READY) game.state = STATE_READY;
        polls++;
        if (dc_lz_yield && dc_lz_yield()) { dc_lz_aborted = 1; return 0; }
    }
    return jref ? 0 : 1000;
}
static int zr_store_p(unsigned v, int k, uint8_t *b, uint32_t len, const uint32_t *ab, int sp) {
    (void)k; (void)b; (void)len; (void)ab; (void)sp;
    if (mode == REFUSED) return 0;
    fown[v] = v; afree[nafree++] = 0x200000u;            /* the page leaves its frame (another page takes it over in the test) */
    return 1;
}
#include "bgevict_body.inc"
static void run(uint32_t n) { wakes = n; if (!setjmp(out)) anon_evict(NULL); }
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); fails++; } } while (0)
static void start(int m, uint32_t ff) { memset(&bg, 0, sizeof bg); mode = m; nafree = ff; for (uint32_t k = 0; k < ff; k++) afree[k] = 0x300000u; picks = polls = 0; bg_wn = 0; bg_wff = 0; bg_wms = 0; for (unsigned i = 0; i < ZN; i++) fown[i] = i; }
int main(void) {
    static const char *const nm[] = { "cold", "hot", "ready", "refused" };
    upd_ms = 1; me.prio = PRIO_MAX; game.prio = 10;
    start(COLD, 1); run(100);
    CHECK(nafree == BG_RESERVE && bg.ev == 2 && !bg.held, "cold: free %u, stored %u, waits %u", nafree, bg.ev, bg.held);
    bg_lent = 1; start(COLD, 1); run(100);                /* lent slots wait for room: only out of play is more set free */
    CHECK(nafree == BG_RESERVE, "lent, in play: free %u", nafree);
    in_play = 0; run(100);
    CHECK(nafree == BG_RESERVE + BG_LENT, "lent, out of play: free %u", nafree);
    bg_lent = 0; nafree = 2; run(100);
    CHECK(nafree == BG_RESERVE, "none lent, out of play: free %u", nafree);
    in_play = 1;
    for (int m = HOT; m <= REFUSED; m++) {
        start(m, 2); run(1000);                           /* 3 s */
        const uint32_t max = (3000 / BG_WAIT_MS + 1) * BG_WASTE;
        if (m == READY) CHECK(!bg.held && bg.yield >= 1000 && nafree == 2, "ready: waited %u, free %u", bg.held, nafree);
        else CHECK(picks <= max && picks >= max / 2 && nafree == 2, "%s: %u picks in 3 s (want at most %u), free %u", nm[m], picks, max, nafree);
        if (m == HOT) CHECK(polls <= 3 * picks, "hot: a touched page compressed on (%u pieces for %u picks)", polls, picks);
        mode = COLD; run(1 + BG_WAIT_MS / 3);
        CHECK(nafree == BG_RESERVE, "%s, then cold: free %u", nm[m], nafree);
        start(m, 2); run(20);
        const uint32_t p0 = picks;
        nafree--; run(20);                                /* a fault takes a frame */
        if (m == READY) CHECK(bg.ev >= 1 && nafree >= 2, "ready: the last free frame waits (stored %u, free %u)", bg.ev, nafree);
        else CHECK(p0 == BG_WASTE && picks == p0 + BG_WASTE, "%s: %u picks, %u after a frame went (want %u each)", nm[m], p0, picks - p0, BG_WASTE);
    }
    upd_ms = 2000;                                        /* updates of 2 s: whatever is in use is used once in each */
    for (int m = HOT; m <= REFUSED; m += REFUSED - HOT) {
        start(m, 2); run(4000);                           /* 12 s, 6 updates */
        CHECK(picks <= 8 * BG_WASTE && picks >= 5 * BG_WASTE && nafree == 2, "%s, updates of 2 s: %u picks in 6 updates (want %u each), free %u", nm[m], picks, BG_WASTE, nafree);
    }
    start(INUSE, 2); run(4000);
    CHECK(picks >= 5 && picks <= 8 && nafree == 2, "every page in use, updates of 2 s: %u sweeps in 6 updates (want one each)", picks);
    upd_ms = 1;
    start(HOT, 0); run(10);
    CHECK(squeezed > 0, "no frame at all: nothing stored");
    {   /* verdicts ahead: out of play, reserve full */
        static uint16_t jd[ZN]; static uint8_t why[ZN];
        fjd = jd; fnzw = why; memset(clean, 1, ZN); clean[5] = 0; dc_lz_est = 40;
#define JSTART(r) do { start(COLD, BG_RESERVE); memset(jd, 0, sizeof jd); memset(fref, 0, ZN); for (unsigned q = 0; q < ZN; q++) fown[q] = q; jref = r; comps = 0; jd_hand = 0; } while (0)
        unsigned nz = 0;
        JSTART(1); in_play = 1; run(50);
        CHECK(!comps, "in play: %u judged", comps);
        in_play = 0; run(50);
        for (unsigned q = 0; q < ZN; q++) nz += (fref[q] & FR_NZ) != 0;
        CHECK(nz == ZN - 1 && !(fref[5] & FR_NZ) && comps == ZN - 1 && nafree == BG_RESERVE && why[0] == 42, "refused: %u marked, %u compressed, free %u", nz, comps, nafree);
        JSTART(0); run(50);
        for (unsigned q = nz = 0; q < ZN; q++) nz += (fref[q] & FR_NZ) != 0;
        CHECK(!nz && comps == ZN - 1 && nafree == BG_RESERVE && !picks, "fits: %u marked, %u compressed (want each once), free %u", nz, comps, nafree);
        fown[3] = 77; run(50);
        CHECK(comps == ZN, "a new page in a frame: %u compressed", comps);
        JSTART(1); jswap = 1; run(1);
        CHECK(comps > 1 && jd[0] == 101 && nafree == BG_RESERVE, "page gone meanwhile: judged as %u", jd[0]);
        JSTART(1); mode = READY; run(50);
        for (unsigned q = nz = 0; q < ZN; q++) nz += (fref[q] & FR_NZ) != 0;
        CHECK(!nz && nafree == BG_RESERVE, "aborted: %u marked, free %u", nz, nafree);
        in_play = 1; fjd = NULL;
    }
    printf("bgevict_host: %u failures\n", fails);
    return fails != 0;
}
