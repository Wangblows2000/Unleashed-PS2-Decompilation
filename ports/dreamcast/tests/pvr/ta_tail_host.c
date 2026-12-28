/* see ta_tail.sh */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define HW __attribute__((no_sanitize_coverage))
static int bad; static const char *what = "";
#define CHECK(c, ...) do { if (!(c) && bad++ < 12) { printf("ta_tail: %s: ", what); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define DC_STAT(x) ((void)0)
#define DC_STAT_NS() 0
#define DC_CRUMB(a, b, c) ((void)0)
#define DC_HW_NAME(a, b) ((void)0)
#define BIT(n) (1u << (n))
/* ================================================================ the machine */
enum { ASIC_EVT_PVR_RENDERDONE_TSP = 2, ASIC_EVT_PVR_VBLANK_BEGIN = 3, ASIC_EVT_PVR_OPAQUEDONE = 7, ASIC_EVT_PVR_OPAQUEMODDONE, ASIC_EVT_PVR_TRANSDONE, ASIC_EVT_PVR_TRANSMODDONE,
       ASIC_EVT_PVR_DMA = 0x13, ASIC_EVT_PVR_PTDONE = 0x15, ASIC_EVT_PVR_ISP_OUTOFMEM = 0x200, ASIC_EVT_PVR_STRIP_HALT, ASIC_EVT_PVR_PARAM_OUTOFMEM, ASIC_EVT_PVR_OPB_OUTOFMEM,
       ASIC_EVT_PVR_TA_INPUT_ERR, ASIC_EVT_PVR_TA_INPUT_OVERFLOW, ASIC_IRQ_DEFAULT = 0 };
