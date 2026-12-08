#ifndef PVR_TA_H
#define PVR_TA_H
/* PVR Tile Accelerator submission layer for the GS backend (src/pvr/gs_pvr.c).
 *
 * The GS backend writes PVR parameter words (32-byte headers / vertices) straight into RAM. One frame may contain several
 * PVR scenes (render-to-texture passes + the screen); a scene is a set of entry ranges per list (OP / PT / TR).
 * ta_scene() opens the scene, sends each list's ranges to the TA and closes it.
 *
 * Storage: one pool of TA_POOL_ENTRIES 32-byte entries shared by the three lists, handed out in 4 KiB chunks (128
 * entries) in frame order. A list is its chunk table ta_chunk[l][]: entry i of list l is entry i % 128 of pool chunk
 * ta_chunk[l][i / 128]; every chunk but the list's last is full, so entry indices (ta_cnt, scene ranges) are the
 * list's logical positions. Chunks of one list that follow each other in the pool are sent as one range. The pool
 * is reset at the end of each frame (ta_frame_end). Previous layout: three fixed arenas (OP 384 + PT 64 + TR 128 KiB).
 *
 * Submission modes (ta_mode):
 *  TA_SUBMIT_DMA (default): ranges >= TA_DMA_MIN (4 KiB) by SH-4 DMAC ch2 -> TA FIFO through the shared queue of
 *                           src/dma (dc_dma_pvr DC_DMA_TA) straight from the pool; smaller ranges by store queues.
 *                           CPU cost: cache write-back of the range + DMA setup; the transfer runs on the bus.
 *  TA_SUBMIT_SQ           : store-queue copy (pvr_prim = sq_fast_cpy), the previous dc_gs_pvr.c behaviour. */
#include <stdint.h>
#include <kos.h>

enum { TA_OP = 0, TA_PT = 1, TA_TR = 2, TA_NLISTS = 3 };
enum { TA_SUBMIT_DMA = 0, TA_SUBMIT_SQ = 1 };

#ifndef TA_POOL_ENTRIES
#define TA_POOL_ENTRIES 5632    /* 176 KiB for all lists: whole src/pvr bss <= the old dc_gs_pvr.c (OP 128 + TR 64 + PT 32 KiB
                                   * arenas); a batch needing more is flushed mid-frame (gs_pvr.c batch_flush), not dropped */
#endif
#ifndef TA_CHUNK_SHIFT
#define TA_CHUNK_SHIFT 7                                /* tests: smaller chunks (tests/pvr pvrtest_flush) */
#endif
#define TA_CHUNK (1u << TA_CHUNK_SHIFT)                 /* entries per chunk (4 KiB) */
#define TA_NCHUNKS (TA_POOL_ENTRIES / TA_CHUNK)

typedef struct { uint32_t s[TA_NLISTS], e[TA_NLISTS]; } ta_seg_t;   /* entry ranges [s,e) per list */

extern uint8_t ta_pool[];
extern uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS];
extern uint32_t *ta_wp[TA_NLISTS], *ta_we[TA_NLISTS];   /* next free slot / end of the list's current chunk */
extern uint32_t ta_cnt[TA_NLISTS];                       /* entries of each list this frame */
extern uint32_t ta_used, ta_peak;                        /* chunks handed out this frame / most in one frame */
extern uint32_t ta_ovf;
extern int ta_mode;

uint32_t *ta_grow(int l);   /* new current chunk for list l (its current one is full); NULL when the pool is used up */

/* Free entries in list l's current chunk (contiguous room for the fast vertex path). */
static inline uint32_t ta_room(int l) { return (uint32_t)(ta_we[l] - ta_wp[l]) >> 3; }
/* Can list l take n more entries (current chunk + unused chunks)? */
static inline int ta_avail(int l, uint32_t n) { return ta_room(l) + (TA_NCHUNKS - ta_used) * TA_CHUNK >= n; }
/* Entry i (< ta_cnt[l]) of list l. */
static inline uint32_t *ta_entry(int l, uint32_t i) {
    return (uint32_t *)(ta_pool + ((uint32_t)ta_chunk[l][i >> TA_CHUNK_SHIFT] << (TA_CHUNK_SHIFT + 5)) + ((i & (TA_CHUNK - 1)) << 5));
}
/* After writing n entries at ta_wp[l] (n <= ta_room(l)). */
static inline void ta_commit(int l, uint32_t n) { ta_wp[l] += 8 * n; ta_cnt[l] += n; }

/* 32-byte slot at the end of list l (NULL when the pool is full: counted in ta_ovf). The first longword is
 * written with MOVCA.L by ta_put_vertex() so the cache line is allocated without a read from RAM. */
static inline uint32_t *ta_alloc(int l) {
    uint32_t *d = ta_wp[l];
    if (__builtin_expect(d == ta_we[l], 0) && !(d = ta_grow(l))) { ta_ovf++; return 0; }
    ta_wp[l] = d + 8; ta_cnt[l]++;
    return d;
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
    uint32_t chunks, flushes;                /* last frame: most pool chunks used by one batch, mid-frame flushes */
} ta_frame_stats_t;
extern ta_frame_stats_t ta_last, ta_cur;

void ta_init(void);
/* Submit one PVR scene. rtt == NULL: on-screen framebuffer; else render-to-texture into rtt (render_w x render_h,
 * stride_px pixels per row, 16-bit). seg[0..nseg): entry ranges, sent in order per list (adjacent ranges and pool-contiguous chunks merged). */
void ta_scene(pvr_ptr_t rtt, uint32_t render_w, uint32_t render_h, uint32_t stride_px,
              const ta_seg_t *seg, int nseg);
/* End of frame: reset the pool, roll stats. */
void ta_frame_end(void);
/* Mid-frame batch flush (gs_pvr.c batch_flush, after its scenes were submitted): reset the pool, keep the frame stats. */
void ta_flush(void);
#endif
