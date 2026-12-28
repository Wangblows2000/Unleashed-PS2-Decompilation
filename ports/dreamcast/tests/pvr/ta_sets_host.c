/* Host test of the two TA buffer sets (src/pvr/pvr_ta.c ta_sets, ta_set0, ta_open). Run: tests/pvr/ta_sets.sh
 *  1. Layout: KOS allocates, ta_sets divides anew. No two regions of the 8 MiB overlap, none reaches texture memory, the
 *     addresses are aligned as the registers want, every tile matrix entry points at its tile's bins in its own set.
 *  2. Scenes through ta_scene, KOS's hand-over (pvr_irq.c pvr_render_lists) and its waits, which give up after 100 ms, played with
 *     a clock: the TA is never started on, and never writes, the set being rendered or the one waiting to be; a scene over
 *     TA_SET1_MAX goes to set 0; usual order: no wait; renders of 250 ms and 2.5 s: each timeout counted, one hang report at the 20th.
 *  4. A scene of 1 to TA_PASS_MAX passes: the registers at each TA_LIST_CONT, written only after the three lists have ended; the
 *     bins of the passes apart from each other, the limit (the TA stores no pointer from there on) behind them all; the tile matrix the render gets; KOS starts it after the last pass.
 *  3. The pointer register in words, in bytes, not advancing (Flycast), and with something else in it at the start. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
/* ---- KOS */
typedef int semaphore_t, pvr_list_t; typedef void *pvr_ptr_t; typedef struct { int id; } kthread_t;
typedef struct { int opb_sizes[5]; uint32_t vertex_buf_size; int dma_enabled, fsaa_enabled, autosort_disabled, opb_overflow_count, vbuf_doublebuf_disabled; } pvr_init_params_t;
#define BIT(n) (1u << (n))
#define __is_aligned(a, b) (!((a) % (b)))
#define __align_up(a, b) (((a) + (b) - 1) & ~((b) - 1))
#define assert_msg(a, b) assert(a)
enum { PVR_BINSIZE_0 = 0, PVR_BINSIZE_8 = 8, PVR_BINSIZE_16 = 16, PVR_BINSIZE_32 = 32 };
static struct { int width, height, pm; } vm0 = { 640, 480, 0 }, *vid_mode = &vm0; static int vid_pmode_bpp[1] = { 2 };
#include "st.inc"
volatile pvr_state_t pvr_state; static uint32_t vram[2 << 20], view;
enum { PVR_TA_OPB_START, PVR_TA_OPB_INIT, PVR_TA_OPB_END, PVR_TA_VERTBUF_START, PVR_TA_VERTBUF_END, PVR_TILEMAT_CFG, PVR_OPB_CFG, PVR_TA_INIT, PVR_TA_OPB_POS, PVR_TA_LIST_CONT, PVR_TA_VERTBUF_POS, NR };
enum { PVR_LIST_OP_POLY = 0, PVR_LIST_TR_POLY = 2, PVR_LIST_PT_POLY = 4 };
static int n_cont;
static uint32_t rg[NR]; static int bad, reading = -1, pos_mode;
#define PVR_TA_INIT_GO 0x80000000u
#define BAD(...) do { bad++; printf("FAIL " __VA_ARGS__); putchar('\n'); } while (0)
static int reg_set(void) { return rg[PVR_TA_OPB_START] == pvr_state.ta_buffers[1].opb; }
static void PVR_SET(int r, uint32_t v) {
    rg[r] = v;
    if (r == PVR_TA_LIST_CONT) { n_cont++; if (v != 0x80000000u) BAD("TA_LIST_CONT %08x", v); }
    if (r != PVR_TA_INIT) return;
    if (reg_set() == reading) BAD("the TA restarts on set %d while it is rendered", reading);
    rg[PVR_TA_OPB_POS] = pos_mode == 0 ? rg[PVR_TA_OPB_INIT] >> 2 : pos_mode == 1 ? rg[PVR_TA_OPB_INIT] : pos_mode == 2 ? 0 : 0x12345;
}
static uint32_t PVR_GET(int r) { return rg[r]; }
static void vid_set_start(uint32_t b) { view = b; }
#define irq_disable() 0
#define irq_restore(o) (void)(o)
#define arch_abort() (printf("FAIL ABORT\n"), exit(3))
#include "buf.inc"
static int woken; static uint32_t dc_perf_held, dc_perf_held_why;
#define genwait_wake_all(p) (woken = 1)
/* the clock: a render lasts dur ms; a scene closed while one runs waits for it */
static uint64_t now; static uint64_t t_end; static uint32_t dur;
uint64_t timer_us_gettime64(void) { return now * 1000; }
static uint64_t timer_ns_gettime64(void) { return now * 1000000; }
static void (*hook)(void);                                  /* what happens during a wait (split()) */
static void render_lists(void) {
    if (!pvr_state.ta_busy || pvr_state.render_busy) return;
    reading = pvr_state.ta_target; pvr_state.ta_target ^= 1; pvr_state.render_busy = 1; t_end = now + dur; pvr_state.rnd_start_time = now * 1000000;
    pvr_sync_reg_buffer(); pvr_state.ta_busy = 0;
}
static int until_done(void) {                               /* 100 ms at most */
    if (t_end > now + 100) { now += 100; return -1; }
    if (t_end > now) now = t_end;
    pvr_state.rnd_last_len = now * 1000000 - pvr_state.rnd_start_time;
    pvr_state.render_busy = 0; reading = -1; render_lists();
    return 0;
}
int pvr_wait_render_done(void) { return pvr_state.render_busy ? until_done() : 0; }
int pvr_wait_ready(void) { if (hook) return hook(), 0; return pvr_state.ta_busy ? until_done() : 0; }
static int pvr_scene_begin_rtt(pvr_ptr_t p, uint32_t w, uint32_t h, uint32_t s) { return 0; }
static void pvr_scene_begin(void) {}
/* ---- the parts of pvr_ta.c around it */
#define TA_NLISTS 3
typedef struct { uint32_t s[TA_NLISTS], e[TA_NLISTS], ls[TA_NLISTS], le[TA_NLISTS]; } ta_seg_t;
static struct { uint32_t lbytes[3], bytes, passes; } ta_last, ta_cur;
static uint32_t ta_pass, dc_perf_passes, dc_perf_pass_waits, dc_perf_pass_us;
enum { CR_TA }; enum { DCW_TA, DCW_REND, DCW_FLIP, DCW_UPL, DCW_N }; static uint32_t pw[DCW_N]; static void dc_perf_pvr(int w, uint32_t us) { pw[w] += us; }
static uint32_t dc_perf_rtmo, g_bad, g_hold, open_b0; static uint64_t open_t0, open_t1; static int ta_is_open, ta_yuv_busy, hangs, n_lines; static kthread_t *yuv_thd;
static void guard_line(uint32_t n, const char *w, uint32_t a, uint32_t b, uint32_t c) { n_lines++; } static void bus_free(const char *w) {} static void ta_sync(void) {}
typedef uint32_t dc_dma_ticket; enum { DC_DMA_PVR = 0 };
static dc_dma_ticket dc_dma_last(int e); static void dc_dma_wait(int e, dc_dma_ticket t); static void dc_dma_fifo(void);
#define itp_open(w, h, l) ((void)0)
static void hang(const char *const *l, int n) { hangs++; } static void (*dc_hw_report)(const char *const *, int) = hang;
#define DC_STAT_NS() 0
#define DC_CRUMB(a, b, c) ((void)0)
#define chk_open(a, b, c) ((void)0)
#define zk_open(a) ((void)0)
static kthread_t *thd_get_current(void) { return NULL; } static void thd_pass(void) {}
static int n_wait, slow; static void list_irq(void) { n_wait++; now += slow; if (slow && n_wait % 13) return; if (!slow && n_wait == 1) return; static const int l[3] = { 0, 4, 2 }; pvr_state.lists_transferred |= 1u << l[slow ? n_wait / 13 - 1 : n_wait - 2]; }   /* the ends of the lists, one by one */
enum { TA_OP }; static int ta_lead; static struct { uint32_t n; } tl; static int tz_max; int dc_title_shown(void) { return 0; } static uint32_t tz_lead(const ta_seg_t *g, int n, int flat) { (void)g; (void)n; (void)flat; return 0; }
static void ta_depths(int l, const ta_seg_t *g, int n, int k) {} static void tc_views(void) {} static int title_cells(ta_seg_t *g, int n) { return 0; } static void tz_scene_end(void) {}
#define ts_title() 0
 static void tz_rest(ta_seg_t *g) { (void)g; }
