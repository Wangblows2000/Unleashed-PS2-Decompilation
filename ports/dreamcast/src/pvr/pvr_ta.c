#include "platform/dc_crumb.h"
#include <stdio.h>
/* PVR TA submission layer: shared chunked RAM pool -> TA FIFO, all by PVR DMA (no store queues). See pvr_ta.h. */
#include <stdint.h>
#include "dc_stats.h"
#include <string.h>
#include <kos.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include "pvr_ta.h"
#include "../dma/dc_dma.h"
#include <../hardware/pvr/pvr_internal.h>   /* pvr_state: list open/closed bookkeeping done here, without KOS's SQ path */

uint8_t ta_pool[TA_NCHUNKS << (TA_CHUNK_SHIFT + 5)] __attribute__((aligned(32)));
uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS];
uint32_t *ta_wp[TA_NLISTS], *ta_we[TA_NLISTS];
uint32_t ta_cnt[TA_NLISTS];
uint32_t ta_used, ta_peak;
uint32_t ta_nfree;
static uint16_t ta_freec[TA_NCHUNKS];
uint32_t ta_ovf;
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
void ta_init(void) {
    dc_dma_init();
    pool_reset();
    ta_ovf = 0;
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

/* Every range goes through the shared DMA queue (src/dma: SH-4 DMAC ch2, FIFO with texture uploads), so transfers
 * reach the TA in submission order and none is waited for here. A rejected transfer (never for the 32-byte aligned
 * pool; only on a DMA address failure) waits for the queue and is offered again: nothing goes by store queue. */
static dc_dma_ticket ta_pending;                 /* last queued TA transfer (stats; ta_close waits for the queue) */
static void send_bytes(const uint8_t *src, uint32_t bytes) {
    ta_cur.bytes += bytes; ta_cur.xfers++;
    for (int tries = 0; ; tries++) {
        dc_dma_ticket t = dc_dma_pvr(src, 0, bytes, DC_DMA_TA, 0, NULL, NULL);   /* writes the range back from cache */
        if (t) { ta_pending = t; ta_cur.dma_xfers++; return; }
        if (tries) { ta_cur.dropped += bytes; return; }                        /* cannot be DMAed: dropped, counted */
        dc_dma_wait_all();
    }
}
/* List control without store queues (KOS pvr_list_begin / pvr_list_finish lock the SQs and send by SQ): the first list
 * of a scene waits for the TA as KOS pvr_start_ta_rendering does; closing a list DMAs a blank header (an empty list is
 * a hardware error; KOS always sends one) and the end-of-list marker. */
static struct { uint32_t w[16]; } __attribute__((aligned(32))) list_end[PVR_OPB_COUNT];   /* blank header + EOL per list */
static void list_close(void);
static void list_open(pvr_list_t list) {
    if (pvr_state.list_reg_open != PVR_LIST_NONE && pvr_state.list_reg_open != list) list_close();
    if (!pvr_state.ta_checked_ready) {
        pvr_wait_ready();
        if (!pvr_state.vbuf_doublebuf) pvr_wait_render_done();
        pvr_state.ta_checked_ready = 1;
        pvr_state.curr_to_texture = pvr_state.next_to_texture;
        pvr_state.to_txr_rp = pvr_state.next_to_txr_rp;
        pvr_state.to_txr_w = pvr_state.next_to_txr_w;
        pvr_state.to_txr_h = pvr_state.next_to_txr_h;
        pvr_state.to_txr_stride_px = pvr_state.next_to_txr_stride_px;
        pvr_state.to_txr_addr = pvr_state.next_to_txr_addr;
        pvr_state.ta_busy = 1;
    }
    pvr_state.list_reg_open = list;
}
static void list_close(void) {
    pvr_list_t list = pvr_state.list_reg_open;
    if (list == PVR_LIST_NONE) return;
    uint32_t *e = list_end[list].w;
    if (!e[0]) pvr_blank_polyhdr_buf(list, (pvr_poly_hdr_t *)e);   /* words 8-15 stay 0: the end-of-list marker */
    pvr_state.lists_closed |= 1u << list;
    pvr_state.list_reg_open = PVR_LIST_NONE;
    send_bytes((const uint8_t *)e, 64);
}
/* every enabled list closed before pvr_scene_finish (its non-DMA path would close the rest by store queue) */
static void lists_close_all(void) {
    list_close();
    for (int i = 0; i < PVR_OPB_COUNT; i++)
        if ((pvr_state.lists_enabled & (1u << i)) && !(pvr_state.lists_closed & (1u << i))) { list_open((pvr_list_t)i); list_close(); }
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

static uint64_t open_t0, open_t1;
static uint32_t open_b0;
void ta_open(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride) {
    open_t0 = DC_STAT_NS(); open_b0 = ta_cur.bytes;
    DC_CRUMB(CR_TA, 0xA, (uint32_t)(uintptr_t)rtt);
    static uint32_t tmo, last_rtt, lw, lh, ls;  /* hang report: the scene whose render is awaited */
    if (pvr_wait_ready() < 0) {             /* previous scene's TA data handed to the renderer; < 0: render timed out */
        extern void dc_hw_report(const char *const *l, int n) __attribute__((weak));
        if (++tmo == 20 && dc_hw_report) {  /* PVR hung (hardware rejects something Flycast accepts): report on screen */
            static char b[4][48]; const char *l[4] = { b[0], b[1], b[2], b[3] };
            snprintf(b[0], 48, "PVR HANG: 20 render timeouts");
            snprintf(b[1], 48, "ISTNRM %08lx ISTERR %08lx", (unsigned long)*(volatile uint32_t *)0xA05F6900u, (unsigned long)*(volatile uint32_t *)0xA05F6908u);
            snprintf(b[2], 48, "rtt %lu %lux%lu stride %lu", (unsigned long)last_rtt, (unsigned long)lw, (unsigned long)lh, (unsigned long)ls);
            snprintf(b[3], 48, "TA B op %lu pt %lu tr %lu", (unsigned long)ta_last.lbytes[0], (unsigned long)ta_last.lbytes[1], (unsigned long)ta_last.lbytes[2]);
            dc_hw_report(l, 4);
        }
    }
    last_rtt = rtt != 0; lw = rw; lh = rh; ls = stride;
    open_t1 = DC_STAT_NS();
    if (rtt) pvr_scene_begin_rtt(rtt, rw, rh, stride); else pvr_scene_begin();
    ta_is_open = 1;
}
uint32_t ta_send_list(int l, const ta_seg_t *seg, int nseg, int keep_open) {
    uint64_t t0 = DC_STAT_NS();
    uint32_t b0 = ta_cur.bytes;
    ta_cur.lbytes[l] -= b0;
    list_open(list_id[l]);                  /* same list still open: continues it */
    uint32_t rs = 0, re = 0; int open = 0;
    for (int i = 0; i < nseg; i++) {
        uint32_t s = seg[i].s[l], e = seg[i].e[l];
        if (e <= s) continue;
        if (open && s == re) { re = e; continue; }     /* adjacent: one transfer */
        if (open) send_range(l, rs, re);
        rs = s; re = e; open = 1;
    }
    if (open) send_range(l, rs, re);
    if (!keep_open) list_close();           /* blank header + end-of-list, queued behind the list's data */
    if (keep_open) ta_cur.submit_ns += DC_STAT_NS() - t0;   /* outside ta_open..ta_close timing */
    ta_cur.lbytes[l] += ta_cur.bytes;
    return ta_cur.bytes - b0;
}
void ta_close(void) {
    DC_CRUMB(CR_TA, 0xC, ta_cur.bytes);
    lists_close_all();
    ta_pending = 0;
    { dc_dma_ticket t = dc_dma_last(DC_DMA_PVR); if (t) dc_dma_wait(DC_DMA_PVR, t); }   /* this scene's TA data and texture uploads */
    pvr_scene_finish();
    ta_is_open = 0;
    uint64_t t2 = DC_STAT_NS();
    ta_cur.wait_ns += open_t1 - open_t0; ta_cur.submit_ns += t2 - open_t1; ta_cur.scene_ns += t2 - open_t0; ta_cur.scenes++;
    if (ta_cur.bytes - open_b0 > ta_cur.scene_peak) ta_cur.scene_peak = ta_cur.bytes - open_b0;
}
void ta_scene(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride, const ta_seg_t *seg, int nseg) {
    ta_open(rtt, rw, rh, stride);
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