typedef void (*hdl_t)(uint32_t, void *); typedef struct { hdl_t hdl; void *data; } asic_evt_handler_entry_t;
typedef int irq_mask_t;
static volatile uint32_t CH2_SAR, CH2_DAR, CH2_TCR, CH2_CHCR, C2DSTAT, C2DLEN, C2DST, ISTNRM;
#define TA_FREE 8u
#define FIFO_STATUS 0u
#define FIFO_SH4 1u
#define HOLLY_NRM ISTNRM
static uint64_t now;                        /* ns */
static uint32_t emask = 1u << 2 | 1u << 3 | 1u << 7 | 1u << 9 | 1u << 0x13 | 1u << 0x15;
static int ioff, inirq;
static asic_evt_handler_entry_t c2d_h;
static uint64_t line_ns = 160;
/* RAM as the DMA sees it (behind the cache), three areas by physical address */
#define A_POOL 0x0C100000u
#define A_SMALL 0x0C200000u
#define A_UP 0x0C300000u
static uint8_t ram[3][32 * 4096] __attribute__((aligned(4096)));
static HW uint8_t *ram_at(uint32_t pa) { const uint32_t a = (pa >> 20) - 0xC1; CHECK(a < 3 && (pa & 0xFFFFF) < sizeof ram[0], "DMA from %x", pa); return ram[a % 3] + (pa & 0x1FFFF); }
/* what the TA gets, and what it should */
#define NL 60000
static uint32_t got[NL], want[NL], ngot, nwant; static int open_l = -1; static uint32_t ended;
static struct { uint64_t t; uint32_t bits; } evq[16]; static int nev;    /* events on their way */
static uint32_t ups_sent, ups_seen, up_need[256], renders, sc_open; static uint64_t rend_end, next_vb;
/* faults: the n-th end of a transfer / of a list */
static int f_lost = -1, f_twice = -1, f_late = -1, f_cut = -1, f_llate = -1; static uint32_t n_dma, n_lend, n_cutl; static int garbled;
static HW void ev(uint64_t t, uint32_t bits) { CHECK(nev < 16, "event queue"); if (nev < 16) { evq[nev].t = t; evq[nev++].bits = bits; } }
#define CLIP_LINE VAL(2, 0x7FFFFF)
#define VAL(l, v) (0x20000000u | (uint32_t)(l) << 24 | (v))
static HW void ta_line(const uint32_t *w, int dma) {
    if (!w[0]) {
        if (dma && f_cut >= 0 && (int)n_cutl++ == f_cut) { garbled = 1; return; }     /* the FIFO loses it */
        CHECK(open_l >= 0, "an end with no list open");
        const uint32_t l = (uint32_t)(open_l < 0 ? 0 : open_l); open_l = -1;
        CHECK(!(ended >> l & 1), "list %u ends twice in a scene", l);
        ended |= 1u << l;
        if (ngot < NL) got[ngot++] = 0x5E000000u | l;
        ev(now + ((int)n_lend++ == f_llate ? 3000000 : 300), 1u << (l == 0 ? 7 : l == 4 ? 21 : 9));
        return;
    }
    if (w[0] >> 29 == 4) { if (open_l < 0) { open_l = w[0] >> 24 & 7; CHECK(!(ended >> open_l & 1), "list %d opened again", open_l); } return; }     /* a header: its list if none is open */
    CHECK(w[0] == w[7], "torn line %x %x", w[0], w[7]);
    CHECK(open_l >= 0 || w[0] == CLIP_LINE, "entries with no list open");
    if (ngot < NL) got[ngot++] = w[0];
}
static int hw_on; static uint32_t h_sar, h_left; static uint64_t h_next;
static HW void hw(void) {                       /* up to `now` */
    if (C2DST && !hw_on) {
        CHECK((CH2_CHCR & 1) && CH2_TCR * 32 == C2DLEN, "start without the DMAC");
        hw_on = 1; h_sar = CH2_SAR; h_left = CH2_TCR; h_next = now + 500;
    }
    while (hw_on && h_next <= now) {
        if (h_left) {
            const uint8_t *p = ram_at(h_sar);
            if (C2DSTAT == 0x10000000u) ta_line((const uint32_t *)(const void *)p, 1);
            h_sar += 32; h_left--; h_next += line_ns;
            CH2_SAR = h_sar; CH2_TCR = h_left;
            continue;
        }
        CH2_CHCR |= 2; C2DST = 0; hw_on = 0;
        if (C2DSTAT != 0x10000000u) ups_seen++;
        const int k = (int)n_dma++;
        if (k == f_late) ev(now + 2000000, 1u << 0x13);
        else if (k != f_lost) ISTNRM |= 1u << 0x13;
        if (k == f_twice) ev(now + 1500, 1u << 0x13);      /* once more, the next request running by then */
    }
    for (int i = 0; i < nev;) if (evq[i].t <= now) { ISTNRM |= evq[i].bits; evq[i] = evq[--nev]; } else i++;
    if (rend_end && rend_end <= now) { rend_end = 0; ISTNRM |= 1u << 2; }
    while (next_vb <= now) { next_vb += 16600000; ISTNRM |= 1u << 3; }
}
static HW void hw_ack(uint32_t b) { ISTNRM &= ~b; }
static void pvr_int_handler(uint32_t code, void *data); static void vblank(void);
static HW void irqs(void) {
    if (ioff || inirq || !(ISTNRM & emask)) return;
    inirq = ioff = 1;
    const uint32_t n = ISTNRM; ISTNRM = 0;                 /* the dispatcher takes all bits, masked or not, from the low end */
    for (int i = 0; i < 32; i++) if (n >> i & 1) { if (i == 0x13) c2d_h.hdl(0x13, c2d_h.data); else if (i == 3) vblank(); else pvr_int_handler((uint32_t)i, NULL); }
    inirq = ioff = 0;
}
static HW void hang(void) { if (now > 3000000000ull) { printf("ta_tail: %s: hangs: FAIL\n", what); exit(1); } }
static uint64_t skip_to, blocks;               /* the machine stands still until this block of the code */
static uint32_t cpu_ns = 20;
HW void __sanitizer_cov_trace_pc(void) {
    blocks++;
    now += cpu_ns; hang();
    if (blocks < skip_to) return;
    hw(); irqs();
}
static HW irq_mask_t irq_disable(void) { const int o = ioff; ioff = 1; return o; }
static HW void irq_restore(irq_mask_t o) { ioff = o; if (!o) irqs(); }
static HW int irq_inside_int(void) { return inirq; }
/* sleep: time runs, interrupts are taken */
static const void *slept; static int woken;
static HW int genwait_wait(void *o, const char *w, int ms) {
    CHECK(!inirq, "%s: asleep in an interrupt", w);
    const uint64_t e = now + (uint64_t)ms * 1000000u; const int was = ioff;
    slept = o; woken = 0; skip_to = 0;
    ioff = 0;
    while (!woken && now < e) { now += 200; hw(); irqs(); }
    hang();
    slept = NULL; ioff = was;
    return woken ? 0 : -1;
}
static HW void wake(const void *o) { if (slept == o) woken = 1; }
#define genwait_wake_all(o) wake(o)
static HW int genwait_wake_cnt(void *o, int n, int e) { const int r = slept == o; wake(o); return r; }
static void thd_schedule(int f) { }
typedef struct kthread kthread_t; static kthread_t *thd_get_current(void) { return (kthread_t *)8; } static void thd_pass(void) {}
static HW uint64_t timer_ns_gettime64(void) { return now; } static HW uint64_t timer_us_gettime64(void) { return now / 1000; }
static HW void asic_evt_enable(int e, int l) { if (e < 32) emask |= 1u << e; } static HW void asic_evt_disable(int e, int l) { if (e < 32) emask &= ~(1u << e); }
static HW asic_evt_handler_entry_t asic_evt_set_handler(int e, hdl_t h, void *d) {
    asic_evt_handler_entry_t o = { (hdl_t)1, 0 };
    if (e == ASIC_EVT_PVR_DMA) c2d_h = (asic_evt_handler_entry_t){ h, d };
    return o;
}
enum { DMA_CHANNEL_2 = 2 }; static HW void dma_transfer_abort(int c) { CH2_CHCR &= ~1u; }
/* ================================================================ src/dma/dc_dma.c */
typedef uint32_t dc_dma_ticket; typedef void (*dc_dma_cb)(void *);
enum { DC_DMA_PVR, DC_DMA_AICA, DC_DMA_NENGINES }; enum { DC_DMA_TA, DC_DMA_VRAM64, DC_DMA_VRAM32, DC_DMA_YUV }; enum { DC_DMA_FREE_SRC = 1, DC_DMA_CLEAN = 2 };
enum { DCW_TA, DCW_UPL, DCW_REND, DCW_FLIP }; enum { DCV_DMA }; enum { DCP_AICA };
typedef int pvr_dma_type_t; enum { PVR_DMA_TA, PVR_DMA_VRAM64, PVR_DMA_VRAM32, PVR_DMA_YUV };
enum { DCT_POOL, DCT_REG, DCT_OPEN }; static uint32_t dc_perf_ta_again; static uint32_t dc_perf_vf[4], dc_perf_fifo, dc_perf_rtmo; static uint64_t w_us[4];
static HW void dc_perf_pvr(int k, uint32_t us) { w_us[k] += us; } static void dc_perf_add(int k, uint32_t us) {}
#include "st.inc"
static dc_dma_stats_t dc_dma_stats;
static int pvr_dma_transfer(const void *s, uint32_t d, uint32_t n, int k, int b, void (*cb)(void *), void *a) { CHECK(0, "KOS's transfer used"); return -1; }
static int spu_dma_transfer(void *s, uint32_t d, uint32_t n, int b, void (*cb)(void *), void *a) { return -1; }
static void g2_dma_init(void) {} static void spu_memload(uint32_t d, const void *s, size_t n) {}
static uint8_t ta_pool[32 * 4096] __attribute__((aligned(4096))), up_src[4096 * 8] __attribute__((aligned(4096)));
static uint32_t phys(const void *p);
static int refuse;
static HW uint32_t dc_dma_phys(const void *p, size_t *c) { *c = 1 << 17; return refuse && rand() % refuse == 0 ? 0xFFFFFFFFu : phys(p); }
static HW void dc_dma_wback(const void *p, size_t n) { for (size_t i = 0; i < n; i += 32) memcpy(ram_at(phys((const char *)p + i)), (const char *)p + i, 32); }
static int sq_held; static void sq_lock(void *p); static void sq_unlock(void) { sq_held = 0; }
void dc_dma_sq(uint32_t pa);
#include "dma.inc"
static void sq_lock(void *p) { CHECK(!sq_held, "store queues locked twice"); dc_dma_sq((uint32_t)(uintptr_t)p); sq_held = 1; }
/* ================================================================ KOS */
typedef void *pvr_ptr_t; typedef int pvr_list_t; enum { PVR_LIST_OP_POLY, PVR_LIST_OP_MOD, PVR_LIST_TR_POLY, PVR_LIST_TR_MOD, PVR_LIST_PT_POLY, PVR_LIST_NONE = -1 };
#define PVR_TA_INPUT 0x10000000u
static volatile struct { int ta_busy, render_busy, render_completed, lists_enabled, lists_transferred, lists_closed, list_reg_open, ta_checked_ready, curr_to_texture, next_to_texture, was_to_texture,
                ta_target, vbuf_doublebuf, to_txr_rp, next_to_txr_rp, to_txr_w, next_to_txr_w, to_txr_h, next_to_txr_h, to_txr_stride_px, next_to_txr_stride_px, to_txr_addr, next_to_txr_addr;
                uint64_t rnd_start_time, rnd_last_len; struct { uint32_t tile_matrix; } ta_buffers[2]; } pvr_state;
