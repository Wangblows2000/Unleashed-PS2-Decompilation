#ifndef DC_GFX_POLICY_H
#define DC_GFX_POLICY_H
/* Graphics simplification policy (docs/PVR.md "Graphics policy"): fixed draw decisions, one decision point per
 * category.
 *
 *   category    decision point                                         behaviour
 *   shadow      src/pvr/gs_pvr.c build_full: offscreen render targets     silhouette pass not drawn; the pass that
 *               classified SHADOW (first non-clear draw untextured) and   projects it onto the ground draws a radial
 *               every draw that samples one                                blob texture with the same geometry and UVs
 *                                                                          (position + grounding kept)
 *   postfx      same: offscreen targets fed from a screen capture          not drawn
 *               (blur / glare / bloom reduction buffers), draws sampling
 *               them, and a screen target sampled into itself. The
 *               present copy (screen target -> another screen target)
 *               is never touched.
 *   particles   game displayer dispatch DisplayerBase_vfunc01 (ld --wrap; every particle effect drawn while at most
 *               dc_gfx_policy.c): owner class NepsTask (vtable 0x00850EF0) DC_GFX_PART_KEEP_BELOW effects drew last
 *                                                                          frame (lone hit / ring / damage cues), else
 *                                                                          1 in DC_GFX_PART_KEEP_1_IN by a stable
 *                                                                          per-instance hash.
 *               spawn: the game's own live-effect cap D_008714B4 (200,     DC_GFX_PART_CAP (64). At the cap the game
 *               read only by the spawn func_002AF480 at 0x2AF534 /         kills its oldest killable effect (node
 *               0x2AF5A0, never written by the game). Fewer live effects   flag b2 == 1) or refuses the spawn with -1,
 *               = fewer PARTICLE-heap (heap 5) allocations = fewer         its own heap-low path: no new code path.
 *               demand-backed RAM pages (docs/MEMORY_FIT.md 15).
 *   decor       same dispatch: owner class in the decor vtable table        not drawn
 *               (GimCommonDecoration 0x00859CD0). Draw only: update,
 *               collision and physics of the object run unchanged.
 *   stage far   CStageChip cull func_001139B0 (ld --wrap): the far-plane     stage chips beyond far * DC_GFX_STAGE_FAR
 *               word D_0089C790 is far * factor during that test only       not drawn this frame; NN models (player,
 *                                                                          enemies, bosses) keep the game's far
 *
 * Nothing here reads or writes game state other than the owner's vtable word (draw dispatch), the particle cap word
 * and the PARTICLE heap descriptor / free list (read-only meter), the far-plane word (stage-chip cull only, the game's
 * value back after it), the stage chip's kind / bounding radius (read), and the GS state already decoded by the
 * backend: collision, physics, gameplay logic and hit detection are untouched.
 * GS decisions and counters: src/pvr/gs_pvr.c (linked by every backend harness); game draw dispatch:
 * src/pvr/dc_gfx_policy.c (game link only). tests/pvr/pvrtest_gfx.c checks the GS side. */
#include <stdint.h>

#define DC_GFX_PART_KEEP_BELOW 4   /* draw every effect while the previous frame drew at most this many */
#define DC_GFX_PART_KEEP_1_IN 3    /* otherwise 1 effect instance in N (stable per instance) */
#define DC_GFX_PART_CAP 64         /* the game's live-effect cap D_008714B4 (game: 200) */
#define DC_GFX_BLOB_ALPHA 0x50     /* GS alpha 0..0x80 of the shadow blob centre */

typedef struct {
    uint32_t shadow_drop, shadow_blob, postfx_drop;    /* GS draw states (build_full decisions) */
    uint32_t part_drawn, part_skip, decor_skip, disp;  /* displayer dispatches */
    uint32_t part_frame, part_prev;                    /* particle draws this / last presented frame */
    uint32_t frames, part_hw;                          /* presented frames; max part_prev (live effects drawn) */
    uint32_t zstates, zstates_fge, fogcol, fogcol_w;   /* depth-tested draw states built / with GS fog (FGE); last
                                                        * FOGCOL (BGR), FOGCOL writes */
} dc_gfx_stats_t;
extern dc_gfx_stats_t dc_gfx_stats;
void dc_gfx_report(void);   /* "GFX:" line (with the GS-PVR report) */
void dc_gfx_owner_report(void) __attribute__((weak));   /* dc_gfx_policy.c (game link): owner-class histogram */
#endif
