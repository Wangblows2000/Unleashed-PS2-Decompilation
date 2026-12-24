#ifndef GS_PVR_EXT_H
#define GS_PVR_EXT_H
/* Extra interface of src/pvr/gs_pvr.c beyond src/platform/dc_gs_pvr.h (measurement, budgets, tests). */
#include <stdint.h>

#define GS_PVR_STATS_RTT 1   /* gs_pvr_stats has rtt / bgcopy / flat_bg / clear_only */
typedef struct {
    uint32_t entries[3];     /* last frame: 32-byte TA parameters per list (OP, PT, TR) */
    uint32_t scenes;         /* last frame: PVR scenes submitted (RTT + screen) */
    uint32_t rtt, bgcopy, flat_bg, clear_only;   /* last frame: RTT scenes, capture copies, flat backgrounds, clear-only scenes not rendered */
    uint64_t gif_ns;         /* last frame: time spent in dc_gs_gif_stream (parse + convert + arena writes) */
    uint64_t build_mark;
    /* since init, captures (scn_dst): rendered in place over the picture the scene starts from (each pixel reads
     * only itself; the RGB565 dither may move it a step) / no VRAM: into one it samples or another target's picture / scene lost */
    uint32_t cap_own, cap_other, cap_lost;
} gs_pvr_stats_t;
extern gs_pvr_stats_t gs_pvr_stats;

typedef struct {
    uint32_t tex, tex_peak;  /* bytes of PVR VRAM held by converted GS textures */
    uint32_t rtt, rtt_peak;  /* bytes held by render-target textures */
    uint32_t deferred;       /* freed, waiting for in-flight frames to retire */
    uint32_t free;           /* pvr_mem_available() */
    uint32_t evictions;
    uint32_t pal_units_used; /* 16-entry palette units referenced by frames not yet rendered */
} gs_pvr_vram_t;

void gs_pvr_set_tex_budget(uint32_t bytes);   /* converted-texture VRAM cap (LRU eviction above it) */
void gs_pvr_vram_usage(gs_pvr_vram_t *u);
void gs_pvr_zfit(float *a, float *b, int *ok); /* current depth fit Zgs = a + b*Q */
/* Native leaf (PVN1) at an SVR payload address: bytes of stub + block + data (what a copy of it must hold), 0 if the
 * address holds no valid stub. __wrap_func_005041B0 sizes the game's payload copies with it. */
uint32_t gs_pvr_leaf_bytes(const void *payload);
/* VRAM of another module that draws may still read: freed when the frame being built has been shown. vdrain: all such blocks at
 * once, after what is recorded has been drawn (1: some were freed). */
void gs_pvr_vfree(void *p, uint32_t bytes);
int gs_pvr_vdrain(void);
#endif
