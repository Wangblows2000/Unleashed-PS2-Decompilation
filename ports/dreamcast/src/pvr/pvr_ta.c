#include "platform/dc_crumb.h"
#include <stdio.h>
/* PVR TA submission layer: shared chunked RAM pool -> TA FIFO by DMA (default) or store queues. See pvr_ta.h. */
#include <stdint.h>
#include "dc_stats.h"
#include <string.h>
#include <kos.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include "pvr_ta.h"
#include "../dma/dc_dma.h"
#include "../platform/dc_hwwatch.h"
#include <dc/asic.h>

uint8_t ta_pool[TA_NCHUNKS << (TA_CHUNK_SHIFT + 5)] __attribute__((aligned(32)));
uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS];
uint32_t *ta_wp[TA_NLISTS], *ta_we[TA_NLISTS];
uint32_t ta_cnt[TA_NLISTS];
uint32_t ta_used, ta_peak;
uint32_t ta_nfree;
static uint16_t ta_freec[TA_NCHUNKS];
uint32_t ta_ovf;
int ta_mode = TA_SUBMIT_DMA;
int ta_is_open;
ta_frame_stats_t ta_last, ta_cur;

static const pvr_list_t list_id[TA_NLISTS] = { PVR_LIST_OP_POLY, PVR_LIST_PT_POLY, PVR_LIST_TR_POLY };

static void pool_reset(void) {
    if (ta_used > ta_cur.chunks) ta_cur.chunks = ta_used;
    memset(ta_cnt, 0, sizeof ta_cnt);
    for (int l = 0; l < TA_NLISTS; l++) ta_wp[l] = ta_we[l] = NULL;
    if (ta_used > ta_peak) ta_peak = ta_used;
    ta_used = 0; ta_nfree = 0;
}
/* PVR / TA error interrupts (ISTERR; KOS enables them only in PVR_RENDER_DBG builds): each one is a HW-GUARD event
 * (code, ISTERR, frame). Hardware raises them for TA input it rejects (illegal parameter, FIFO overflow) and for
 * ISP / OPB / parameter memory overflows; after a TA input error the TA can stop taking data, so the ch2 DMA feeding it
 * never ends (the dc_dma watchdog then aborts it). Flycast raises the same codes for what it detects, so a pad fails. */
static uint32_t pvr_err_frames;
static void pvr_err(uint32_t code, void *data) {
    (void)data;
    DC_HW_GUARD(HWG_PVR_ERR, code, *(volatile uint32_t *)0xA05F6908u, pvr_err_frames);
}
void ta_init(void) {
    dc_dma_init();
    pool_reset();
    ta_ovf = 0;
    static int err_on;
    if (!err_on) {
        static const uint16_t ev[] = { ASIC_EVT_PVR_ISP_OUTOFMEM, ASIC_EVT_PVR_STRIP_HALT, ASIC_EVT_PVR_PARAM_OUTOFMEM,
                                       ASIC_EVT_PVR_OPB_OUTOFMEM, ASIC_EVT_PVR_TA_INPUT_ERR, ASIC_EVT_PVR_TA_INPUT_OVERFLOW };
        err_on = 1;
        for (unsigned i = 0; i < sizeof ev / sizeof ev[0]; i++) { asic_evt_set_handler(ev[i], pvr_err, NULL); asic_evt_enable(ev[i], ASIC_IRQ_DEFAULT); }
    }
}
uint32_t ta_lim = TA_NCHUNKS;
uint32_t *ta_grow(int l) {
    uint32_t c;
    if (ta_used - ta_nfree >= ta_lim) return NULL;          /* the streamed scene's budget (ta_free_chunks) */
    if (ta_nfree) c = ta_freec[--ta_nfree];
    else if (ta_used < TA_NCHUNKS) c = ta_used++;
    else return NULL;
    ta_chunk[l][ta_cnt[l] >> TA_CHUNK_SHIFT] = (uint16_t)c;     /* ta_cnt[l] is a multiple of TA_CHUNK here */
    uint32_t *p = (uint32_t *)(ta_pool + (c << (TA_CHUNK_SHIFT + 5)));
    ta_wp[l] = p; ta_we[l] = p + 8 * TA_CHUNK;
    return p;
}

