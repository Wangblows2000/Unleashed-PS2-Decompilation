#ifndef DC_GFX_POLICY_H
#define DC_GFX_POLICY_H
/* Graphics simplification policy (docs/PVR.md "Graphics policy"): fixed draw decisions, one decision point per
 * category.
 *
 *   category    decision point                                         behaviour
 *   shadow      game: the character shadow pass func_00508660 (stencil     not built (dc_gfx_policy.c: its caster list
 *               volumes, alpha test NEVER; ld --wrap)                      is emptied; the pass was never drawn)
 *               src/pvr/gs_pvr.c build_full: offscreen render targets     silhouette pass not drawn; the pass that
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
 *   distance    game: the NN view setters (ld --wrap, dc_gfx_policy.c;      far x DC_GFX_FAR_SCALE (0.6), every
 *               not func_0029DF20, the fixed view of 2D code):
 *               perspective matrix func_00521160 (far = f14), the clip     stage and camera: the NN object cull
 *               planes func_005290F0 (far -> D_0089C790, read by the NN    (func_005157C0 / 005160C0) drops what
 *               object cull func_005157C0 / 005160C0 before any packet     lies past 0.75 far before packet build
 *               build), the camera fog func_000F62A0 (start f12, end       and VU1; the matrix clips the rest;
 *               f13: TObjCamera init, stage fog func_00111890)             fog start / end x 0.75 (signs kept)
 *   distance,   src/platform/dc_nncull.c (the models of a CStageChip,      drawn whole while the nearest point is
 *   course      the owner class set by the displayer dispatch)             within 200 units + 2 radii of the eye
 *
 * Nothing here reads or writes game state other than the owner's vtable word (draw dispatch), the particle cap word
 * and the PARTICLE heap descriptor / free list (read-only meter), and the GS state already decoded by the backend: collision, physics, gameplay logic and hit detection are untouched.
 * GS decisions and counters: src/pvr/gs_pvr.c (linked by every backend harness); game draw dispatch:
 * src/pvr/dc_gfx_policy.c (game link only). tests/pvr/pvrtest_gfx.c checks the GS side. */
#include <stdint.h>

#define DC_GFX_PART_KEEP_BELOW 4   /* draw every effect while the previous frame drew at most this many */
#define DC_GFX_PART_KEEP_1_IN 3    /* otherwise 1 effect instance in N (stable per instance) */
#define DC_GFX_PART_CAP 64         /* the game's live-effect cap D_008714B4 (game: 200) */
#define DC_GFX_BLOB_ALPHA 0x50     /* GS alpha 0..0x80 of the shadow blob centre */
#define DC_GFX_FAR_SCALE 0.6f      /* draw distance: far clip, NN object-cull far and fog start / end (game: 1; b189: 0.75 -> 0.6, fewer objects drawn and culled-in) */

typedef struct {
    uint32_t shadow_drop, shadow_blob, postfx_drop;    /* GS draw states (build_full decisions) */
    uint32_t part_drawn, part_skip, decor_skip, disp;  /* displayer dispatches */
    uint32_t shadow_cut;                               /* character shadow passes with casters, not built */
    uint32_t part_frame, part_prev;                    /* particle draws this / last presented frame */
    uint32_t frames, part_hw;                          /* presented frames; max part_prev (live effects drawn) */
} dc_gfx_stats_t;
extern dc_gfx_stats_t dc_gfx_stats;
void dc_gfx_report(void);   /* "GFX:" line (with the GS-PVR report) */
void dc_gfx_owner_report(void) __attribute__((weak));   /* dc_gfx_policy.c (game link): owner-class histogram */
#endif
