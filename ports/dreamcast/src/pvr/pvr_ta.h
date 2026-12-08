#ifndef PVR_TA_H
#define PVR_TA_H
/* PVR Tile Accelerator submission layer for the GS backend (src/pvr/gs_pvr.c).
 *
 * The GS backend writes PVR parameter words (32-byte headers / vertices) straight into per-list RAM arenas
 * (OP / PT / TR). One frame may contain several PVR scenes (render-to-texture passes + the screen); a scene is a
 * set of arena ranges per list. ta_scene() opens the scene, sends each list's ranges to the TA and closes it.
 *
 * Submission modes (ta_mode):
 *  TA_SUBMIT_DMA (default): ranges >= TA_DMA_MIN (4 KiB) by SH-4 DMAC ch2 -> TA FIFO through the shared queue of
 *                           src/dma (dc_dma_pvr DC_DMA_TA) straight from the arena; smaller ranges by store queues.
 *                           CPU cost: cache write-back of the arena + DMA setup; the transfer runs on the bus.
 *  TA_SUBMIT_SQ           : store-queue copy (pvr_prim = sq_fast_cpy), the previous dc_gs_pvr.c behaviour. */
#include <stdint.h>
#include <kos.h>

enum { TA_OP = 0, TA_PT = 1, TA_TR = 2, TA_NLISTS = 3 };
enum { TA_SUBMIT_DMA = 0, TA_SUBMIT_SQ = 1 };

#ifndef TA_OP_ENTRIES
#define TA_OP_ENTRIES 12288     /* 384 KiB */
#endif
#ifndef TA_PT_ENTRIES
#define TA_PT_ENTRIES 2048      /*  64 KiB */
#endif
#ifndef TA_TR_ENTRIES
#define TA_TR_ENTRIES 4096      /* 128 KiB */
#endif

typedef struct { uint32_t s[TA_NLISTS], e[TA_NLISTS]; } ta_seg_t;   /* entry ranges [s,e) per list */

extern uint8_t *const ta_base[TA_NLISTS];
extern const uint32_t ta_cap[TA_NLISTS];
extern uint32_t ta_cnt[TA_NLISTS];
extern uint32_t ta_ovf;
extern int ta_mode;

/* 32-byte slot at the end of list l (NULL when the arena is full: counted in ta_ovf). The first longword is
 * written with MOVCA.L by ta_put_vertex() so the cache line is allocated without a read from RAM. */
static inline uint32_t *ta_alloc(int l) {
    if (__builtin_expect(ta_cnt[l] >= ta_cap[l], 0)) { ta_ovf++; return 0; }
    return (uint32_t *)(ta_base[l] + 32 * ta_cnt[l]++);
}
static inline void ta_movca(uint32_t *d, uint32_t w0) {
#if defined(__sh__)
    register uint32_t r0 __asm__("r0") = w0;
    __asm__ __volatile__("movca.l r0,@%1" : : "z"(r0), "r"(d) : "memory");
#else
    d[0] = w0;
#endif
}
/* Copy one 32-byte parameter (header/vertex) into list l. Returns 0 on overflow. */
static inline int ta_put32(int l, const uint32_t *src) {
    uint32_t *d = ta_alloc(l);
    if (!d) return 0;
    ta_movca(d, src[0]);
    d[1] = src[1]; d[2] = src[2]; d[3] = src[3]; d[4] = src[4]; d[5] = src[5]; d[6] = src[6]; d[7] = src[7];
    return 1;
}

typedef struct {
    uint64_t wait_ns, submit_ns, scene_ns;   /* last frame: pvr_wait_ready, list submission, whole ta_scene calls */
    uint64_t dmawait_ns;                     /* last frame: waits for queued TA DMA before CPU writes to the TA */
    uint32_t bytes, xfers, scenes, dma_xfers; /* last frame */
} ta_frame_stats_t;
extern ta_frame_stats_t ta_last, ta_cur;

void ta_init(void);
/* Submit one PVR scene. rtt == NULL: on-screen framebuffer; else render-to-texture into rtt (render_w x render_h,
 * stride_px pixels per row, 16-bit). seg[0..nseg): arena ranges, sent in order per list (adjacent ranges merged). */
void ta_scene(pvr_ptr_t rtt, uint32_t render_w, uint32_t render_h, uint32_t stride_px,
              const ta_seg_t *seg, int nseg);
/* End of frame: reset arenas, roll stats. */
void ta_frame_end(void);
#endif
