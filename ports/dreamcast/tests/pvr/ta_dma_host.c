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
static uint8_t ram[sizeof ta_pool + 4096];                                                /* what the DMA reads */
static uint8_t ta_whole[TA_NCHUNKS]; static uint16_t ta_chunk[3][TA_NCHUNKS];
static uint32_t *ta_wp[3], *ta_we[3], ta_cnt[3], ta_less[3], ta_opb_i[3], ta_farn[3], ta_used, ta_free = ~0u, ta_lim = TA_NCHUNKS;
static int32_t ta_farz[3];
static int ta_mode = TA_SUBMIT_DMA;
static struct { uint32_t bytes, xfers, dma_xfers, chunks, lbytes[3]; uint64_t dmawait_ns, submit_ns; } ta_cur;
static const int list_id[3] = { 0, 4, 2 };
static uint32_t *ta_entry(int l, uint32_t i) { return (uint32_t *)(void *)(ta_pool + ta_chunk[l][i >> 7] * 4096u + (i & 127) * 32); }
/* ---- the TA's input as it arrives, and as it should ---- */
#define NS (1u << 20)
static uint32_t got[NS], want[NS], ngot, nwant;
static void put(const void *line) { const uint32_t *w = line; if (w[0] >> 16 == 0x8084 || w[0] >> 16 == 0x8284 || w[0] >> 16 == 0x8484) return; /* KOS's blank header */ CHECK(w[0] == w[7], "torn line"); if (ngot < NS) got[ngot++] = w[0]; }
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
static uint32_t phys_off(const void *p);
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
static void sq_lock(void *p) { until(qt); locked = 1; }                    /* (dc_dma_sq waits) */
enum { PVR_LIST_NONE = -1, ASIC_EVT_PVR_OPAQUEDONE = 7, ASIC_EVT_PVR_TRANSDONE = 9, ASIC_EVT_PVR_PTDONE = 21 };
#define PVR_TA_INPUT 0
static uint32_t dc_perf_ta_again;
#define HOLLY_NRM 0u
static struct { size_t vtx_buf_used; int ta_busy, list_reg_open, lists_closed, lists_transferred; } pvr_state;
static int irq_disable(void) { return 0; } static void irq_restore(int o) {}
static int dc_dma_busy(int e) { return qh != qt; }
static void sq_unlock(void) { locked = 0; }
static void pvr_prim(const void *p, uint32_t n) { idle("store queues"); CHECK(locked, "store queues not locked"); for (; n; n -= 32, p = (const char *)p + 32) put(p); }
static struct { uint32_t end_bad, end_start, end_sar, end_tcr, end_len, end_early; } dc_dma_stats;
#define CHK_ENTRIES(l, p, n) ((void)0)
#define chk_list_end(l, k) ((void)0)
/* fog colour / render start of pvr_ta.c: no render runs here, ta_release may write the registers (nothing to model) */
static uint32_t ta_fogcol, fog_q;
extern void __real_pvr_begin_queued_render(void) __attribute__((weak));
static void render_regs(void) { (void)fog_q; }
static void ta_depths(int l, const ta_seg_t *s, int n, int k) {}
#define ITP_ENTRIES(p, n) ((void)0)
static void bus_free(const char *what); static void ta_sync(void);
static void guard_line(uint32_t n, const char *what, uint32_t a, uint32_t b, uint32_t c) { guards++; }
static uint32_t clip_of(uint32_t c, int i, int l) { return 0xC0000000u + c * 64 + (uint32_t)(i * 4 + l); }   /* line i of the strip that ends a clipped list */
static void ta_none(uint32_t *e, int l, uint32_t c) { for (int i = 0; i < 32; i++) e[i] = clip_of(c, i / 8, l); }
static struct { uint32_t s, n, end; } tl;   /* ta_pass.h: no lead here */
static void fog_next(void) { }                    /* (the fog table of the scene: registers only) */
#include "ta.inc"
static uint32_t phys_off(const void *p) {   /* the pool, and behind it the small pieces */
    const uint8_t *const q = p, *const m = (const uint8_t *)sm_buf;
    return q >= m && q < m + sizeof sm_buf ? (uint32_t)(sizeof ta_pool + (size_t)(q - m)) : (uint32_t)(q - ta_pool);
}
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
    const uint32_t c = ta_end_clip[l] = val & 1 ? 1u + val % 1000 : 0;      /* the list's last strip is clipped */
    if (!open) { if (c) for (int i = 0; i < 4; i++) want[nwant++] = clip_of(c, i, l); want[nwant++] = 0; }
    ta_send_list(l, sg, 2, open);
    ta_release(l);
}
static void scenes(int n, const char *what) {
    ngot = nwant = 0; now = waited = 0; qh = qt = qi = 0; val = 1; memset(ta_tks, 0, sizeof ta_tks); ta_pending = 0; memset(sm_tk, 0, sizeof sm_tk); guards = 0;
    double all = 0;
    for (int s = 0; s < n; s++) {
        const int st = rand() % 3; uint32_t left = 2000 + (uint32_t)rand() % 26000;
        for (; left; left--) {
            const int l = rand() % 16 ? st : rand() % 3;
            if (ta_wp[l] == ta_we[l] && ta_used >= ta_lim) { all += ta_cnt[st] * ns; send(st, 1); }
            entry(l);
        }
        for (int k = 0; k < 3; k++) { const int l = (st + k) % 3; if (l == st) { all += ta_cnt[l] * ns; } send(l, 0); }
        ta_used = 0; ta_free = ~0u;
    }
    until(qt);
    CHECK(ngot == nwant && !memcmp(got, want, 4u * nwant), "%s: the TA got %u lines, not %u, or others", what, ngot, nwant);
    CHECK(!guards, "%s: %d guard lines", what, guards);
    printf("ta_dma: %-34s %u lines, %u DMAs, CPU waited %.2f of %.2f ms a scene\n", what, nwant, qt, waited / 1e6 / n, nwant * ns / 1e6 / n);
}
/* ---- irq_done ---- */
static uint32_t R_SAR, R_TCR;
typedef struct { uint32_t src_pa, dst, len; uint8_t kind, last; uint32_t seq; void (*cb)(void *); void *arg, *to_free; } req_t;
#define QN 64
typedef struct { req_t q[QN]; volatile uint32_t head, tail; volatile int busy, stalled, waiters; volatile uint32_t done_seq, issued_seq; } engine_t;
static engine_t eng[2]; static void *volatile freeq[QN]; static volatile uint32_t free_head, free_tail;
enum { DCV_DMA, DCV_TASHORT }; static uint32_t dc_perf_vf[2];
#define DC_CRUMB(a, b, c) ((void)0)
static int ch2_on;                          /* CHCR2: DE 1, TE 0 */
enum { DMA_CHANNEL_2 = 2 }; static void dma_transfer_abort(int c) { CHECK(c == 2 && dc_dma_stats.end_tcr, "abort before the registers are saved"); ch2_on = 0; }
static int nstart; static void engine_start(int e) { CHECK(!ch2_on, "KOS waits for ever: channel 2 is still on"); nstart++; eng[e].busy = 1; }
static int genwait_wake_cnt(void *o, int n, int e) { return 0; } static void thd_schedule(int f) {} static int irq_inside_int(void) { return 1; }
#include "irq.inc"
static int end1(int kind, uint32_t tcr, uint32_t sar) {      /* one request ends so; 1: the queue went on */
    engine_t *E = &eng[0]; req_t *r = &E->q[E->tail++ % QN];
    memset(r, 0, sizeof *r); r->src_pa = 0x0C100000; r->len = 4096; r->kind = (uint8_t)kind; r->last = 1; r->seq = ++E->issued_seq; E->busy = 1;
    R_SAR = r->src_pa + sar; R_TCR = tcr; ch2_on = tcr != 0; dc_dma_stats.end_tcr = 0;
    irq_done((void *)0);
    CHECK(!ch2_on, "channel 2 left on: the next transfer from a thread sleeps for ever");
    return E->done_seq == r->seq && E->head == E->tail && !E->busy;
}
static void ends(void) {
    CHECK(end1(DC_DMA_TA, 5, 0) && dc_dma_stats.end_bad == 1, "first transfer short: counted, goes on");
    for (int i = 0; i < 300; i++) CHECK(end1(i & 1, 0, 0), "Flycast's end");   /* SAR2 never moves */
    CHECK(dc_dma_stats.end_bad == 1, "SAR2 at the start counted as wrong");
    CHECK(end1(DC_DMA_TA, 5, 4096 - 160) && dc_dma_stats.end_bad == 2 && dc_dma_stats.end_tcr == 5 && dc_dma_stats.end_sar == 4096 - 160, "short after 300 good ones: counted, goes on");
    {   /* short, and one more is queued: it starts, on a channel that is off */
        engine_t *E = &eng[0]; E->q[(E->tail + 1) % QN] = (req_t){ .src_pa = 0x0C200000, .len = 4096, .last = 1 };
        req_t *r = &E->q[E->tail % QN]; *r = (req_t){ .src_pa = 0x0C100000, .len = 4096, .last = 1, .seq = ++E->issued_seq }; E->q[(E->tail + 1) % QN].seq = ++E->issued_seq;
        E->tail += 2; E->busy = 1; R_SAR = r->src_pa + 64; R_TCR = 126; ch2_on = 1; dc_dma_stats.end_tcr = 0; nstart = 0;
        irq_done((void *)0);
        CHECK(nstart == 1 && E->busy && E->tail - E->head == 1 && dc_dma_stats.end_tcr == 126 && dc_dma_stats.end_sar == 64, "short with one queued: the next does not start");
        R_SAR = 0x0C200000; R_TCR = 0; ch2_on = 0; irq_done((void *)0);
        CHECK(E->head == E->tail && !E->busy && E->done_seq == E->issued_seq, "the queued one ends");
    }
    CHECK(end1(DC_DMA_VRAM64, 0, 4096) && dc_dma_stats.end_bad == 304 && dc_perf_vf[DCV_DMA] == 304, "SAR2 moves after all: those at the start count (%u)", dc_dma_stats.end_bad);
}
/* ---- ta_itp.h: a scene's strips against the bytes a TA stores for them, some of them lost ---- */
#undef ITP_ENTRIES
static uint32_t dc_perf_chk_us; static uint64_t timer_us_gettime64(void) { return 0; }
#include "ta_itp.h"
#if defined(DC_BENCH) || !defined(DC_NOSTATS)
static uint32_t E8[8 * 4000];
static void fl(uint32_t *d, float f) { memcpy(d, &f, 4); }
static void itp(void) {
    uint32_t n = 0, sum = 0, off = 0;
#define L (E8 + 8 * n)
    memset(E8, 0, sizeof E8);
    L[0] = 1u << 29; L[4] = 5; L[5] = 5; L[6] = 6; L[7] = 6; n++;                                    /* clip: 160..223 */
    static const struct { uint32_t h; int nv, vs, out, max; } T[] = {                               /* header word, vertices, bytes each, off the target / clipped */
        { 0x808C0008, 3, 24, 0, 6 }, { 0x808C0009, 8, 20, 0, 6 }, { 0x808C000C, 9, 28, 0, 6 }, { 0x808C0000, 30, 16, 0, 6 }, { 0x80800008, 5, 24, 0, 1 },
        { 0x808C0008, 9, 24, 1, 6 }, { 0x808E0008, 4, 24, 0, 6 }, { 0x808E0008, 4, 24, 2, 6 } };
    for (int r = 0; r < 20; r++) for (unsigned t = 0; t < sizeof T / sizeof *T; t++) {
        L[0] = T[t].h; n++;
        const float x0 = T[t].out == 1 ? 700 : T[t].out == 2 ? 300 : 180, y0 = 180;
        for (int v = 0; v < T[t].nv; v++) { L[0] = 0xE0000000u | (v == T[t].nv - 1 ? 1u << 28 : 0); fl(L + 1, x0 + (float)v); fl(L + 2, y0 + (v & 1 ? 9 : 0)); fl(L + 3, 1); n++; }
        uint32_t b = 0; int tri = T[t].nv - 2;
        for (; tri > 0; tri -= T[t].max) b += 12 + (uint32_t)(((tri < T[t].max ? tri : T[t].max) + 2) * T[t].vs);
        if (T[t].out) off += b; else sum += b;
    }
    static const float D[3][6] = { { 600, -100, 760, 60, 760, -100 }, { 180, 180, 190, 190, 200, 200 }, { 500, -100, 760, 160, 760, -100 } };
    for (int k = 0; k < 3; k++) {                                                                        /* past a corner, its box on the target; no area; over the corner */
        L[0] = 0x808C0008; n++;
        for (int v = 0; v < 3; v++) { L[0] = 0xE0000000u | (v == 2 ? 1u << 28 : 0); fl(L + 1, D[k][2 * v]); fl(L + 2, D[k][2 * v + 1]); fl(L + 3, 1); n++; }
        if (k == 2) sum += 12 + 3 * 24; else off += 12 + 3 * 24;
    }
    const uint32_t C[][3] = { { sum, 0, 1 }, { sum + off, 0, 1 }, { sum - 24, 1, 1 }, { 0, 0, 0 }, { 0xFFC00000u, 0, 0 } };   /* stored; short?; a reading? */
    for (unsigned c = 0; c < 5; c++) {
        ip.seen = 0; itp_open(0, 0, 1); CHECK(ip.on && !pvr_state.vtx_buf_used, "scene not taken");
        for (uint32_t i = 0; i < n; i += 100) ITP_ENTRIES(E8 + 8 * i, n - i < 100 ? n - i : 100);         /* in parts, as they are sent */
        CHECK(ip.min == sum && ip.maybe == off, "stored bytes: %u and %u, not %u and %u", ip.min, ip.maybe, sum, off);
        const uint32_t b0 = ip.bad, s0 = ip.scenes; dc_perf_vf[DCV_TASHORT] = 0;
        pvr_state.vtx_buf_used = C[c][0]; itp_open(0, 0, 0);
        CHECK(ip.bad - b0 == C[c][1] && dc_perf_vf[DCV_TASHORT] == C[c][1] && ip.scenes - s0 == C[c][2] && !ip.on, "position %u: short %u, compared %u", C[c][0], ip.bad - b0, ip.scenes - s0);
        CHECK(!C[c][1] || ip.bad_by == 24, "short by %u", ip.bad_by);
    }
    ip.seen = 1; itp_open(0, 0, 1); CHECK(!ip.on, "every scene is read");
}
#else
static void itp(void) {}
#endif
int main(void) {
    srand(3);
    ns = 160; scenes(12, "200 MB/s"); ns = 320; scenes(12, "100 MB/s"); ns = 60; scenes(12, "530 MB/s");
    ns = 3000; scenes(4, "10 MB/s"); ns = 160; cpu = 30; scenes(12, "200 MB/s, the CPU ten times as fast"); cpu = 300;
    ta_lim = 9; scenes(8, "a pool of 9 chunks"); ta_lim = TA_NCHUNKS;
    refuse = 7; scenes(12, "one DMA in 7 refused"); refuse = 0;
    ta_mode = TA_SUBMIT_SQ; scenes(4, "store queues"); ta_mode = TA_SUBMIT_DMA;
#ifndef DC_NOSTATS
    {   /* a stray write into a chunk that is on its way: the guard says so */
        guards = 0; ta_used = 0; ta_free = ~0u;
        while (ta_used < 3) entry(TA_OP);
        const ta_seg_t sg = { { 0 }, { ta_cnt[0] } }; ta_send_list(TA_OP, &sg, 1, 1); ta_release(TA_OP);
        memset(ta_pool, 1, 4096); entry(TA_OP); CHECK(guards == 1, "stray write: %d guard lines", guards);
        until(qt);
    }
#endif
    ends(); itp();
    printf("ta_dma: %s\n", bad ? "FAIL" : "PASS");
    return !!bad;
}
