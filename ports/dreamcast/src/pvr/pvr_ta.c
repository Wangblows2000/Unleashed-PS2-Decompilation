/* PVR TA submission layer: per-list RAM arenas -> TA FIFO by DMA (default) or store queues. See pvr_ta.h. */
#include <stdint.h>
#include <string.h>
#include <kos.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include "pvr_ta.h"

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
    memset(ta_cnt, 0, sizeof ta_cnt);
    ta_ovf = 0;
}

static void send_range(int l, uint32_t s, uint32_t e) {
    const uint8_t *src = ta_base[l] + 32 * s;
    uint32_t bytes = 32 * (e - s);
    ta_cur.bytes += bytes; ta_cur.xfers++;
    if (ta_mode == TA_SUBMIT_DMA) {
        /* dma_map_src() writes the arena lines back from the operand cache before the transfer. */
        if (pvr_dma_load_ta(src, bytes, true, NULL, NULL) == 0) return;
        /* DMA busy/failed: fall back to the store queues so the frame stays complete. */
    }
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
        pvr_list_finish();                  /* blank header if empty + end-of-list */
    }
    pvr_scene_finish();
    uint64_t t2 = timer_ns_gettime64();
    ta_cur.wait_ns += t1 - t0; ta_cur.submit_ns += t2 - t1; ta_cur.scene_ns += t2 - t0; ta_cur.scenes++;
}

void ta_frame_end(void) {
    ta_last = ta_cur;
    memset(&ta_cur, 0, sizeof ta_cur);
    memset(ta_cnt, 0, sizeof ta_cnt);
}
