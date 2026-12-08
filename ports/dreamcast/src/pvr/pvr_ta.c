/* PVR TA submission layer: per-list RAM arenas -> TA FIFO by DMA (default) or store queues. See pvr_ta.h. */
#include <stdint.h>
#include <string.h>
#include <kos.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include "pvr_ta.h"
#include "../dma/dc_dma.h"

static uint8_t arena_op[TA_OP_ENTRIES * 32] __attribute__((aligned(32)));
static uint8_t arena_pt[TA_PT_ENTRIES * 32] __attribute__((aligned(32)));
static uint8_t arena_tr[TA_TR_ENTRIES * 32] __attribute__((aligned(32)));
uint8_t *const ta_base[TA_NLISTS] = { arena_op, arena_pt, arena_tr };
const uint32_t ta_cap[TA_NLISTS] = { TA_OP_ENTRIES, TA_PT_ENTRIES, TA_TR_ENTRIES };
uint32_t ta_cnt[TA_NLISTS];
uint32_t ta_ovf;
int ta_mode = TA_SUBMIT_DMA;
ta_frame_stats_t ta_last, ta_cur;

static const pvr_list_t list_id[TA_NLISTS] = { PVR_LIST_OP_POLY, PVR_LIST_PT_POLY, PVR_LIST_TR_POLY };

void ta_init(void) {
    dc_dma_init();
    memset(ta_cnt, 0, sizeof ta_cnt);
    ta_ovf = 0;
}

/* TA ranges >= TA_DMA_MIN bytes go through the shared DMA queue (src/dma: SH-4 DMAC ch2, FIFO with texture uploads);
 * smaller ones by store queues. Queued TA transfers reach the TA in submission order, so consecutive DMA ranges are
 * not waited for; anything written to the TA by the CPU (SQ range, pvr_list_finish) first waits for the last one. */
#ifndef TA_DMA_MIN
#define TA_DMA_MIN 4096u
#endif
static dc_dma_ticket ta_pending;
static void ta_sync(void) {
    if (ta_pending) { uint64_t t = timer_ns_gettime64(); dc_dma_wait(DC_DMA_PVR, ta_pending); ta_pending = 0; ta_cur.dmawait_ns += timer_ns_gettime64() - t; }
}
static void send_range(int l, uint32_t s, uint32_t e) {
    const uint8_t *src = ta_base[l] + 32 * s;
    uint32_t bytes = 32 * (e - s);
    ta_cur.bytes += bytes; ta_cur.xfers++;
    if (ta_mode == TA_SUBMIT_DMA && bytes >= TA_DMA_MIN) {
        dc_dma_ticket t = dc_dma_pvr(src, 0, bytes, DC_DMA_TA, 0, NULL, NULL);   /* writes the arena back from cache */
        if (t) { ta_pending = t; ta_cur.dma_xfers++; return; }
        /* rejected: store queues keep the frame complete */
    }
    ta_sync();
    pvr_prim(src, bytes);
}

void ta_scene(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride, const ta_seg_t *seg, int nseg) {
    uint64_t t0 = timer_ns_gettime64();
    pvr_wait_ready();                       /* previous scene's TA data handed to the renderer */
    uint64_t t1 = timer_ns_gettime64();
    if (rtt) pvr_scene_begin_rtt(rtt, rw, rh, stride); else pvr_scene_begin();
    for (int l = 0; l < TA_NLISTS; l++) {
        pvr_list_begin(list_id[l]);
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
        pvr_list_finish();                  /* blank header if empty + end-of-list */
    }
    { dc_dma_ticket t = dc_dma_last(DC_DMA_PVR); if (t) dc_dma_wait(DC_DMA_PVR, t); }   /* texture uploads of this scene */
    pvr_scene_finish();
    uint64_t t2 = timer_ns_gettime64();
    ta_cur.wait_ns += t1 - t0; ta_cur.submit_ns += t2 - t1; ta_cur.scene_ns += t2 - t0; ta_cur.scenes++;
}

void ta_frame_end(void) {
    ta_last = ta_cur;
    memset(&ta_cur, 0, sizeof ta_cur);
    memset(ta_cnt, 0, sizeof ta_cnt);
}