static void tz_pass_end(void) {} static void chk_pass(void) {}
static uint32_t cur_n;
static uint32_t ta_send_list(int l, const ta_seg_t *g, int n, int keep) {
    if (l) return 0;
    const int s = reg_set();
    if (s != pvr_state.ta_target) BAD("registers on set %d, ta_target %d", s, pvr_state.ta_target);
    if (s == reading) BAD("scene of %u entries written into the set being rendered", (unsigned)g->e[0]);
    if (pvr_state.ta_busy) BAD("scene of %u entries written over one not rendered yet", (unsigned)g->e[0]);
    if (g->e[0] > 128 && s) BAD("scene of %u entries in set 1", (unsigned)g->e[0]);
    return 0;
}
static void ta_close(void) { ta_is_open = 0; pvr_state.ta_busy = 1; render_lists(); }
#include "ta.inc"
#include "sets.inc"
/* ---- 1 */
typedef struct { const char *n; uint32_t a, z; } rgn; static rgn r[32]; static int nr;
static void add(const char *n, uint32_t a, uint32_t s) { r[nr++] = (rgn){ n, a, a + s }; }
static int cmp(const void *x, const void *y) { return ((const rgn *)x)->a < ((const rgn *)y)->a ? -1 : 1; }
static void layout(void) {
    static const char *const nm[2][6] = { { "vertices 0", "bins 0", "overflow 0", "matrix header 0", "matrix 0", "framebuffer 0" }, { "vertices 1", "bins 1", "overflow 1", "matrix header 1", "matrix 1", "framebuffer 1" } };
    const uint32_t base = pvr_state.texture_base;
    memset(vram, 0x55, sizeof vram);
    ta_sets();
    const uint32_t H = pvr_state.texture_base / 2;
    if (base != 2 * H) BAD("texture memory moved");
    if (view != pvr_state.frame_buffers[pvr_state.view_target].frame) BAD("display at %06x", view);
    for (int i = 0; i < 2; i++) {
        volatile pvr_ta_buffers_t *b = &pvr_state.ta_buffers[i];
        /* set 1: TA_SET1_MAX entries are at most 42 objects, 40 words more a tile, wherever they lie */
        if (b->vertex_size < (i ? TA_SET1_VBUF - 128u : TA_VBUF_BYTES) || b->opb_overflow_count * b->opb_size / 4 < (i ? 40 * TA_TILES : TA_OPB_CAP)) BAD("set %d smaller than the renderer counts on", i);
        add(nm[i][0], b->vertex, b->vertex_size); add(nm[i][1], b->opb, b->opb_size); add(nm[i][2], b->opb + b->opb_size, b->opb_size * b->opb_overflow_count);
        if (i) { if (b->opb + b->opb_size * (1 + b->opb_overflow_count) + 32 > b->tile_matrix) BAD("set 1: the TA's limit in the tile matrix"); }   /* in KOS's unused header */
        else add("limit 0", b->opb + b->opb_size * (1 + b->opb_overflow_count), 32);                                                       /* the TA may store there */
        add(i ? "vertex limit 1" : "vertex limit 0", b->vertex + b->vertex_size, 32);                                      /* here too */
        add(nm[i][3], b->tile_matrix - 0x48, 0x48); add(nm[i][4], b->tile_matrix, b->tile_matrix_size); add(nm[i][5], pvr_state.frame_buffers[i].frame, TA_FB_BYTES);
        pvr_state.ta_target = i; pvr_sync_reg_buffer();
        if ((rg[0] | rg[1] | rg[2] | rg[4]) & 31 || rg[3] & 0xFFFFF || b->tile_matrix & 3 || rg[1] != rg[0] + TA_BINS_BYTES || rg[2] != rg[1] + b->opb_overflow_count * TA_BINS_BYTES || rg[4] != rg[3] + b->vertex_size)
            BAD("set %d registers", i);
        const uint32_t *v = vram + b->tile_matrix / 4 + 6; int wrong = v[-6] != 0x30000000u;   /* the empty entry: not drawn, pre-sorted as the others */
        for (uint32_t x = 0; x < 20; x++) for (uint32_t y = 0; y < 15; y++, v += 6) {
            const uint32_t t = y * 20 + x, cw = y << 8 | x << 2 | 1u << 29 | (x == 19 && y == 14 ? 1u << 31 : 0);
            wrong += v[0] != cw || v[1] != b->opb + 4 * TA_OPB_OP * t || v[2] != 0x80000000u || v[3] != b->opb + 4 * TA_OPB_OP * TA_TILES + 4 * TA_OPB_TR * t ||
                     v[4] != 0x80000000u || v[5] != b->opb + 4 * (TA_OPB_OP + TA_OPB_TR) * TA_TILES + 4 * TA_OPB_PT * t;
        }
        if (wrong) BAD("set %d: %d tile matrix entries", i, wrong);
    }
    const volatile pvr_ta_buffers_t *const s0 = &pvr_state.ta_buffers[0];              /* inside vertices 0, behind what a scene of several passes may fill */
    if (ta_multi & 127 || ta_multi < s0->vertex + TA_VBUF_BYTES - TA_MULTI_ROOM || ta_multi + TA_MULTI_BYTES > s0->vertex + s0->vertex_size) BAD("matrix of several passes at %06x", ta_multi);
    pvr_state.ta_target = 0; pvr_sync_reg_buffer();
    add("textures (bank 0)", H, 0x400000 - H); add("textures (bank 1)", 0x400000 + H, 0x400000 - H); add("end", 0x800000, 0);
    qsort(r, (size_t)nr, sizeof *r, cmp);
    for (int i = 0; i < nr; i++) {
        printf("%06x-%06x %s\n", (unsigned)r[i].a, (unsigned)r[i].z, r[i].n);
        if (i && r[i].a < r[i - 1].z) BAD("%s overlaps %s", r[i].n, r[i - 1].n);
    }
}
/* ---- 2: L large, S small, '.' the renders before are done, those after take 250 ms; ms per render; expected: waits for set 0, timeouts, hang reports */
static void scenes(const char *seq, uint32_t ms, uint32_t waits, uint32_t tmo0, uint32_t tmo1, int hang_n) {
    pvr_state.ta_target = 0; pvr_state.ta_busy = pvr_state.render_busy = 0; reading = -1; pvr_sync_reg_buffer();
    dur = ms; hangs = 0; g_tmo = dc_perf_rtmo = 0; n_lines = 0; const uint32_t w0 = ta_set_waits;
    for (const char *c = seq; *c; c++) {
        if (*c == '.') { until_done(); dur = 250; continue; }
        ta_seg_t g = { .e = { *c == 'L' ? 129 : 128 } }; ta_scene(NULL, 0, 0, 0, &g, 1); now += 5; }
    printf("%s, %u ms a render: %u waits for set 0, %u timeouts, %d hang reports\n", seq, ms, ta_set_waits - w0, dc_perf_rtmo, hangs);
    if (ta_set_waits - w0 != waits) BAD("waits, expected %u", waits);
    if (dc_perf_rtmo < tmo0 || dc_perf_rtmo > tmo1 || g_tmo != dc_perf_rtmo || n_lines != (int)dc_perf_rtmo) BAD("timeouts, expected %u to %u, each on the HUD and the serial line", tmo0, tmo1);
    if (hangs != hang_n) BAD("hang reports, expected %d", hang_n);
}
/* ---- 3 */
static void reg(int mode, int sh, uint32_t adv, uint32_t want) {   /* adv: words the TA has taken since */
    pos_mode = mode; pvr_state.ta_target = 0; reading = -1; pvr_sync_reg_buffer(); opb_unit();
    rg[PVR_TA_OPB_POS] += adv * (mode ? 4 : 1);
    if (opb_sh != sh || ta_opb_sent() != want) BAD("pointer register, mode %d: shift %d, %u words, expected %d, %u", mode, opb_sh, ta_opb_sent(), sh, want);
}
/* a scene for which the TA ran out of room: by the interrupt's bits, by either position; the room left free afterwards, and given back */
static void over(void) {
    static const struct { uint32_t err, o, v, why; } C[] = { { 0, 0, 0, 0 }, { 0, TA_OPB_CAP, 0, 0 }, { 8, 0, 0, 8 }, { 4, 0, 0, 4 }, { 1u << 20, 0, 0, 0 }, { 0, TA_OPB_CAP + 16, 0, 1 }, { 8, TA_OPB_CAP + 16, 0, 9 }, { 0, 0, 1, 2 }, { 12, 0, 0, 12 } };
    for (int set = 0; set < 2; set++) for (unsigned i = 0; i < sizeof C / sizeof *C; i++) {
        pos_mode = 0; pvr_state.ta_target = set; reading = -1; ta_pass = 0; pvr_sync_reg_buffer(); opb_unit();
        rg[PVR_TA_OPB_POS] += set ? C[i].o / TA_OPB_OVF * TA_OPB_OVF1 + (C[i].o % TA_OPB_CAP) : C[i].o; rg[PVR_TA_VERTBUF_POS] = rg[C[i].v ? PVR_TA_VERTBUF_END : PVR_TA_VERTBUF_START] + 32 * C[i].v;
        ta_tight = 0; pvr_state.render_busy = 1;
        const uint32_t n = dc_perf_held, w = scene_over(C[i].err);
        if (w != C[i].why || dc_perf_held - n != (w != 0) || ta_tight != 2u * (w != 0)) BAD("scene %u of set %d: %u, expected %u", i, set, w, C[i].why);
        held_end(); if (pvr_state.render_busy || !woken) BAD("held_end"); woken = 0;
    }
    odd = 0; ta_tight = 0;
    rg[PVR_TA_VERTBUF_POS] = rg[PVR_TA_VERTBUF_START]; rg[PVR_TA_OPB_POS] = rg[PVR_TA_OPB_END] >> 2;
    for (int i = 0; i < 99; i++) if (scene_over(8) != 8) BAD("bit 3 at the limit, scene %d", i);
    if (odd) BAD("odd %u", odd);
    rg[PVR_TA_OPB_POS] = rg[PVR_TA_OPB_INIT] >> 2;
    for (unsigned i = 1; i < 99; i++) if ((scene_over(8) != 0) != (i < ODD_MAX)) BAD("bit 3 with room, scene %u", i);
    ta_tight = TIGHT_MAX; tight_n = 0;
    if (ta_tight != TIGHT_MAX) BAD("ta_tight %u", ta_tight);
    const uint32_t o0 = rg[PVR_TA_OPB_INIT] >> 2, half = ((rg[PVR_TA_OPB_END] >> 2) - o0) / 2, v0 = rg[PVR_TA_VERTBUF_START], vh = (rg[PVR_TA_VERTBUF_END] - v0) / 2;
    /* one scene in 8 of o words / v bytes over the half: steps of TIGHT_N; else, and for vertices that were not what ran out: of TIGHT_Q */
    static const struct { uint32_t why; int o, v; unsigned n; } T[] = { { 8, 64, 0, TIGHT_N }, { 8, -64, 64, TIGHT_Q }, { 4, -64, 64, TIGHT_N }, { 4, -64, -64, TIGHT_Q } };
    for (unsigned k = 0; k < 4; k++) {
        rg[PVR_TA_OPB_POS] = rg[PVR_TA_OPB_END] >> 2; rg[PVR_TA_VERTBUF_POS] = v0;
        ta_tight = 0; for (int i = 0; i < 3; i++) if (scene_over(T[k].why) != T[k].why) BAD("held");
        if (ta_tight != TIGHT_MAX) BAD("ta_tight %u", ta_tight);
        unsigned i = 0;
        for (; ta_tight && i < 9999; i++) {
            rg[PVR_TA_OPB_POS] = i % 8 ? o0 : o0 + half + T[k].o; rg[PVR_TA_VERTBUF_POS] = i % 8 ? v0 : v0 + vh + T[k].v;
            if (scene_over(0)) BAD("a good scene held");
        }
        printf("room taken off after held scenes, row %u: back after %u scenes\n", k, i);
        if (i != TIGHT_MAX * T[k].n) BAD("expected %u", TIGHT_MAX * T[k].n);
    }
}
/* ---- 4 */
static int dma_on, dma_clean, dma_end;                         /* the channel's last transfer is a texture upload: ta_sync, which knows the TA's alone, does not wait for it */
static dc_dma_ticket dc_dma_last(int e) { return (dc_dma_ticket)dma_on * 7u; }
static void dc_dma_wait(int e, dc_dma_ticket t) { dma_end = t == 7; }
static void dc_dma_fifo(void) { if (dma_on && dma_end) dma_clean = vram[ta_multi / 4] == 0xDEADBEEFu, dma_on = 0; }
static void passes(uint32_t n) {
    volatile pvr_ta_buffers_t *const b = &pvr_state.ta_buffers[0];
    const uint32_t all = pvr_state.lists_enabled, lim0 = b->opb + b->opb_size * (1 + TA_OPB_OVF);
    uint32_t bins[TA_PASS_MAX]; const int c0 = n_cont;
    pvr_state.ta_target = 0; pvr_state.ta_busy = pvr_state.render_busy = 0; reading = -1; pvr_sync_reg_buffer();
    if (!ta_open(NULL, 0, 0, 0, 0)) BAD("ta_open");
    const uint32_t t0 = dc_perf_rtmo, w0 = dc_perf_pass_waits, np0 = dc_perf_passes; dc_perf_pass_us = 0;
    if (b->tile_matrix != ta_single) BAD("a scene begins with the matrix of several passes");
    ta_strm_begin();
    bins[0] = rg[PVR_TA_OPB_START];
    for (uint32_t p = 1; p < n; p++) {
        if (pvr_state.lists_enabled == all) BAD("pass %u: the render would start after three lists", p);
        pvr_state.lists_transferred = 0; pvr_state.lists_closed = 0x15; n_wait = 0;
        const uint32_t nl = (b->opb + b->opb_size * (1 + TA_OPB_OVF) - p * TA_BINS_BYTES - 4 * TA_OPB_OP) / 4, pos = rg[PVR_TA_OPB_POS]; uint32_t r0[NR];
        pvr_state.lists_transferred = 0x15; rg[PVR_TA_OPB_POS] = nl + 8; memcpy(r0, rg, sizeof rg);   /* the TA has used the next pass's bins: refused, nothing changed */
        if (ta_pass_begin() || ta_pass != p - 1 || memcmp(r0, rg, sizeof rg) || pvr_state.lists_transferred != 0x15 || pvr_state.lists_closed != 0x15) BAD("pass %u: goes on over its own pointers", p);
        rg[PVR_TA_OPB_POS] = pos; rg[PVR_TA_VERTBUF_POS] = ta_multi - 96u; memcpy(r0, rg, sizeof rg);   /* its vertices have come too near to the matrix: the same */
        if (ta_pass_begin() || ta_pass != p - 1 || memcmp(r0, rg, sizeof rg) || pvr_state.lists_transferred != 0x15) BAD("pass %u: goes on with vertices at the matrix", p);
        rg[PVR_TA_VERTBUF_POS] = ta_multi - 128u;
        pvr_state.lists_transferred = 0; rg[PVR_TA_OPB_POS] = p == n - 1 ? nl : pos;                    /* up to both limits it may */
        if (!ta_pass_begin()) BAD("pass %u: refused", p);
        if (n_wait != (slow ? 39 : 4) || pvr_state.lists_transferred || pvr_state.lists_closed) BAD("pass %u: %d lists waited for", p, n_wait);
        bins[p] = rg[PVR_TA_OPB_START];
        const uint32_t lim = rg[PVR_TA_OPB_END];
        if (rg[PVR_TA_VERTBUF_END] != ta_multi - 128u) BAD("pass %u: the TA may store vertices up to %06x, the matrix is at %06x", p, rg[PVR_TA_VERTBUF_END], ta_multi);
        if (bins[p] + TA_BINS_BYTES > lim) BAD("pass %u: bins %06x to %06x beyond the TA's limit %06x: not stored", p, bins[p], bins[p] + TA_BINS_BYTES, lim);
        if (lim != lim0 || bins[p] + TA_BINS_BYTES > (p > 1 ? bins[p - 1] : lim0) || bins[p] & 31) BAD("pass %u: bins %06x limit %06x", p, bins[p], lim);
        if ((bins[p] - 4 * TA_OPB_OP - rg[PVR_TA_OPB_INIT]) / 4 < TA_OPB_CAPP(p)) BAD("pass %u: %u overflow words, cap %u", p, (bins[p] - 4 * TA_OPB_OP - rg[PVR_TA_OPB_INIT]) / 4, TA_OPB_CAPP(p));
    }
    if (dc_perf_rtmo - t0 != (slow ? 3 * (n - 1) : 0) || dc_perf_pass_waits - w0 != n - 1 || dc_perf_passes - np0 != n - 1 || dc_perf_pass_us != (n > 1 ? 39000u * (uint32_t)slow : 0)) BAD("%u passes: %u timeouts, %u waits, longest %u us", n, dc_perf_rtmo - t0, dc_perf_pass_waits - w0, dc_perf_pass_us);
    const int wr = n > 1;                                      /* the matrix is written: not before the last spill's DMA has ended */
    if (wr) { dma_on = 1; dma_end = dma_clean = 0; vram[ta_multi / 4] = 0xDEADBEEFu; }
    ta_strm_last();
    if (dma_on || (wr && !dma_clean)) BAD("%u passes: the matrix is written while a DMA runs", n);
    dma_on = 0;
    if (pvr_state.lists_enabled != all || n_cont - c0 != (int)n - 1) BAD("%u passes: lists %x, %d continuations", n, pvr_state.lists_enabled, n_cont - c0);
    const uint32_t *v = vram + b->tile_matrix / 4 + 6; int wrong = v[-6] != 0x30000000u;
    for (uint32_t x = 0; x < 20; x++) for (uint32_t y = 0; y < 15; y++) for (uint32_t p = 0; p < n; p++, v += 6) {
        const uint32_t t = y * 20 + x, cw = y << 8 | x << 2 | 1u << 29 | (p ? 1u << 30 : 0) | (p + 1 < n ? 1u << 28 : 0) | (x == 19 && y == 14 && p + 1 == n ? 1u << 31 : 0);
        wrong += v[0] != cw || v[1] != bins[p] + 4 * TA_OPB_OP * t || v[2] != 0x80000000u || v[3] != bins[p] + 4 * TA_OPB_OP * TA_TILES + 4 * TA_OPB_TR * t ||
                 v[4] != 0x80000000u || v[5] != bins[p] + 4 * (TA_OPB_OP + TA_OPB_TR) * TA_TILES + 4 * TA_OPB_PT * t;
    }
    if (wrong) BAD("%u passes: %d tile matrix entries", n, wrong);
    if (v > vram + (n > 1 ? ta_multi + TA_MULTI_BYTES : ta_single + b->tile_matrix_size) / 4) BAD("%u passes: the matrix is too long", n);
    ta_close(); until_done();
    printf("%u passes: ok\n", n);
}
/* kos_wait: which cause a wait is counted for. The hook plays KOS's interrupts: the render before ends after a ms, the flip
 * comes b ms later, the lists end c ms after that. */