enum { PVR_SYNC_RNDSTART, PVR_SYNC_RNDDONE, PVR_SYNC_REGDONE }; static void pvr_sync_stats(int e) {}
#define dbglog(...) ((void)0)
#define DBG_SOURCE(x) 0
#define PVR_GET(r) 0ul
static uint32_t fog_q, ta_fogcol, fog_seen[256];
static HW void pvr_begin_queued_render(void) {
    CHECK(ioff, "render started with interrupts on");
    CHECK(!rend_end, "render started beside another"); CHECK(open_l < 0 && ended == 0x15, "render of a scene whose lists have not all ended (%x)", ended);
    CHECK(ups_seen >= up_need[renders % 256], "render before the scene's textures are there"); CHECK(fog_q == fog_seen[renders % 256], "render with another scene's fog");
    renders++; rend_end = now + 3000000;
}
static HW void pvr_sync_reg_buffer(void) { CHECK(!(hw_on && C2DSTAT == 0x10000000u && h_left), "TA_LIST_INIT beside a TA transfer"); ended = 0; open_l = -1; }
#include "irq.inc"
static HW void vblank(void) { if (pvr_state.render_completed) pvr_state.render_completed = 0; pvr_render_lists(); }
static int pvr_wait_ready(void) { const int o = irq_disable(); int t = 0; if (pvr_state.ta_busy) t = genwait_wait((void *)&pvr_state.ta_busy, "ready", 100); irq_restore(o); return t; }
static int pvr_wait_render_done(void) { const int o = irq_disable(); int t = 0; if (pvr_state.render_busy) t = genwait_wait((void *)&pvr_state.render_busy, "render", 100); irq_restore(o); return t; }
static void pvr_scene_begin(void) { pvr_state.next_to_texture = 0; pvr_state.ta_checked_ready = 0; pvr_state.lists_closed = 0; pvr_state.list_reg_open = PVR_LIST_NONE; }
static int pvr_scene_begin_rtt(void *t, uint32_t w, uint32_t h, uint32_t s) { pvr_scene_begin(); pvr_state.next_to_texture = 1; return 0; }
static void pvr_scene_finish(void) { CHECK(pvr_state.list_reg_open == PVR_LIST_NONE && pvr_state.lists_closed == 0x15, "KOS would end lists by itself (%x)", pvr_state.lists_closed); }
static HW void pvr_prim(const void *p, uint32_t n) {
    CHECK(sq_held, "store queues not locked"); CHECK(!hw_on && !C2DST, "store queues beside a DMA"); CHECK(pvr_state.list_reg_open != PVR_LIST_NONE, "KOS would drop it: no list open");
    for (; n; n -= 32, p = (const char *)p + 32) { now += 100; ta_line(p, 0); }
}
/* ================================================================ src/pvr/pvr_ta.c */
enum { TA_OP, TA_PT, TA_TR, TA_NLISTS };
#define TA_CHUNK_SHIFT 7
#define TA_CHUNK 128u
#define TA_NCHUNKS 32
#define TA_SET1_MAX 100u
enum { TA_SUBMIT_DMA, TA_SUBMIT_SQ };
typedef struct { uint32_t s[3], e[3], ls[3], le[3]; } ta_seg_t;
static uint8_t ta_whole[TA_NCHUNKS]; static uint16_t ta_chunk[3][TA_NCHUNKS];
static uint32_t *ta_wp[3], *ta_we[3], ta_cnt[3], ta_less[3], ta_opb_i[3], ta_farn[3], ta_used, ta_free = ~0u, ta_lim = TA_NCHUNKS; static int32_t ta_farz[3];
static int ta_mode = TA_SUBMIT_DMA, ta_is_open, ta_yuv_busy, ta_pass; static kthread_t *yuv_thd; static uint32_t g_bad, g_hold, ta_single, last_rtt, lw, lh, ls, last_n, open_n;
static uint64_t open_t0, open_t1; static uint32_t open_b0;
static struct { uint32_t bytes, xfers, dma_xfers, chunks, lbytes[3], scenes, scene_peak; uint64_t dmawait_ns, submit_ns, wait_ns, scene_ns; } ta_cur, ta_last;
static struct { uint32_t n, stage, section, tgt; } scn_ta;
extern uint32_t dc_game_stage(void) __attribute__((weak)), dc_game_section(void) __attribute__((weak));
extern void dc_hw_report(const char *const *l, int n) __attribute__((weak));
static const int list_id[3] = { 0, 4, 2 };
static uint32_t *ta_entry(int l, uint32_t i) { return (uint32_t *)(void *)(ta_pool + ta_chunk[l][i >> 7] * 4096u + (i & 127) * 32); }
static uint32_t guards; static const char *g_what = "";
static void guard_line(uint32_t n, const char *w, uint32_t a, uint32_t b, uint32_t c) { if (strcmp(w, "render timeout")) { guards++; g_what = w; } }
#define CHK_ENTRIES(l, p, n) ((void)0)
#define ITP_ENTRIES(p, n) ((void)0)
#define chk_list_end(l, k) ((void)0)
#define chk_open(a, b, c) ((void)0)
#define chk_close() ((void)0)
#define itp_open(a, b, c) ((void)0)
#define tz_scene_end() ((void)0)
#define zk_open(r) ((void)0)
#define opb_unit() ((void)0)
#define ta_set0(a, b, c) ((void)0)
static void ta_depths(int l, const ta_seg_t *s, int n, int k) {}
extern void __real_pvr_begin_queued_render(void) __attribute__((weak)); static void render_regs(void) {}
static void fog_next(void) { fog_q = ta_fogcol; }
/* an entry's first word: 0x20 | list in bits 26-27 | a number; a real one stands behind a header with its list */
static uint32_t clip_of(uint32_t c, int i, int l) { return VAL(l, 0x800000u + c * 4 + (uint32_t)i); }
static void ta_none(uint32_t *e, int l, uint32_t c) { memset(e, 0, 32); e[0] = 0x80840000u | (uint32_t)list_id[l] << 24; for (int i = 8; i < 32; i++) e[i] = clip_of(c, i / 8, l); }
static struct { uint32_t s, n, end, clipped, si, clip[8]; } tl;
static int lead_n;                          /* entries at the head of TR that go at the end of OP; tz_rest writes a clip line over the last */
static uint32_t tz_lead(const ta_seg_t *g, int n) {
    tl.si = 0; tl.s = g[0].s[TA_TR]; tl.n = g[0].e[TA_TR] - g[0].s[TA_TR] > (uint32_t)lead_n ? (uint32_t)lead_n : 0; tl.clipped = tl.n != 0; tl.end = tl.n ? 5 : 0;
    for (int i = 0; i < 8; i++) tl.clip[i] = CLIP_LINE;
    return tl.n;
}
static void tz_rest(ta_seg_t *g) { uint32_t s = tl.s + tl.n; if (tl.clipped) memcpy(ta_entry(TA_TR, --s), tl.clip, 32); g[tl.si].s[TA_TR] = s; tl.n = 0; }
static void bus_free(const char *w); static void ta_sync(void); static void ends_again(void);
#include "ta.inc"
static HW uint32_t phys(const void *p) {
    const uint8_t *q = p;
    if (q >= ta_pool && q < ta_pool + sizeof ta_pool) return A_POOL + (uint32_t)(q - ta_pool);
    if (q >= up_src && q < up_src + sizeof up_src) return A_UP + (uint32_t)(q - up_src);
    CHECK(q >= (const uint8_t *)sm_buf && q < (const uint8_t *)sm_buf + sizeof sm_buf, "DMA from a place that is not there for it");
    return A_SMALL + (uint32_t)(q - (const uint8_t *)sm_buf);
}
/* ================================================================ the game */
static uint32_t val;
static uint32_t *put(int l) {
    if (ta_wp[l] == ta_we[l]) CHECK(ta_grow(l), "no chunk");
    uint32_t *d = ta_wp[l]; ta_wp[l] = d + 8; ta_cnt[l]++;
    return d;
}
static void entry(int l) {
    if (!ta_cnt[l]) { uint32_t *h = put(l); memset(h, 0, 32); h[0] = 0x80840000u | (uint32_t)list_id[l] << 24; }   /* a header first */
    uint32_t *d = put(l); const uint32_t v = VAL(l, val++ & 0x3FFFFF);
    for (int k = 0; k < 8; k++) d[k] = v;
    if (rand() & 1) memcpy(ram_at(phys(d)), d, 32);     /* the cache may write a line back at any time */
}
static void upload(void) {
    if (rand() & 1) { if (dc_dma_pvr(up_src + 4096 * (rand() & 7), 0x100000, 32u << rand() % 7, DC_DMA_VRAM64, 0, NULL, NULL)) ups_sent++; }
    else { sq_lock((void *)0x11000000u); CHECK(!hw_on, "a small texture beside a DMA"); sq_unlock(); }
}
static void w_(uint32_t v) { if (nwant < NL) want[nwant++] = v; }
static void w_list(int l, uint32_t s, uint32_t e) { for (uint32_t i = s; i < e; i++) if (*ta_entry(l, i) >> 29 != 4) w_(*ta_entry(l, i)); }
static void w_clip(uint32_t c, int l) { if (c) for (int i = 1; i < 4; i++) w_(clip_of(c, i, l)); }   /* (line 0 is a header) */
static uint32_t some_clip(void) { return rand() & 1 ? 1u + val % 1000 : 0; }
static void one(int stream, uint32_t size) {    /* one scene, the way gs_pvr.c does it */
    const uint32_t sc = sc_open++ % 256; void *const to = sc & 1 ? (void *)64 : NULL; const uint32_t wh = sc & 1 ? 64 : 0;
    ta_fogcol = sc_open * 7;
    if (!stream) {
        if (ta_lim < 32 && size > 500) size = 500;
        for (uint32_t i = 0; i < size; i++) entry(rand() % 3);
        for (int i = rand() % 3; i; i--) upload();
        up_need[sc] = ups_sent; fog_seen[sc] = ta_fogcol;
        ta_seg_t g[1]; memset(g, 0, sizeof g);
        for (int l = 0; l < 3; l++) { g[0].e[l] = ta_cnt[l]; ta_end_clip[l] = some_clip(); }
        lead_n = rand() % 3 ? 0 : 1 + rand() % 40;
        const uint32_t n = ta_cnt[TA_TR] > (uint32_t)lead_n ? (uint32_t)lead_n : 0;
        if (n) { uint32_t *h = ta_entry(TA_TR, n); memset(h, 0, 32); h[0] = 0x82840000u; }     /* (whole runs go ahead: a header is next) */
        w_list(0, 0, ta_cnt[0]); if (n && !ta_end_clip[0]) ta_end_clip[0] = 1; w_clip(ta_end_clip[0], 0); if (n) { w_list(2, 0, n); w_clip(5, 0); } w_(0x5E000000u);
        w_list(1, 0, ta_cnt[1]); w_clip(ta_end_clip[1], 1); w_(0x5E000004u);
        if (n) w_(CLIP_LINE);
        w_list(2, n, ta_cnt[2]); w_clip(ta_end_clip[2], 2); w_(0x5E000002u);
        ta_scene(to, wh, wh, wh, g, 1);
        for (int l = 0; l < 3; l++) ta_release(l);
    } else {                                    /* spills of one list, then its end, then the others */
        CHECK(ta_open(to, wh, wh, wh, 0), "not opened");
        const int st = rand() % 3;
        for (uint32_t i = 0; i < size; i++) {
            const int l = rand() % 12 ? st : rand() % 3;
            if (ta_used + 2 >= ta_lim) {
                ta_seg_t g = { { 0 }, { 0 } }; g.e[st] = ta_cnt[st];
                w_list(st, 0, ta_cnt[st]); ta_send_list(st, &g, 1, 1); ta_release(st);
                if (rand() & 1) upload();
            }
            entry(l);
        }
        up_need[sc] = ups_sent; fog_seen[sc] = ta_fogcol;
        for (int k = 0; k < 3; k++) {
            const int l = (st + k) % 3; ta_seg_t g = { { 0 }, { 0 } }; g.e[l] = ta_cnt[l];
            ta_end_clip[l] = some_clip();
            w_list(l, 0, ta_cnt[l]); w_clip(ta_end_clip[l], l); w_(0x5E000000u | (uint32_t)list_id[l]);
            ta_send_list(l, &g, 1, 0); ta_release(l);
        }
        ta_close();
    }
}
static uint32_t scenes_run; static uint64_t longest;
static void reset(unsigned seed) {
    memset(eng, 0, sizeof eng); own_c2d = 0; c2d_unmasked = 1; emask |= 1u << 0x13; inited = 0; skip_to = 0; refuse = 0;
    C2DST = ISTNRM = CH2_CHCR = 0; hw_on = nev = 0; ngot = nwant = renders = sc_open = ups_sent = ups_seen = guards = 0; open_l = -1; ended = 0; rend_end = 0; now = 1000; next_vb = 16600000;
    n_dma = n_lend = n_cutl = 0; garbled = 0; ioff = inirq = 0; g_tmo = 0; val = 1; memset(w_us, 0, sizeof w_us); f_lost = f_twice = f_late = f_cut = f_llate = -1;
    for (int l = 0; l < 3; l++) { ta_wp[l] = ta_we[l] = NULL; ta_cnt[l] = 0; }
    ta_used = 0; ta_free = ~0u; ta_is_open = 0; sq_held = 0; memset((void *)&pvr_state, 0, sizeof pvr_state); pvr_state.lists_enabled = 0x15; pvr_state.vbuf_doublebuf = 1; pvr_state.list_reg_open = -1;
    dc_dma_init(); memset(&dc_dma_stats, 0, sizeof dc_dma_stats); memset(ta_tks, 0, sizeof ta_tks); memset(sm_tk, 0, sizeof sm_tk); ta_pending = 0; sq_port = 0;
    blocks = 0; srand(seed);
}
/* n scenes; after them all must be drawn, and all lines be there in order unless a fault took some */
static void play(int n, uint32_t size, int streams) {
    for (int i = 0; i < n && bad < 12; i++) { one(streams && rand() % 2, 1 + (uint32_t)rand() % size); if (rand() % 3 == 0) upload(); for (int k = rand() % 400; k; k--) __sanitizer_cov_trace_pc(); }
    skip_to = 0;
    if (bad >= 12) return;
    ta_wait_idle(); dc_dma_wait_all();
    scenes_run += (uint32_t)n; if (now > longest) longest = now;
    CHECK(renders == (uint32_t)n, "%u of %d scenes drawn", renders, n); CHECK(!pvr_state.ta_busy && !dc_dma_busy(DC_DMA_PVR), "something still runs");
    if (!garbled && !dc_dma_stats.end_bad) CHECK(ngot == nwant && !memcmp(got, want, 4u * nwant), "the TA got %u lines, not %u, or others", ngot, nwant);
}
int main(void) {
    char nm[80]; what = nm; setvbuf(stdout, NULL, _IOLBF, 0);
    uint64_t w = 0, tot = 0;
    for (int sd = 0; sd < 150 && bad < 12; sd++) {          /* speeds */
        snprintf(nm, sizeof nm, "plain, seed %d", sd); reset((unsigned)sd);
        line_ns = (uint64_t[]){ 60, 160, 320, 2000 }[sd & 3]; cpu_ns = (uint32_t[]){ 5, 20, 60 }[sd % 3]; ta_lim = sd & 4 ? 9 : 32; ta_mode = sd % 50 == 49; refuse = sd % 25 == 7 ? 6 : 0;
        play(8, sd & 8 ? 60 : 3000, 1);
        CHECK(!guards && !dc_dma_stats.end_early && !dc_dma_stats.end_lost && !g_tmo && !dc_dma_stats.start_fail && !dc_dma_stats.end_bad, "%s, timeouts %u", guards ? g_what : "ends", g_tmo);
        w += w_us[DCW_TA] + w_us[DCW_UPL]; tot += now / 1000;
    }
    ta_mode = 0; ta_lim = 32; line_ns = 160; cpu_ns = 20;
    /* the machine stands still until block i, then everything that is due comes at once: every point where an interrupt can fall */
    reset(5); play(2, 90, 0); const uint64_t nb = blocks; uint32_t pts = 0;
    for (uint64_t i = 1; i < nb && bad < 12; i++, pts++) {
        snprintf(nm, sizeof nm, "still until block %llu", (unsigned long long)i); reset(5); line_ns = i & 1 ? 1 : 160; skip_to = i;
        play(2, 90, 0); CHECK(!guards && !g_tmo && !dc_dma_stats.end_early, "%s", guards ? g_what : "timeout");
    }
    line_ns = 160;
    static const char *const fn[5] = { "end lost", "end twice", "end late", "end-of-list lost", "list event late" }; uint32_t cnt[5][4] = { { 0 } };
    for (int f = 0; f < 5; f++) for (int sd = 0; sd < 6; sd++) for (int k = 0; k < 24 && bad < 12; k++) {
        snprintf(nm, sizeof nm, "%s, transfer or list %d, seed %d", fn[f], k, sd); reset((unsigned)sd + 1000u);
        int *const p[5] = { &f_lost, &f_twice, &f_late, &f_cut, &f_llate }; *p[f] = k;
        play(5, 1500, 1);
        cnt[f][0] += dc_dma_stats.end_lost; cnt[f][1] += dc_dma_stats.end_early; cnt[f][2] += guards; cnt[f][3] += dc_dma_stats.end_bad;
        CHECK(f == 3 || !guards, "%s", g_what); CHECK(!dc_dma_stats.end_bad, "a transfer cut short");
    }
    if (bad < 12) { CHECK(cnt[0][0], "no lost end was taken in a wait"); CHECK(cnt[1][1], "no second end was dropped"); CHECK(cnt[3][2], "no list end was sent again"); }
    for (int f = 0; f < 5; f++) printf("ta_tail: %-18s taken in a wait %u, dropped %u, list ends sent again %u, cut short %u\n", fn[f], cnt[f][0], cnt[f][1], cnt[f][2], cnt[f][3]);
    printf("ta_tail: %u scenes, %u interrupt points, waited for channel 2 %.1f %% of the time, longest run %.0f ms: %s\n", scenes_run, pts, 100.0 * (double)w / (double)tot, (double)longest / 1e6, bad ? "FAIL" : "PASS");
    return !!bad;
}