/* TA ranges >= TA_DMA_MIN bytes go through the shared DMA queue (src/dma: SH-4 DMAC ch2, FIFO with texture uploads);
 * smaller ones by store queues. Queued TA transfers reach the TA in submission order, so consecutive DMA ranges are
 * not waited for; anything written to the TA by the CPU (SQ range, pvr_list_finish) first waits for the last one. */
#define TA_DMA_MIN 4096u
static dc_dma_ticket ta_pending;
static void ta_sync(void) {
    if (ta_pending) { uint64_t t = DC_STAT_NS(); dc_dma_wait(DC_DMA_PVR, ta_pending); ta_pending = 0; ta_cur.dmawait_ns += DC_STAT_NS() - t; }
}
static void send_bytes(const uint8_t *src, uint32_t bytes) {
    ta_cur.bytes += bytes; ta_cur.xfers++;
    if (ta_mode == TA_SUBMIT_DMA && bytes >= TA_DMA_MIN) {
        dc_dma_ticket t = dc_dma_pvr(src, 0, bytes, DC_DMA_TA, 0, NULL, NULL);   /* writes the range back from cache */
        if (t) { ta_pending = t; ta_cur.dma_xfers++; return; }
        /* rejected: store queues keep the frame complete */
    }
    ta_sync();
    pvr_prim(src, bytes);
}
/* Entries [s,e) of list l: one transfer per run of chunks that follow each other in the pool. */
static void send_range(int l, uint32_t s, uint32_t e) {
    while (s < e) {
        uint32_t c = ta_chunk[l][s >> TA_CHUNK_SHIFT], n = TA_CHUNK - (s & (TA_CHUNK - 1));
        const uint8_t *src = ta_pool + (c << (TA_CHUNK_SHIFT + 5)) + ((s & (TA_CHUNK - 1)) << 5);
        while (s + n < e && ta_chunk[l][(s + n) >> TA_CHUNK_SHIFT] == ++c) n += TA_CHUNK;
        if (n > e - s) n = e - s;
        send_bytes(src, 32 * n);
        s += n;
    }
}

/* ---------------- kick guard ----------------
 * Every PVR render this backend starts goes through ta_open .. ta_close. The guard checks the kick against what the
 * hardware needs and reports each violation on serial as a "PVR-GUARD:" line (tests: expect_absent, so a Flycast run
 * that would hang or corrupt a console fails):
 *  - bad target: a render-to-texture kick without a buffer, with a zero size or a stride below the width / not a
 *    multiple of 4 px. KOS pvr_scene_begin_rtt refuses those WITHOUT starting a scene (the previous scene's list state
 *    stays and the data would go to a closed scene); the scene is not kicked (ta_open returns 0, nothing sent);
 *  - render timeout: pvr_wait_ready gave up (100 ms) - the PVR did not finish / start the previous render;
 *  - YUV overlap: a render started while the movie YUV converter was converting a frame. STARTRENDER resets the
 *    converter on hardware (Flycast models it since 2026-02, 805d014b5): the rest of the frame lands from the texture
 *    base again. ta_yuv_begin / ta_yuv_end keep the PVR idle around every conversion; the movie player reports a
 *    frame the converter did not complete (ta_yuv_end(0)) and a kick from another thread while a conversion runs is
 *    held back until it ends.
 * Lines: the first 8 of each kind, then every 64th (counts in the line). */
static uint32_t g_bad, g_tmo, g_yuv, g_hold;
static void guard_line(uint32_t n, const char *what, uint32_t a, uint32_t b, uint32_t c) {
    if (n <= 8 || !(n & 63)) printf("PVR-GUARD: %s #%lu (%lu %lu %lu)\n", what, (unsigned long)n, (unsigned long)a, (unsigned long)b, (unsigned long)c);
}
volatile int ta_yuv_busy;                   /* a movie frame is being converted (ta_yuv_begin .. ta_yuv_end) */
static kthread_t *volatile yuv_thd;
static int wait_ready(void) {               /* pvr_wait_ready with the timeout reported */
    if (pvr_wait_ready() >= 0) return 0;
    guard_line(++g_tmo, "render timeout", ta_last.lbytes[0], ta_last.lbytes[1], ta_last.lbytes[2]);
    return -1;
}
/* Before the movie player feeds the YUV converter: no render may start until ta_yuv_end. Renders start in the PVR
 * interrupt once a scene's lists are in (ta_busy) and the previous render is done / flipped; so the last kicked scene
 * must have started (pvr_wait_ready) and finished (pvr_wait_render_done). With a scene open here (list streaming:
 * its lists are not complete, its render cannot start before ta_close) only the earlier render is waited for. Kicks
 * from other threads wait in ta_open until ta_yuv_end. */