static int ha, hb, hc, h_again;
static void h_run(void) {
    now += (uint64_t)ha;
    if (pvr_state.render_busy) { pvr_state.render_busy = 0; pvr_state.rnd_last_len = now * 1000000 - pvr_state.rnd_start_time; }
    now += (uint64_t)(hb + hc);
    if (h_again) { pvr_state.render_busy = 1; pvr_state.rnd_start_time = now * 1000000; }   /* the waiting scene's own render starts */
}
static void split(const char *n, int busy, int was_rtt, int completed, int rtt, int a, int b, int c, uint32_t ta, uint32_t rend, uint32_t flip) {
    memset(pw, 0, sizeof pw); now += 1000; ha = a; hb = b; hc = c; h_again = 1; hook = h_run;
    pvr_state.render_busy = busy; pvr_state.was_to_texture = was_rtt; pvr_state.render_completed = completed; pvr_state.curr_to_texture = rtt;
    pvr_state.rnd_start_time = (now - 5) * 1000000; pvr_state.rnd_last_len = 99;
    kos_wait(0); hook = NULL; pvr_state.render_busy = 0;
    if (pw[DCW_TA] != ta * 1000 || pw[DCW_REND] != rend * 1000 || pw[DCW_FLIP] != flip * 1000) BAD("wait split, %s: TA %u render %u flip %u us", n, pw[DCW_TA], pw[DCW_REND], pw[DCW_FLIP]);
}
static void record(void) {                                  /* dc_holly_new: the scene in the TA, its positions, nothing after DC_HOLLY_RECS entries */
    static dc_holly_rec_t r; const uint32_t init = rg[PVR_TA_OPB_INIT], v0 = rg[PVR_TA_VERTBUF_START]; const int sh = opb_sh, busy = pvr_state.render_busy;
    scn_ta.n = 77; scn_ta.stage = 0x18; scn_ta.section = 2; scn_ta.tgt = 0x5000; rnd.scn = 76; pvr_state.render_busy = 1; dc_holly_recs = 0;
    opb_sh = 2; rg[PVR_TA_OPB_POS] = (init >> 2) + 5; rg[PVR_TA_VERTBUF_POS] = v0 + 0x123;
    dc_holly_new(8); r = dc_holly_rec[0];
    if (dc_holly_recs != 1 || r.bits != 8 || r.stage != 0x18 || r.section != 2 || r.scene != 77 || r.draws != 76 || r.tgt != 0x5000 || r.o != 5 || r.v != 0x123 || r.set != (v0 >= 0x400000u)) BAD("error record");
    opb_sh = -1; pvr_state.render_busy = 0;
    for (int i = 0; i < 9; i++) dc_holly_new(1u << i);
    if (dc_holly_recs != DC_HOLLY_RECS || dc_holly_rec[1].bits != 1 || dc_holly_rec[1].o != ~0u || dc_holly_rec[1].draws || memcmp(&r, dc_holly_rec, sizeof r)) BAD("error records past the first");
    opb_sh = sh; pvr_state.render_busy = busy;
}
int main(void) {
    split("render", 1, 1, 0, 1, 20, 0, 0, 0, 20, 0);
    split("render, then the flip", 1, 0, 0, 0, 20, 7, 0, 0, 20, 7);
    split("render to texture, then the lists", 1, 1, 0, 0, 20, 0, 3, 3, 20, 0);
    split("the flip", 0, 0, 1, 0, 0, 9, 0, 0, 0, 9);
    split("a flip is pending, but the scene goes to a texture", 0, 0, 1, 1, 0, 0, 2, 2, 0, 0);
    split("the lists", 0, 0, 0, 0, 0, 0, 4, 4, 0, 0);
    memset((void *)&pvr_state, 0, sizeof pvr_state); now = 0;
    const pvr_init_params_t p = { { TA_OPB_OP, 0, TA_OPB_TR, 0, TA_OPB_PT }, TA_KOS_VBUF, 0, 0, 1, TA_OPB_OVF1, 0 };
    pvr_state.vbuf_doublebuf = 1; pvr_allocate_buffers(&p); pvr_init_tile_matrices(true); pvr_state.valid = 1;
    layout();
    scenes("LSLSLSLS", 30, 0, 0, 0, 0);
    scenes("LLLL", 30, 3, 0, 0, 0);
    scenes("SLSSLLSL", 30, 3, 0, 0, 0);
    scenes("LL", 250, 1, 2, 2, 0);
    scenes("LSL", 250, 0, 2, 2, 0);
    scenes("SSS", 250, 0, 2, 4, 0);
    scenes("L.SLL", 30, 1, 2, 4, 0);          /* a large scene waits in set 0 while set 1 is rendered: not to be written over */
    scenes("LL", 2500, 1, 24, 24, 1);
    reg(0, 2, 0, 0); reg(0, 2, 1600, 1600); reg(0, 2, TA_OPB_CAP, TA_OPB_CAP); reg(0, 2, TA_OPB_CAP + 16, 2 * TA_OPB_CAP);
    over(); record();
    reg(1, 0, 0, 0); reg(1, 0, 1600, 1600); reg(2, -1, 1600, 0); reg(3, -1, 0, 0);
    pos_mode = 0;
    for (uint32_t k = 0; k < 9; k++) passes(k % 5 % TA_PASS_MAX + 1);
    slow = 10; passes(3); slow = 0;            /* the ends of the lists take 390 ms: waited for, three timeouts reported a pass */
    puts(bad ? "FAIL" : "PASS");
    return bad != 0;
}
