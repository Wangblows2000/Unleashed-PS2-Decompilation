/* see inflight.sh */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DC_STAT(x) ((void)0)
static int bad;
#define CHECK(c, ...) do { if (!(c)) { if (bad++ < 8) { printf("inflight: "); printf(__VA_ARGS__); printf("\n"); } } } while (0)
/* ---- the chip: frames up to drawn are rendered; frame_no - 1 is the last one handed over ---- */
typedef void *pvr_ptr_t;
static uint32_t frame_no = 1, drawn, dc_perf_lost, waits;
static uint32_t retired(void) { return drawn > 2 ? drawn - 2 : 0; }   /* (flip margin) */
static uint32_t ta_wait_idle(void) { waits++; drawn = frame_no - 1; return 0; }
static int ta_is_open;
#define ZQ_MAX 384
static struct { unsigned zq_wait, zq_force, pal_new; } S;
static struct { unsigned pal_full, pal_steal, clut_hit; } TS;
static struct { pvr_ptr_t p; uint32_t bytes, stamp; } zq[ZQ_MAX];
static int nzq; static uint32_t vram_zq, live;
static uint32_t blk[1 << 16];   /* block -> last frame that reads it, 0 free */
static int movie, mfree;        /* the movie's textures are read by frame `movie` */
static void pvr_mem_free(pvr_ptr_t p) {
    const uint32_t b = (uint32_t)(uintptr_t)p, f = b == 0xFFFFF ? (uint32_t)movie : blk[b];
    CHECK(f, "block %u freed twice", b); CHECK(f <= drawn || (f == frame_no && S.zq_force), "block of frame %u freed, drawn %u (frame %u)", f, drawn, frame_no);
    if (b != 0xFFFFF) { blk[b] = 0; live--; } else mfree++;
}
#include "vfree.h"
/* ---- palette ---- */
static uint32_t unit_last[64], used_by[64];
static struct { uint64_t id; uint32_t csa, ncol; int valid; uint8_t nu; uint16_t ge1, ge80; } pb[64];
static int half;                /* the 256-colour palettes use 128 entries */
static uint8_t pbm[4096];
static uint32_t pal_calls;
#define PAL_COLD 64u
#define PU(f, cpsm) ((uint8_t)((f) + 1 + ((cpsm) != 0) * 128))
enum { upl_hi = 96 }; static struct { uint8_t pu; } ub[upl_hi]; static uint64_t ub_id[upl_hi];   /* the uploads' notes of their palette, and the palette each stands for */
static void ta_pal(uint32_t u, const uint32_t *e) { (void)e; pal_calls++; CHECK(used_by[u] <= drawn, "palette unit %u written, frame %u of %u not drawn", u, used_by[u], frame_no); }
static int pal_new(uint64_t id, unsigned ncol) {
    const struct { uint32_t fmt, aux; } C_ = { 256, half ? 128 : 0 }, *C = &C_; static const uint32_t cd[256]; const uint32_t csa = 0, cpsm = (uint32_t)id & 1; const int ui = (int)(id % upl_hi), nunit = ncol != 256 ? 1 : C->aux == 128 ? 8 : 16; const unsigned ms = (unsigned)id & 4095;
    const uint32_t r = retired();
#include "pal.h"
    ub_id[ui] = id; CHECK(ub[ui].pu, "palette of upload %d not noted", ui);
    for (int i = 0; i < upl_hi; i++) if (ub[i].pu) { const int u = (ub[i].pu & 127) - 1; CHECK(pb[u].valid && pb[u].id == ub_id[i], "upload %d: its note names unit %d of another palette", i, u); }
    return best;
}
static int pal(uint64_t id, unsigned ncol) {   /* as pal_bind: a palette that is there, else pal_new */
    int u = 0;
    while (u < 64 && !(pb[u].valid && pb[u].id == id && pb[u].ncol == ncol)) u++;
    if (u == 64) u = pal_new(id, ncol);
    for (int k = 0; u >= 0 && k < pb[u].nu; k++) unit_last[u + k] = used_by[u + k] = frame_no;
    return u;
}
/* a stage: n4 palettes of 16 in every frame, one more in turn out of nt, and after 100 frames n8 of 256 behind them (a prompt). Returns the draws lost */
static unsigned stage(int n4, int nt, int n8, int h) {
    half = h;
    static uint32_t base = 1u << 20; const unsigned l0 = TS.pal_full;
    base += 4096;
    for (int f = 0; f < 400; f++, frame_no++) {
        drawn = frame_no - 2;
        for (int i = 0; i < n4; i++) pal(base + (uint32_t)i, 16);
        if (nt) pal(base + 1024 + (uint32_t)(f / 8 % nt), 16);
        for (int i = 0; i < n8 && f >= 100; i++) pal(base + 2048 + (uint32_t)i, 256);
    }
    return TS.pal_full - l0;
}
/* ---- DMA source pages ---- */
enum { DC_DMA_PVR, DC_DMA_AICA }; enum { DC_DMA_TA, DC_DMA_VRAM64, DC_DMA_VRAM32, DC_DMA_YUV }; enum { DC_DMA_FREE_SRC = 1, DC_DMA_CLEAN = 2 };
typedef uint32_t dc_dma_ticket; typedef void (*dc_dma_cb)(void *);
static struct { uint32_t issued_seq, done_seq; } eng[2]; static int inited = 1;
static struct { uint32_t rejected, reqs[2]; uint64_t wback_ns, bytes[2]; } dc_dma_stats;
static void dc_dma_init(void) {} static void run_deferred(void) {} static void engine_idle(int e) { (void)e; }
static uint64_t timer_ns_gettime64(void) { return 0; }
#define PG 65536u
static uint8_t src_[8 * PG] __attribute__((aligned(65536)));
static struct { int pinned, dirty; } pg[8];
static uint32_t sent;
static void other_thread(void) { for (int i = 0; i < 8; i++) if (!pg[i].pinned) pg[i].dirty = 1; }   /* evicts and touches again whatever may leave */
static uint32_t dc_dma_phys(const void *p, size_t *c) {
    const size_t o = (size_t)((const uint8_t *)p - src_); other_thread(); pg[o / PG].pinned = 1; *c = PG - o % PG; return (uint32_t)o;
}
static void dc_dma_wback(const void *p, size_t n) { for (size_t o = (size_t)((const uint8_t *)p - src_), e = o + n; o < e; o += 32) pg[o / PG].dirty = 0; }
static uint32_t tickets;
static dc_dma_ticket enqueue(int e, uint32_t pa, uint32_t dst, uint32_t n, int kind, int last, dc_dma_cb cb, void *arg, void *fr) {   /* draws the ticket with the last piece */
    for (uint32_t o = pa; o < pa + n; o += 32) CHECK(!pg[o / PG].dirty, "page %u sent with dirty lines", o / PG);
    sent += n;
    return last ? ++tickets : 0;
}
#include "submit.h"
/* ---- movie ---- */
typedef struct { pvr_ptr_t tex[2]; int texw, mbh; } dcmv;
static void dcmv_stop(dcmv *m) { (void)m; }
#include "destroy.h"
int main(void) {
    srand(5);
    static uint32_t nb = 1;
    for (int f = 0; f < 400; f++, frame_no++) {   /* the PVR two frames behind at most; bursts of frees overflow the queue */
        if (frame_no > 3 && drawn < frame_no - 3) drawn = frame_no - 3;
        ta_is_open = rand() & 1;
        const int n = f % 7 ? rand() % 60 : rand() % 300;
        for (int i = 0; i < n; i++) { const uint32_t b = nb++ & 0xFFFF; if (!b || blk[b]) continue; blk[b] = frame_no - (uint32_t)(rand() % 3 && frame_no > 2); live++; vfree((void *)(uintptr_t)b, 32, blk[b]); }
        CHECK((uint32_t)nzq <= live, "queue %d, blocks %u", nzq, live);
        const int np = f % 5 ? 12 : 40;
        for (int i = 0; i < np; i++) { const unsigned nc = rand() % 12 ? 16 : 256; const int u = pal_new((uint64_t)rand(), nc); if (u >= 0) for (int k = 0; k < pb[u].nu; k++) used_by[u + k] = frame_no; }
    }
    CHECK(S.zq_wait && !S.zq_force, "queue: waits %u, freed early %u", S.zq_wait, S.zq_force);
    CHECK(TS.pal_steal, "no palette unit was short");
    {   const struct { int n4, nt, n8; unsigned most; int h; } T[] = { { 37, 0, 2, 2, 1 }, { 37, 11, 2, 2, 1 }, { 30, 0, 4, 4, 1 }, { 47, 0, 2, 2, 1 }, { 12, 20, 1, 1 }, { 40, 0, 1, 1 }, { 30, 12, 1, 1 }, { 40, 7, 1, 1 }, { 47, 0, 1, 1 }, { 30, 0, 2, 2 }, { 12, 20, 3, 4 }, { 40, 0, 1, 1 }, { 60, 0, 0, 0 }, { 60, 40, 0, 0 } };
        for (unsigned i = 0; i < sizeof T / sizeof *T; i++) { const unsigned l = stage(T[i].n4, T[i].nt, T[i].n8, T[i].h); printf("inflight: %d palettes of 16 (+ 1 of %d in turn), %d of %d: %u draws lost\n", T[i].n4, T[i].nt, T[i].n8, T[i].h ? 128 : 256, l); CHECK(l <= T[i].most, "%u lost, %u at most", l, T[i].most); }
    }
    for (int i = 0; i < 200; i++) {
        memset(pg, 0, sizeof pg); for (int k = 0; k < 8; k++) pg[k].dirty = 1;
        const size_t o = (size_t)(rand() % 0x2000) * 32, n = (size_t)(1 + rand() % 0x1FFF) * 32; sent = 0;
        const uint32_t t0 = tickets, t = submit(DC_DMA_PVR, src_ + o, 0, n, DC_DMA_VRAM64, 0, NULL, NULL);
        CHECK(t == t0 + 1 && tickets == t && sent == n, "submit %zu: %u sent, ticket %u after %u (drawn %u)", n, sent, t, t0, tickets);
    }
    /* a quad of the frame being built (in the pool, or sent to a scene that streams) reads the movie's textures: freed later, and freed */
    movie = (int)frame_no; drawn = frame_no - 3;
    dcmv m = { { (void *)0xFFFFF, (void *)0xFFFFF }, 640, 30 }; dcmv_destroy(&m); CHECK(!m.tex[0] && !m.tex[1], "movie textures kept");
    CHECK(!mfree, "movie textures freed while their frame is built"); frame_no += 4; drawn = frame_no - 1; zq_reap(); CHECK(mfree == 2, "movie textures freed %d times", mfree);
    printf("inflight: queue waits %u, palette short %u (full %u), waits %u: %s\n", S.zq_wait, TS.pal_steal, TS.pal_full, waits, bad ? "FAIL" : "PASS");
    return !!bad;
}
