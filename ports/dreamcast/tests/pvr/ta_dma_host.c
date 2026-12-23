/* see ta_dma.sh */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef DC_NOSTATS
#define DC_STAT(x) do { x; } while (0)
#else
#define DC_STAT(x) ((void)0)
#endif
#define DC_STAT_NS() 0
static int bad, guards;
#define CHECK(c, ...) do { if (!(c) && bad++ < 8) { printf("ta_dma: "); printf(__VA_ARGS__); printf("\n"); } } while (0)
enum { TA_OP, TA_PT, TA_TR, TA_NLISTS };
#define TA_CHUNK_SHIFT 7
#define TA_CHUNK 128u
#define TA_NCHUNKS 32
enum { TA_SUBMIT_DMA, TA_SUBMIT_SQ };
typedef struct { uint32_t s[3], e[3], ls[3], le[3]; } ta_seg_t;
static uint8_t ta_pool[TA_NCHUNKS * TA_CHUNK * 32] __attribute__((aligned(4096)));   /* as the CPU sees it: through its cache */
static uint8_t ram[sizeof ta_pool];                                                  /* what the DMA reads */
static uint16_t ta_chunk[3][TA_NCHUNKS], ta_freec[TA_NCHUNKS];
static uint32_t *ta_wp[3], *ta_we[3], ta_cnt[3], ta_less[3], ta_opb_i[3], ta_used, ta_nfree, ta_lim = TA_NCHUNKS;
static int ta_mode = TA_SUBMIT_DMA;
static struct { uint32_t bytes, xfers, dma_xfers, lbytes[3]; uint64_t dmawait_ns, submit_ns; } ta_cur;
static const int list_id[3] = { 0, 4, 2 };
static uint32_t *ta_entry(int l, uint32_t i) { return (uint32_t *)(void *)(ta_pool + ta_chunk[l][i >> 7] * 4096u + (i & 127) * 32); }
/* ---- the TA's input as it arrives, and as it should ---- */
#define NS (1u << 20)
static uint32_t got[NS], want[NS], ngot, nwant;
static void put(const void *line) { const uint32_t *w = line; CHECK(w[0] == w[7], "torn line"); if (ngot < NS) got[ngot++] = w[0]; }
/* ---- the DMA: one 32-byte line every `ns` ---- */
typedef uint32_t dc_dma_ticket;
enum { DC_DMA_PVR, DC_DMA_AICA }; enum { DC_DMA_TA, DC_DMA_VRAM64, DC_DMA_VRAM32, DC_DMA_YUV }; enum { DC_DMA_FREE_SRC = 1, DC_DMA_CLEAN = 2 };
static struct { uint32_t off, n; } q[1 << 16]; static uint32_t qh, qt, qi;
static double now, next_line, waited; static double ns = 160;
static void run(double t) {
    while (qh != qt && next_line <= t) {
        put(ram + q[qh].off + 32 * qi); next_line += ns;
        if (++qi == q[qh].n) { qi = 0; qh++; next_line += 2000; }          /* the interrupt that starts the next one */
    }
    now = t;
}
static void until(uint32_t t) { const double t0 = now; while (qh < t) run(next_line > now ? next_line : now); waited += now - t0; }
static uint32_t phys_off(const void *p) { return (uint32_t)((const uint8_t *)p - ta_pool); }
static void dc_dma_wback(const void *p, size_t n) { memcpy(ram + phys_off(p), p, n); }
static int refuse;
static dc_dma_ticket dc_dma_pvr(const void *src, uint32_t dst, size_t len, int kind, unsigned flags, void *cb, void *arg) {
    CHECK(kind == DC_DMA_TA && len && !(len & 31) && !((uintptr_t)src & 31), "bad transfer");
    if (refuse && rand() % refuse == 0) return 0;
    if (!(flags & DC_DMA_CLEAN)) dc_dma_wback(src, len);
    if (qh == qt) next_line = now + 1000;
    q[qt].off = phys_off(src); q[qt].n = (uint32_t)len / 32; qt++;
    return qt;                              /* done when qh has reached it */
}
static void dc_dma_wait(int e, dc_dma_ticket t) { until(t); }
static dc_dma_ticket dc_dma_last(int e) { return qt; }
static int dc_dma_ta_busy(void) { return qh != qt; }
static void dc_dma_fifo(void) {}
/* ---- KOS: store queues ---- */
static int locked;
static void idle(const char *w) { CHECK(qh == qt, "%s beside a DMA", w); }
static void pvr_list_begin(int l) { until(qt); locked = 1; }               /* sq_lock: dc_dma_sq waits */
static void sq_unlock(void) { locked = 0; }
static void pvr_prim(const void *p, uint32_t n) { idle("store queues"); CHECK(locked, "store queues not locked"); for (; n; n -= 32, p = (const char *)p + 32) put(p); }
static void pvr_list_finish(void) { static const uint32_t end[8]; idle("end of list"); put(end); locked = 0; }
#define CHK_ENTRIES(l, p, n) ((void)0)
#define chk_list_end(l, k) ((void)0)
static void ta_depths(int l, const ta_seg_t *s, int n, int k) {}
static void bus_free(const char *what); static void ta_sync(void);
static void guard_line(uint32_t n, const char *what, uint32_t a, uint32_t b, uint32_t c) { guards++; }
#include "ta.inc"
/* ---- the game: strips into three lists; a list goes when the pool is full ---- */
static uint32_t val = 1, base[3];
static uint32_t cpu = 300;                  /* ns an entry */
static void entry(int l) {
    if (ta_wp[l] == ta_we[l]) CHECK(ta_grow(l), "no chunk");
    uint32_t *d = ta_wp[l]; const uint32_t v = val++;
    for (int k = 0; k < 8; k++) d[k] = v;
    if (rand() & 1) memcpy(ram + phys_off(d), d, 32);                      /* the cache may write a line back at any time */
    ta_wp[l] = d + 8; ta_cnt[l]++;
    run(now + rand() % (2 * cpu));
}
static void send(int l, int open) {
    ta_seg_t sg[3]; memset(sg, 0, sizeof sg);
    /* in up to three parts, sometimes with some entries left out (a scene that was dropped) */
    uint32_t n = ta_cnt[l], a = n > 6 ? (uint32_t)rand() % (n / 2) : 0, b = a + (n > 6 && rand() % 3 == 0 ? 1 + (uint32_t)rand() % 3 : 0);
    sg[0].e[l] = a; sg[1].s[l] = b; sg[1].e[l] = n;
    for (uint32_t i = 0; i < n; i++) if (i < a || i >= b) want[nwant++] = *ta_entry(l, i);
    if (!open) want[nwant++] = 0;
    ta_send_list(l, sg, 2, open);
    ta_release(l);
}
static void scenes(int n, const char *what) {
    ngot = nwant = 0; now = waited = 0; qh = qt = qi = 0; val = 1; memset(ta_tk, 0, sizeof ta_tk); ta_pending = 0; guards = 0;
    double all = 0;
    for (int s = 0; s < n; s++) {
        const int st = rand() % 3; uint32_t left = 2000 + (uint32_t)rand() % 26000;
        for (; left; left--) {
            const int l = rand() % 16 ? st : rand() % 3;
            if (ta_wp[l] == ta_we[l] && ta_used - ta_nfree >= ta_lim) { all += ta_cnt[st] * ns; send(st, 1); }
            entry(l);
        }
        for (int k = 0; k < 3; k++) { const int l = (st + k) % 3; if (l == st) { all += ta_cnt[l] * ns; } send(l, 0); }
        idle("scene end");
        ta_used = ta_nfree = 0;
    }
    until(qt);
    CHECK(ngot == nwant && !memcmp(got, want, 4u * nwant), "%s: the TA got %u lines, not %u, or others", what, ngot, nwant);
    CHECK(!guards, "%s: %d guard lines", what, guards);
    printf("ta_dma: %-34s %u lines, %u DMAs, CPU waited %.2f of %.2f ms a scene\n", what, nwant, qt, waited / 1e6 / n, nwant * ns / 1e6 / n);
}
/* ---- irq_done ---- */
static uint32_t R_SAR, R_TCR, ISTERR;
typedef struct { uint32_t src_pa, dst, len; uint8_t kind, last; uint32_t seq; void (*cb)(void *); void *arg, *to_free; } req_t;
#define QN 64
typedef struct { req_t q[QN]; volatile uint32_t head, tail; volatile int busy, stalled; volatile uint32_t done_seq, issued_seq; } engine_t;
static engine_t eng[2]; static void *volatile freeq[QN]; static volatile uint32_t free_head, free_tail;
static struct { uint32_t end_bad, end_start, end_sar, end_tcr, end_len, end_err, err_out; } dc_dma_stats;
enum { DCV_DMA }; static uint32_t dc_perf_vf[1];
#define DC_CRUMB(a, b, c) ((void)0)
static void engine_start(int e) { eng[e].busy = 1; }
static int genwait_wake_cnt(void *o, int n, int e) { return 0; } static void thd_schedule(int f) {}
#include "irq.inc"
static int end1(int kind, uint32_t tcr, uint32_t err, uint32_t sar) {      /* one request ends so; 1: the queue went on */
    engine_t *E = &eng[0]; req_t *r = &E->q[E->tail++ % QN];
    memset(r, 0, sizeof *r); r->src_pa = 0x0C100000; r->len = 4096; r->kind = (uint8_t)kind; r->last = 1; r->seq = ++E->issued_seq; E->busy = 1;
    R_SAR = r->src_pa + sar; R_TCR = tcr; ISTERR = err;
    irq_done((void *)0);
    const int on = E->done_seq == r->seq && E->head == E->tail;
    if (!on) { CHECK(E->busy, "stopped, but not busy"); E->head = E->tail; E->done_seq = E->issued_seq; dma_stop = 0; }
    return on;
}
static void ends(void) {
    CHECK(end1(DC_DMA_TA, 5, 0, 0) && dc_dma_stats.end_bad == 1, "first transfers: counted, not stopped");
    for (int i = 0; i < 300; i++) CHECK(end1(i & 1, 0, 0, 0), "Flycast's end");   /* SAR2 never moves */
    CHECK(dc_dma_stats.end_bad == 1, "SAR2 at the start counted as wrong");
    CHECK(!end1(DC_DMA_TA, 5, 0, 4096 - 160), "TCR2 not 0: goes on");
    CHECK(!end1(DC_DMA_TA, 0, 0x20, 4096), "TA FIFO overflow: goes on");
    CHECK(!end1(DC_DMA_TA, 0, 0x10, 4096), "illegal parameter: goes on");
    CHECK(end1(DC_DMA_VRAM64, 0, 0x20, 4096), "TA error during a texture upload: stopped");
    CHECK(end1(DC_DMA_TA, 0, 0xC, 4096), "TA buffer limits are not the transfer's fault");
}
int main(void) {
    srand(3);
    ns = 160; scenes(12, "200 MB/s"); ns = 320; scenes(12, "100 MB/s"); ns = 60; scenes(12, "530 MB/s");
    ns = 3000; scenes(4, "10 MB/s"); ns = 160; cpu = 30; scenes(12, "200 MB/s, the CPU ten times as fast"); cpu = 300;
    ta_lim = 9; scenes(8, "a pool of 9 chunks"); ta_lim = TA_NCHUNKS;
    refuse = 7; scenes(12, "one DMA in 7 refused"); refuse = 0;
    ta_mode = TA_SUBMIT_SQ; scenes(4, "store queues"); ta_mode = TA_SUBMIT_DMA;
#ifndef DC_NOSTATS
    {   /* a stray write into a chunk that is on its way: the guard says so */
        guards = 0; ta_used = ta_nfree = 0; pvr_list_begin(0);
        while (ta_used < 3) entry(TA_OP);
        const ta_seg_t sg = { { 0 }, { ta_cnt[0] } }; ta_send_list(TA_OP, &sg, 1, 1); ta_release(TA_OP);
        memset(ta_pool, 1, 4096); entry(TA_OP); CHECK(guards == 1, "stray write: %d guard lines", guards);
        until(qt);
    }
#endif
    ends();
    printf("ta_dma: %s\n", bad ? "FAIL" : "PASS");
    return !!bad;
}