void ta_yuv_begin(void) {
    yuv_thd = thd_get_current();
    ta_yuv_busy = 1;
    if (!ta_is_open) wait_ready();
    pvr_wait_render_done();
}
void ta_yuv_end(int complete) {
    ta_yuv_busy = 0; yuv_thd = NULL;
    if (!complete) guard_line(++g_yuv, "YUV frame cut by a render start", 0, 0, 0);
}

static uint64_t open_t0, open_t1;
static uint32_t open_b0;
static uint32_t tmo, last_rtt, lw, lh, ls;  /* hang report: the scene whose render is awaited */
/* 1: scene open (send its lists, then ta_close); 0: not kicked (bad target, reported): send nothing. */
int ta_open(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride) {
    if (rtt ? (rw == 0 || rh == 0 || stride < rw || (stride & 3)) : (rw | rh | stride) != 0) {
        guard_line(++g_bad, "bad target", rw, rh, stride);
        return 0;
    }
    if (ta_yuv_busy && yuv_thd != thd_get_current()) {   /* a conversion runs on another thread */
        uint64_t h0 = timer_ms_gettime64();
        if (!g_hold++) printf("PVR-NOTE: kick held while a YUV conversion runs (another thread)\n");
        while (ta_yuv_busy && yuv_thd != thd_get_current()) {
            if (timer_ms_gettime64() - h0 >= 1000) { DC_HW_GUARD(HWG_YUV_HOLD, g_hold, 0, 0); break; }   /* bounded: a frame
                                                     * converts in < 40 ms; a stuck converter must not stop rendering */
            thd_pass();
        }
    }
    open_t0 = DC_STAT_NS(); open_b0 = ta_cur.bytes;
    DC_CRUMB(CR_TA, 0xA, (uint32_t)(uintptr_t)rtt);
    if (wait_ready() < 0) {                 /* previous scene's TA data handed to the renderer; < 0: render timed out */
        extern void dc_hw_report(const char *const *l, int n) __attribute__((weak));
        if (++tmo == 20 && dc_hw_report) {  /* PVR hung (hardware rejects something Flycast accepts): report on screen */
            static char b[4][48]; const char *l[4] = { b[0], b[1], b[2], b[3] };
            snprintf(b[0], 48, "PVR HANG: 20 render timeouts");
            snprintf(b[1], 48, "ISTNRM %08lx ISTERR %08lx", (unsigned long)*(volatile uint32_t *)0xA05F6900u, (unsigned long)*(volatile uint32_t *)0xA05F6908u);
            if (last_rtt) snprintf(b[2], 48, "awaited: rtt %lux%lu stride %lu", (unsigned long)lw, (unsigned long)lh, (unsigned long)ls);
            else snprintf(b[2], 48, "awaited: framebuffer scene");
            snprintf(b[3], 48, "TA B op %lu pt %lu tr %lu", (unsigned long)ta_last.lbytes[0], (unsigned long)ta_last.lbytes[1], (unsigned long)ta_last.lbytes[2]);
            dc_hw_report(l, 4);
        }
    }
    last_rtt = rtt != 0; lw = rw; lh = rh; ls = stride;
    open_t1 = DC_STAT_NS();
    if (rtt ? pvr_scene_begin_rtt(rtt, rw, rh, stride) < 0 : (pvr_scene_begin(), 0)) {   /* (checked above: not reached) */
        guard_line(++g_bad, "bad target (KOS refused)", rw, rh, stride);
        return 0;
    }
    ta_is_open = 1;
    return 1;
}
uint32_t ta_send_list(int l, const ta_seg_t *seg, int nseg, int keep_open) {
    uint64_t t0 = DC_STAT_NS();
    uint32_t b0 = ta_cur.bytes;
    ta_cur.lbytes[l] -= b0;
    pvr_list_begin(list_id[l]);             /* same list still open: continues it (store queues locked again) */
    uint32_t rs = 0, re = 0; int open = 0;
    for (int i = 0; i < nseg; i++) {
        uint32_t s = seg[i].s[l], e = seg[i].e[l];
        if (e <= s) continue;
        if (open && s == re) { re = e; continue; }     /* adjacent: one transfer */
        if (open) send_range(l, rs, re);
        rs = s; re = e; open = 1;
    }
    if (open) send_range(l, rs, re);
    ta_sync();
    if (keep_open) sq_unlock();             /* list left open: no end-of-list; pvr_list_begin locks again */
    else pvr_list_finish();                 /* blank header if empty + end-of-list */
    if (keep_open) ta_cur.submit_ns += DC_STAT_NS() - t0;   /* outside ta_open..ta_close timing */
    ta_cur.lbytes[l] += ta_cur.bytes;
    return ta_cur.bytes - b0;
}
void ta_close(void) {
    DC_CRUMB(CR_TA, 0xC, ta_cur.bytes);
    pvr_err_frames++;
    { dc_dma_ticket t = dc_dma_last(DC_DMA_PVR); if (t) dc_dma_wait(DC_DMA_PVR, t); }   /* texture uploads of this scene */
    pvr_scene_finish();
    ta_is_open = 0;
    if (ta_cur.bytes == open_b0) {          /* nothing but KOS's blank list headers: measured, not an error */
        static uint32_t ne;
        if (++ne <= 4 || !(ne & 255)) printf("PVR-NOTE: empty scene kicked #%lu (rtt %lu)\n", (unsigned long)ne, (unsigned long)last_rtt);
    }
    uint64_t t2 = DC_STAT_NS();
    ta_cur.wait_ns += open_t1 - open_t0; ta_cur.submit_ns += t2 - open_t1; ta_cur.scene_ns += t2 - open_t0; ta_cur.scenes++;
    if (ta_cur.bytes - open_b0 > ta_cur.scene_peak) ta_cur.scene_peak = ta_cur.bytes - open_b0;
}
void ta_scene(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride, const ta_seg_t *seg, int nseg) {
    if (!ta_open(rtt, rw, rh, stride)) return;   /* not kicked (guard line printed) */
    for (int l = 0; l < TA_NLISTS; l++) ta_send_list(l, seg, nseg, 0);
    ta_close();
}
/* Released chunks (list streaming) are handed out again in ascending pool order (free list kept sorted descending,
 * ta_grow pops the end): a list growing after a spill gets adjacent chunks, so send_range keeps long runs (few large
 * DMA transfers; >= DC_DMA_WBACK_ALL_MIN one whole-cache writeback instead of one OCBWB per 32 bytes). Unsorted, the
 * LIFO handed them out in descending order: every chunk its own 4 KiB transfer (stress stg061: 324 transfers/frame
 * instead of ~31, +7 ms of per-line cache writeback). */
void ta_release(int l) {
    if (ta_wp[l]) {
        uint32_t incur = (uint32_t)(ta_wp[l] - (ta_we[l] - 8 * TA_CHUNK)) >> 3;   /* entries in the current chunk */
        uint32_t nch = (ta_cnt[l] - incur) / TA_CHUNK + 1;
        for (uint32_t k = 0; k < nch; k++) {
            uint16_t c = ta_chunk[l][k]; uint32_t j = ta_nfree++;
            while (j && ta_freec[j - 1] < c) { ta_freec[j] = ta_freec[j - 1]; j--; }
            ta_freec[j] = c;
        }
    }
    ta_cnt[l] = 0; ta_wp[l] = ta_we[l] = NULL;
}

void ta_frame_end(void) {
    pool_reset();
    ta_last = ta_cur;
    memset(&ta_cur, 0, sizeof ta_cur);
}
void ta_flush(void) { ta_cur.flushes++; pool_reset(); }
