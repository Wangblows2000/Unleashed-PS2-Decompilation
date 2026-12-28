/* GS -> PowerVR2 backend, version 2 (src/pvr). Drop-in replacement for src/platform/dc_gs_pvr.c: implements the
 * same public interface (src/platform/dc_gs_pvr.h). Ledger and measurements: docs/PVR.md.
 *
 * Input: the PS2 GIF stream (PATH1/2/3, from DMA ch1 DIRECT, ch2, GIF FIFO, VU1 XGKICK).
 * Output: PVR parameter words written straight into the TA submission arenas (pvr_ta.c), sent to the TA by DMA.
 *
 * Mapping decisions (changes against dc_gs_pvr.c marked [v2])
 *  - Coordinates: window = (XYZ - XYOFFSET) / 16. Screen-class targets (FBW*64 >= 512 or a displayed FBP) are
 *    scaled to 640x480 from the DISPLAY size (fallback FBW*64 x 448); other targets render 1:1 [v2].
 *  - [v2] Render targets: every GS FRAME.FBP is a target. Draws are recorded per target in "scenes" (one PVR
 *    scene each). Sampling a target (TEX0.TBP0 inside its pages) seals its open scene; sealed scenes render, in
 *    seal order, into a VRAM texture (PVR render-to-texture, RGB565, power-of-two pitch); the displayed target's
 *    last scene renders to the framebuffer. A scene that continues a target with existing content starts with a
 *    copy of that content (ping-pong buffers) unless its first primitive is a full-target opaque sprite (clear).
 *    TBP0 offsets inside a target are mapped through the GS page/block layout (PSMCT32 / PSMCT16).
 *  - [v2] Depth: PVR z must be 1/w for perspective-correct texturing. STQ primitives use z = Q. The GS Z of STQ
 *    vertices is fitted as Zgs = a + b*Q (exact for a projective transform; extremes of Q in the frame are used);
 *    non-STQ primitives then use z = (Zgs - a) / b, so STQ and non-STQ geometry share one depth scale. Until a
 *    fit exists: z = Zgs / 2^zbits. z is clamped to >= 1e-8; the background plane depth is 0.  2D STQ vertices: Q = 1
 *    (left at 1, not 1/w) with a Zgs off the fit ((Zgs - a) / b outside 1 +- 1%; UI is drawn at Zgs near the top) take
 *    the non-STQ depth and are no fit samples (z = Q = 1 put depth-tested UI behind any geometry nearer than w = 1).
 *    GS Z beyond the Z buffer format's maximum (ZBUF.PSM: Z24 0xFFFFFF, Z16 / Z16S 0xFFFF) is stored clamped by the
 *    GS: depth (non-STQ and 2D STQ) is mapped from the clamped Z; fit samples keep the vertex Z (the projective line).
 *    GS ZTEST GEQUAL/GREATER/ALWAYS/NEVER -> PVR GEQUAL/GREATER/ALWAYS/NEVER; ZBUF.ZMSK or TEST.ZTE = 0 (the GS
 *    neither tests nor writes Z) -> depth write off.
 *  - Lists: ABE -> TR (autosort off = GS submission order); alpha test GEQUAL/GREATER/NOTEQUAL w/o ABE -> PT;
 *    else OP. FBMSK hiding RGB (depth-only pass) -> TR with blend ZERO,ONE. [v2] Order preservation: a primitive
 *    without depth test or without depth write (ZMSK) that would go to OP/PT after a TR primitive in the same scene
 *    goes to TR (OP: ONE/ZERO; PT: SRCALPHA/INVSRCALPHA), an OP one after a PT primitive goes to PT, so 2D layering
 *    and depth-tested overlays keep GS order.  PT: the GS alpha reference through the vertex alpha table (alut_p).
 *  - Blend: GS (A-B)*C+D is solved into coefficients on Cs and Cd; (0,1,As,1-As) map to ZERO/ONE/SRCALPHA/INVSRCALPHA.
 *    C=FIX is approximated by vertex alpha = FIX (texture alpha ignored); Ad is treated as 1. Subtractive and other
 *    unsupported forms fall back to SRCALPHA/INVSRCALPHA (logged once).
 *  - Colour: PS2 0x80 = 1.0 -> 255 (values above 0x80 saturate: no overbright). TFX MODULATE -> MODULATEALPHA,
 *    DECAL -> white vertex colour + MODULATEALPHA (exact), HIGHLIGHT* ~ MODULATE. IIP=0 is drawn Gouraud with the
 *    per-vertex colours (identical when the game sets one colour per prim).
 *  - Sprites -> quads; lines/points -> 1px quads; tri strips stay PVR strips; fans/lists -> single triangles.
 *  - Textures: GS IMAGE uploads are stored raw (<=1 MiB each) and converted lazily at first TEX0 use straight into
 *    twiddled PVR VRAM: CT32 -> RGB565/ARGB1555/ARGB4444 by alpha content, CT24 -> RGB565, CT16 -> ARGB1555,
 *    T8/T4 -> PVR PAL8/PAL4. CT32 uploads reinterpreted as T8/T4 use the swizzle recovered in assets/tools/svr.py.
 *    Pre-converted VQ textures are bound by TBP0 through dc_gs_pvr_bind_dt().
 *    [v2] VRAM: textures are stamped with the frame that used them; when VRAM is short, least-recently-used
 *    re-creatable textures whose frames have finished rendering are evicted. Frees are deferred until the frames
 *    that reference the memory have retired (KOS page-flip count snapshotted per frame + 3 flips, see retired()).
 *    [v2] Palettes: CLUTs are cached persistently in palette RAM (4 banks of 256 / 64 of 16, ARGB8888) keyed by
 *    (CBP, CSA, CPSM, upload id); a bank is only rewritten when no in-flight frame uses it. When no bank is free,
 *    the texture is converted with the CLUT applied (direct colour), so any number of CLUTs per frame is exact.
 *  - [v2] Vertex fast path: PACKED {RGBAQ,ST,UV,FOG}+XYZ2/XYZF2 strips and triangle lists with clean state go
 *    through specialised per-layout functions writing TA vertices straight into the arena (packed_fast);
 *    re-sending a register with its current value keeps the state and header (SETR).
 *  - Scene: finished when DISPFB1/2.FBP changes (double buffer flip) or dc_gs_pvr_flip(). */
#include "platform/dc_crumb.h"
#include "platform/dc_hwwatch.h"   /* dc_perf_lost */
#include "platform/dc_gspacket.h"
#include "../mem/dc_vmem.h"
#include "../mem/dc_cold.h"
#include "../mem/dc_pvrmem.h"   /* the VRAM allocator (weak: harnesses keep KOS's) */
/* weak: the backend test harnesses (tests/pvr) link without the cold-code pager */
extern unsigned dc_cold_l2_grow(uint32_t vram_free) __attribute__((weak));
extern uint32_t dc_cold_l2_release(uint32_t bytes) __attribute__((weak));
extern uint32_t dc_cold_l2_release_idle(uint32_t bytes) __attribute__((weak));
extern uint32_t dc_cold_l2_release_keep(uint32_t bytes) __attribute__((weak));
extern int dc_cold_l2_release_span(uint32_t bytes, int code) __attribute__((weak));   /* a contiguous run of L2 slots: one hole of >= bytes (code 0: no unique code page in it) */
extern unsigned dc_vm_vraw_grow(uint32_t vram_free) __attribute__((weak));   /* src/mem/dc_vmem.c raw tier: ANON pages the codec */
extern uint32_t dc_vm_vraw_release(uint32_t bytes) __attribute__((weak));    /* refuses, in VRAM (docs/MEMORY_FIT.md 19.20) */
extern unsigned dc_zvram_grow(uint32_t vram_free) __attribute__((weak));     /* src/mem/dc_zvram.c: compressed ANON blocks in */
extern uint32_t dc_zvram_release(uint32_t bytes) __attribute__((weak));      /* VRAM zframes (whole 64 KiB zframes back to RAM) */
extern uint32_t dc_zvram_release_run(uint32_t bytes) __attribute__((weak));  /* adjacent zframes: one hole for a large target */
#define ZV_RUN_MIN (256u << 10)                                               /* = DC_ZV_RUN_MIN (src/mem/dc_zvram.h) */
extern void dc_vm_note_consumed(uint32_t va, uint32_t len) __attribute__((weak));
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <malloc.h>
#include <kos.h>
#include <arch/timer.h>
#include "dc_gs_pvr.h"
#include "third_party/file_dctex.h"
#include "pvr_ta.h"
#include "ta_fog.h"
#include "gs_pvr_ext.h"
#include "dc_vu1_ta.h"
#include "dc_strip_s.h"
/* dc_vu1_native.c's open batch (dc_vu1.h); weak: the backend harnesses have no kernels */
extern dc_vu1_ta_t dc_vu1n_fb_k __attribute__((weak)); extern uint32_t dc_vu1n_fb_last[12] __attribute__((weak)), dc_vu1n_fb_gen __attribute__((weak)); extern const uint32_t *dc_vu1n_fb_g __attribute__((weak)); extern uint32_t dc_vu1n_fb_pfx __attribute__((weak));
#include "dc_gfx_policy.h"
#include "dc_stats.h"
/* VU1 strip batch (dc_vu1_ta.h): the kernel keeps a batch open across VU program runs, with entries behind k->d not
 * committed yet.  Every external entry that can touch the GS state, the TA pool or the counters ends it first
 * (gs_pvr_vu_* excepted: the kernel's own calls).  Weak fallbacks for builds without the kernel side. */
/* the words a texture packet and the draw after it read and write (gs_pvr_run.h, gs_pvr_set.h, view_get), and those every run asks when it opens, side by side: a few
 * cache lines instead of one each */
#define PVR_HOT __attribute__((section(".data.gs_pvr_hot")))
__attribute__((weak)) volatile uint32_t dc_vu1_ta_sopen;
__attribute__((weak)) void dc_vu1_ta_close(void) { }
/* vb_gate: the open VU1 batch's state word, for gs_pvr_vu_next / gs_pvr_vu_fuse.  Bit 0: a batch is open (vb.on) and
 * nothing but gs_pvr_vu_next / fuse / grow ran since the begin or next that set it, so what they left still holds: a
 * clean draw state (dirty 0), on-target (cur.ok), the parser between tags (gif_left 0).  Bit 1: the list header of that
 * state is in the current segment (list_ready would write nothing).  Every external entry clears it here (all of them
 * but the gs_pvr_vu_* calls and the ones that touch no draw / list / parser state: leaf-size queries, reports of
 * counters, init), as do gs_pvr_vu_off / begin / end; with the word clear next and fuse make the full tests, as before.
 * The kernels (dc_vu1_native.c ta_direct / ta_iv_run / ta_iv_fuse, dc_vu1_native2.c nc_fuse: the only callers) end
 * every begin that returned 1 at once or through dc_vu1_ta_close with dc_vu1_ta_sopen set, and call next / fuse only
 * with it set; nothing here depends on that. */
/* The word lives in the low 3 bits of gs_pvr_vu_fgen (bit 2: the open batch is a strip batch, STQ or untextured (VU_STQ), what
 * gs_pvr_vu_fuse needs besides bits 0-1), so an external entry clears the gate and moves the generation with ONE store.
 * gs_pvr_vu_fgen (dc_vu1_ta.h): a value that changes at every point where gs_pvr_vu_fuse's answer can change other
 * than by the kernel's own next (fast join) / fuse / fuse_done calls and entry writes.  Bits 3-31: a serial, new at
 * each such point inside the gs_pvr_vu_* entries that leave a batch usable (begin, next's full path, grow); 0 = the
 * whole word after an external entry (all register writes, draws, uploads, flips, flushes come through one) and after
 * off / end / end_iv / skip.  A fuse that succeeds while the serial is 0 takes a new one, so the kernel never caches
 * the value 0, and no nonzero value comes twice. */
extern uint32_t gs_pvr_vu_fgen;
uint32_t gs_pvr_vu_froom;   /* dc_vu1_ta.h: ta_free_chunks() * TA_CHUNK as fuse / fuse2 saw it */
#define vb_gate (gs_pvr_vu_fgen & 7u)
#define VU_FGEN(g) (gs_pvr_vu_fgen = (++vu_fser << 3) | (g))
static void vu_close(void);
#define VU_SCLOSE1() do { if (__builtin_expect(dc_vu1_ta_sopen != 0, 0)) vu_close(); gs_pvr_vu_fgen = 0; } while (0)   /* the kept meshes stay (dc_strip_s.h): only state changes behind it */
#define VU_SCLOSE() do { DC_TP_SYNC(); VU_SCLOSE1(); } while (0)
#pragma GCC push_options
#pragma GCC optimize("O2")
#include "pvr_hash_bulk.h"
#pragma GCC pop_options
#include "pvrtex.h"
#include "../dma/dc_dma.h"

#define UPL_MAX 352   /* GS uploads (textures + CLUTs in GS memory), live or asleep (gs_pvr_set.h; those give way); a table full of
                       live ones leaves new uploads unidentified (their textures undrawn). Peak 279 slots (stg061 -> stg174 -> stg031;
                       142 live), 235 in night 0x3C */
#define VIEW_MAX 256   /* (live views' peak in the logs of c20 to c22: 142; a full table: view_valloc, view_palloc) */
#define REPORT_FRAMES 120
#define TGT_MAX 8
/* PVR vertex buffer: one per KOS buffer set (at VRAM 0 and 0x400000), each holds one scene's parameter data; this is the large
 * scene's, set 0 (pvr_ta.h TA_OPB_OVF; what set 1 takes always fits). The TA
 * stops storing at its end (TA_VERTBUF_END: that scene loses geometry), so the backend never sends a scene that could
 * pass it. Bound for entries not looked at: TA input bytes times TA_VRAM_NUM / TA_VRAM_DEN (5 / 4): the TA stores a
 * strip as units of <= 6 triangles (pvr_ta.h TA_PCW_STRIP6), each a 12-byte ISP/TSP/TCW header and its vertices (20-28 B
 * for a 32-byte input vertex: xyz, uv, base, offset), a unit after the first repeating the 2 vertices before it: 6 input
 * vertices (192 B) -> 12 + 8 x 28 = 236 B (1.229), a first unit or a short strip (with its 32-byte header, or the
 * 3-entry strips of fans and ADC restarts) <= 1.0. "used max" after "vbuf" in the GS-PVR line is KOS
 * vtx_buffer_used_max: the real bytes. Hardware only: flycast never advances TA_ITP_CURRENT for the Dreamcast TA
 * (reads 0) and does not enforce TA_VERTBUF_END, so no emulator run shows either.
 *  - a scene from the pool alone: <= TA pool (128 KiB) x 5/4 + 16 KiB (asserted below);
 *  - a streamed scene: the bytes stored for what was sent (5/4, or counted by ta_pack) + 5/4 of the pool <= the buffer; past it
 *    pool_short cuts the scene mid-frame (capture + background copy, depth not carried over: what is drawn after the
 *    cut covers nearer geometry drawn before it).
 * Size: Dragon Road's start, the arch and bridge in view, stores 804 KB as sent by the game and 576 KB without the
 * strips that draw nothing (2026-12-22; it was cut at 396 KB of input: the courtyard floor lost under the lake and the
 * rocks below it); the 0x3C night street sends about 410 KiB, stores less. 640 KiB a set until 2026-12-23: Eggmanland stored up to
 * 579 KiB before it was cut (its floor drawn over Sonic, black holes in it); now 1,043 KiB for set 0, in the same memory. */
/* DC_GS_PVR_VBUF: pvr_ta.h */
/* the compressed ANON store's VRAM (src/mem/dc_zvram.c): what two sets of 1 MiB + 3 x OPB overflow took more, 13
 * zframes (it yields them to textures and captures) */
#define DC_GS_PVR_ZVRAM (DC_GS_PVR_VBUF <= (1136u << 10) ? 864u << 10 : 0u)
#define TA_VRAM_NUM 5u
#define TA_VRAM_DEN 4u
#define TA_ENTRY_VRAM (32u * TA_VRAM_NUM / TA_VRAM_DEN)   /* per entry not looked at; less where the writer said so (ta_less) */
#ifndef SCN_MAX
#define SCN_MAX 24     /* PVR scenes per batch (frame, or up to a mid-frame flush) */
#endif
#define SEG_MAX 96     /* scene segments per batch */
#define ZQ_MAX 384     /* deferred VRAM frees (12 B each) */
#define ZMIN 1e-8f

/* ---------------- stats / logging ---------------- */
static struct {
    unsigned frames, prims, verts, dropped, off_target, no_tex, uploads, upl_bytes,
             hits, vram_fail, unsupported, evict, evict_bytes, baked, pal_new, pal_hit, scenes, rtt_scenes, bgcopy, flat_bg, clear_only,
             promoted, zfit, fastv,
             fog_t, fog_v /* runs opened with the table's fog, with the vertices' */, flush_scn, flush_pool, flush_done /* pool full, no scene open: nothing cut */, flush_opb /* of flush_pool: the scene's object pointers (opb_ok) */, flush_split, dispfb_w, dispfb_chg, dispfb_tick, flip_empty, frame_scenes, l2l,   /* mid-frame flushes */
             pt_op, pt_keep, pt_lock, t4baked,   /* alpha tests that cannot fail -> OP (states), PT kept, PT forced by a vertex */
             spills, strm_scenes, strm_kib, present, late, again /* headers not sent again (state_again) */, late_pt /* of them punch-through with holes */, shut /* strm_shut */, raise, clip_n /* strips before a clip change (clip_to) */, passes /* streamed scenes gone on with new lists (pass_next) */, uv16 /* headers (uv16) */, flush_vb,   /* list streaming (list_spill); opaque states drawn after their list's end (late_tr), punch-through ones behind those (strm_order); of flush_pool: the scene's vertex buffer full */
             zq_wait, zq_force,   /* deferred-free queue full: waited for the PVR / freed the oldest early */
             flush_vram,          /* VRAM short, deferred frees of this frame: everything rendered mid-frame (vram_drain) */
             fskip,               /* skipped game frames (skip_flip: nothing rendered, presented or aged) */
             vram_short, vram_kos; /* allocations given up (not enough VRAM in all after every release) / allocator refusals */
    unsigned cut_kib;     /* frames cut by the TA pool: most KiB of one (stored for its streamed scenes, input of the rest) */
    uint64_t build_ns, fast_ns, pack_ns, opb_ns; uint32_t pack_n, opb_near, opb_look;
} S;
/* VU1 direct path counters (report line GS-PVR VU): begin refusals by reason, accepted begins, dirty at begin, next(),
 * PRIM writes that change only the primitive type (bits 0-2) and of those the ones kept without a rebuild (PRIMSW) */
#ifdef GS_PVR_VUSTATS
static struct { unsigned r_tag, r_room, r_zhaz, r_off, r_amin, b_strip, b_fan, d_strip, d_fan, n_ok, n_ref, n_fuse; } VS;
#define VSC(x) (VS.x++)
#define VSA(x, n) (VS.x += (n))
#else
#define VSC(x) ((void)0)
#define VSA(x, n) ((void)0)
#endif
static uint64_t l2l_last __attribute__((unused));   /* BITBLTBUF of the last local->local transfer (ignored; display log) */
gs_pvr_stats_t gs_pvr_stats;
static uint32_t warned[2];
static void warn_once(int id, const char *msg) {
    if (warned[id >> 5] >> (id & 31) & 1) return;
    warned[id >> 5] |= 1u << (id & 31);
    S.unsupported++;
    printf("GS-PVR: %s\n", msg);
}

/* ---------------- GS state ---------------- */
static struct {
    /* By use, a cache line each: attributes and fog colour | a material's four | test, buffers, scissor. Context 2 (c[1]) is only a two-layer material's */
    uint64_t prim, prmode, prmodecont, fogcol;                                 /* (64 bits each: gw_reg) */
    struct { uint64_t tex0, tex1, clamp, alpha, test, zbuf, frame, scissor, xyoff; } c[2];
    uint64_t texa, bitbltbuf, trxpos, trxreg, trxdir;
    float s, t, q;
    uint32_t u, v, r, g, b, a, fog;
    uint32_t disp_w, disp_h, last_fbp[2], disp_fbp;
} gs __attribute__((aligned(32))) = { .prmodecont = 1, .q = 1.0f };

/* ---------------- frame clock (resource retirement) ----------------
 * frame_no = index of the frame being built (1-based; incremented when a frame with an on-screen scene is
 * submitted). A resource stamped with frame f may be reused when retired() >= f. RTT renders always precede the
 * on-screen render of their frame.
 * KOS counts one page flip (pvr_stats_t.frame_count) per completed on-screen render. The flip count is snapshotted
 * when frame f is submitted; at that moment at most two earlier on-screen renders can still be unflipped (one
 * rendered and waiting for vblank, one queued), so f has been displayed - and everything it read released - once
 * GS_PVR_FLIP_MARGIN (3) more flips were counted. Safe with renders submitted by other code (KOS direct users),
 * which a plain "flips since init" count is not; costs up to two frames of extra resource lifetime. */
#define GS_PVR_FLIP_MARGIN 3
/* what every state build and texture look-up asks, in one cache line (one base address in the code); the second line: the uploads' tables */
static struct {
    union { struct { uint8_t tgr_chg_, dtm_any_, dtm_chg_; }; uint32_t odd; };   /* odd 0: no DT binding, the targets' span is right */
    uint32_t dirty_, tgr_lo_, tgr_hi_, serial_ctr_, pd_n_, frame_no_; const struct kst *kl;
    int tv_ci_, nus_, view_t4baked_; uint32_t us_gen_, park_tick_;
    /* a strip run's begin and end (gs_pvr_vu_run .. gs_pvr_tp_flush), two lines */
    int cur_sgt_ __attribute__((aligned(32))); float rs_z_; uint32_t strm_done_, rs_n_, vu_fser_, lserial_[TA_NLISTS];
    uint32_t *strip_last_; int strip_open_, vn_, vq_list_; uint32_t vq_end_, frame_prims_; int cur_seg_, cur_scn_;
} gs_pvr_hot __attribute__((aligned(32))) = { .tgr_chg_ = 1, .dtm_chg_ = 1, .dirty_ = 1u /* D_ALL */, .tgr_lo_ = 0xFFFFFFFFu, .serial_ctr_ = 1, .frame_no_ = 1, .tv_ci_ = -1, .cur_sgt_ = -1, .cur_scn_ = -1, .cur_seg_ = -1, .rs_z_ = 1.0f };
#define tgr_chg gs_pvr_hot.tgr_chg_
#define dtm_any gs_pvr_hot.dtm_any_
#define dtm_chg gs_pvr_hot.dtm_chg_
#define dirty gs_pvr_hot.dirty_
#define tgr_lo gs_pvr_hot.tgr_lo_
#define tgr_hi gs_pvr_hot.tgr_hi_
#define serial_ctr gs_pvr_hot.serial_ctr_
#define pd_n gs_pvr_hot.pd_n_
#define frame_no gs_pvr_hot.frame_no_
#define tv_ci gs_pvr_hot.tv_ci_
#define nus gs_pvr_hot.nus_
#define view_t4baked gs_pvr_hot.view_t4baked_
#define us_gen gs_pvr_hot.us_gen_
#define park_tick gs_pvr_hot.park_tick_
#define cur_seg gs_pvr_hot.cur_seg_
#define cur_scn gs_pvr_hot.cur_scn_              /* seg_scn[cur_seg]; -1 no segment open */
#define cur_sgt gs_pvr_hot.cur_sgt_              /* that scene's target, whose open one it is (a sealed one's segment is closed: scene_seal); -1 */
#define rs_z gs_pvr_hot.rs_z_
#define strm_done gs_pvr_hot.strm_done_
#define rs_n gs_pvr_hot.rs_n_
#define vu_fser gs_pvr_hot.vu_fser_
#define lserial gs_pvr_hot.lserial_
#define strip_last gs_pvr_hot.strip_last_
#define strip_open gs_pvr_hot.strip_open_
#define vn gs_pvr_hot.vn_
#define vq_list gs_pvr_hot.vq_list_
#define vq_end gs_pvr_hot.vq_end_
#define frame_prims gs_pvr_hot.frame_prims_
static uint32_t ret_frames, fc_snap[8];
static uint32_t pvr_flips(void) { pvr_stats_t st; pvr_get_stats(&st); return (uint32_t)st.frame_count; }
static uint32_t retired(void) {
    /* snapshots are monotonic: the newest retired frame of the last 8 implies all earlier ones */
    uint32_t fc = pvr_flips(), lo = frame_no > 8 ? frame_no - 8 : 1;
    for (uint32_t h = frame_no - 1; h >= lo && h > ret_frames; h--)
        if ((int32_t)(fc - fc_snap[h & 7]) >= GS_PVR_FLIP_MARGIN) { ret_frames = h; break; }
    return ret_frames;
}

/* ---------------- VRAM accounting / deferred free ---------------- */
static struct { pvr_ptr_t p; uint32_t bytes, stamp; } zq[ZQ_MAX];
static int nzq;
static uint32_t vram_tex, vram_rtt, vram_zq, vram_tex_peak, vram_rtt_peak;
static void zq_reap(void) {
    if (!nzq) return;
    uint32_t r = retired();
    for (int i = 0; i < nzq; )
        if (zq[i].stamp <= r) { pvr_mem_free(zq[i].p); vram_zq -= zq[i].bytes; zq[i] = zq[--nzq]; } else i++;
}
static void vfree(pvr_ptr_t p, uint32_t bytes, uint32_t stamp) {
    if (!p) return;
    if (stamp <= retired()) { pvr_mem_free(p); return; }
    if (nzq == ZQ_MAX) zq_reap();
    if (nzq == ZQ_MAX) {   /* full: when the PVR has drawn what it was given (with a scene open here: the earlier ones), nothing reads the
                            * blocks of earlier frames any more (their scenes went out at the flip at the latest) */
        S.zq_wait++; ta_wait_idle();
        for (int i = 0; i < nzq; )
            if (zq[i].stamp < frame_no) { pvr_mem_free(zq[i].p); vram_zq -= zq[i].bytes; zq[i] = zq[--nzq]; } else i++;
    }
    if (nzq == ZQ_MAX) {   /* all of this frame: one goes early, what is drawn with it may show other texels */
        S.zq_force++; dc_perf_lost++; nzq--; pvr_mem_free(zq[nzq].p); vram_zq -= zq[nzq].bytes;
    }
    zq[nzq].p = p; zq[nzq].bytes = bytes; zq[nzq].stamp = stamp; nzq++; vram_zq += bytes;
}
#ifndef DC_NOSTATS
static kthread_t *draw_thd;                 /* the free queue and the batch belong to it (dc_gs_pvr_flip) */
static void vthd(void) { static uint32_t n; if (draw_thd && thd_get_current() != draw_thd && n++ < 8) { ta_guard_n++; printf("PVR-GUARD: VRAM freed by thread %s, which does not draw\n", thd_get_label(thd_get_current())); } }
#endif
uint32_t gs_pvr_frame_no(void);
uint32_t gs_pvr_frame_no(void) { return frame_no; }             /* the picture being built (dc_strip.c kept_light) */
void gs_pvr_vfree(pvr_ptr_t p, uint32_t bytes) { DC_STAT(vthd()); vfree(p, bytes, frame_no); }   /* another module's block, drawn up to now (movie) */

/* ---------------- prepared vertex / draw state ---------------- */
typedef struct { float x, y, z, u, v; uint32_t argb, oargb; } pv_t;
static struct {
    pvr_poly_hdr_t hdr;
    int list;
    int stq, decal, ztest, promoted, use_fix, force_a;   /* stq .. pt_need: kst_t.s; promoted: 2 an opaque state in TR */
    uint32_t avmin;                 /* alpha test moved to OP: lowest GS vertex alpha that keeps it unfailable (0: none) */
    uint32_t pt_need;               /* PT alpha test: lowest passing GS fragment alpha (fk_build's alpha table; 0: none) */
    uint32_t serial;
    int clip_en;
    uint32_t cr;                    /* clip in one word, as scn_t.cr; 0: none */
    uint32_t reads;                 /* the screen capture buffer it samples (bit) */
    int ok, tgt, ctx;               /* ctx: register context (CTXT of PRIM, or of PRMODE) */
    int textured, fge, rtt;         /* rtt: samples a render target */
    uint32_t gk;                    /* what kst_t.te says of FRAME, ZBUF and the clip (geo_build) */
    uint32_t fixalpha;
    uint32_t late; int late_l;      /* late_tr: header list type + 1 and list of the state while it draws in the translucent list */
    uint32_t clip[8];               /* the user clip entry (tiles) */
    float scx0, scy0, scx1, scy1;   /* scissor in PVR pixels */
} cur __attribute__((aligned(32)));
/* fk: the current state's vertex conversion constants (build_state, fk_build).  kx .. mode in dc_vu1_ta_t's order (fk_copy) */
typedef struct {
    float kx, ky, ofx, ofy, ua, ub, va, vb, fu0, fv0, zsub, zmul, zadd;   /* ua .. vb: 0 without a texture; fu0, fv0: 0 (vu_consts) */
    uint32_t fogmask, rgbor; const uint8_t *alut, *c8; uint32_t mode; int zok;   /* zok: depth fit (zsub, zmul = a, 1 / b) */
    float uf, vf, zscale;
    uint32_t zmax;                  /* largest Z the Z buffer format stores (ZBUF.PSM): the GS clamps vertex Z to it */
    uint32_t geo;                   /* kx .. ofy or the target's size are others than, bit 0: gs_pvr_vu_run_open's last, bit 1: gs_pvr_vu_run's, bit 2: gs_pvr_vu_window's */
} fk_t;
static fk_t fk __attribute__((aligned(8)));
/* draw state to rebuild, and why: bit 1 + n for the n-th 64-bit word of gs (gw_reg's index), D_UPL: textures were sent, D_ALL: anything */
#define D_ALL 1u
#define D_UPL (1u << 31)
#define D_BIT(f) (1u << (offsetof(__typeof__(gs), f) / 8 + 1))
#define D_TEX (D_UPL | D_BIT(c[0].tex0) | D_BIT(c[1].tex0))
#define D_LOOK (D_BIT(prim) | D_BIT(prmode) | D_BIT(prmodecont) | D_BIT(c[0].alpha) | D_BIT(c[1].alpha) | D_BIT(c[0].test) | D_BIT(c[1].test))   /* what state_key compares, besides the texture and D_WRAP */
#define D_WRAP (D_BIT(c[0].tex1) | D_BIT(c[1].tex1) | D_BIT(c[0].clamp) | D_BIT(c[1].clamp))
#define D_ZB (D_BIT(c[0].zbuf) | D_BIT(c[1].zbuf))
#define D_GEO (D_ALL | D_BIT(c[0].frame) | D_BIT(c[1].frame) | D_BIT(c[0].zbuf) | D_BIT(c[1].zbuf) | D_BIT(c[0].scissor) | D_BIT(c[1].scissor) | D_BIT(c[0].xyoff) | D_BIT(c[1].xyoff))
static int pt_lock;                 /* a vertex below cur.avmin: the state stays PT until a draw register changes */

/* ---------------- textures ---------------- */
/* id: pvr_hash of the completed transfer (native
 * leaf: the record's build-time hash); r0/nr: its records (in an attached pack, or an rcp pair = copies of the native-leaf
 * records; NULL: none); rdata: pack data base. inl (native leaf): CLUT entries copied to cdat and texture data loaded
 * into vram at upload time (the source buffer may be reused right after, e.g. the CSD staging buffer), released
 * with the upload like GS memory (parked for a re-upload of the same record, see park). vk: record of vram in r0[],
 * vfp: fingerprint of its data, vstamp: newest frame that may still read vram (from before a park). */
typedef struct {
    uint32_t bytes, seq; uint16_t rrw, rrh; uint8_t psm, rsv, done, nr, inl, vk;
    uint16_t cn;                             /* cdat: entries (bits 0-8), index in r0 of the record copied (12-15) */
    uint64_t id;
    const pvtx_rec_t *r0; const uint8_t *rdata;
    uint32_t *cdat;
    pvr_ptr_t vram; uint32_t vbytes, vfp, vstamp; int32_t vtoff;
    uint16_t vhead;                          /* views of this upload: first view index + 1 (0: none), chained by unext */
    uint32_t cfp;                            /* fingerprint of cdat (clut_fp; in the struct's tail padding) */
} upl_t;
_Static_assert(sizeof(upl_t) == 68, "upl_t: cn in padding");
/* CLUT entry copies (upl_t.cdat, cn entries): freed blocks of the two CLUT sizes (16 / 256 entries) are kept for the
 * next copy instead of going back to the heap (b196p Dragon Road: ~80 CLUT uploads a frame, each a malloc + free through
 * the heap wrappers, ~0.45 ms/frame); at most CDP_N of each (4.25 KiB). A kept block still holds the entries of the
 * record it was copied for, keyed by that record's identity (hhi, hlo: what pal_bind shares palette units by) and the
 * entries' fingerprint (cfp): a later copy of the same record takes that block and skips the copy (the game cycles a
 * few CLUTs through one CBP: each change replaces the upload, a 1 KiB peek + copy for a 256-entry CLUT). A copy with
 * no keyed block takes the oldest kept block. */
#define CDP_N 4
static struct { uint32_t *d; uint32_t hhi, hlo, fp, age; } cdp[2][CDP_N];
static uint8_t cdpn[2];
static uint32_t cdp_age;
static inline int cdp_class(uint32_t n) { return n == 16 ? 0 : n == 256 ? 1 : -1; }
static void cdp_drop(int c, int j) { cdp[c][j] = cdp[c][--cdpn[c]]; }
/* the kept block of this record and fingerprint (its entries are the record's: no copy), else NULL */
static uint32_t *cdat_take(uint32_t n, uint32_t hhi, uint32_t hlo, uint32_t fp) {
    const int c = cdp_class(n);
    if (c < 0) return NULL;
    for (int j = 0; j < cdpn[c]; j++)
        if (cdp[c][j].hlo == hlo && cdp[c][j].hhi == hhi && cdp[c][j].fp == fp) { uint32_t *d = cdp[c][j].d; cdp_drop(c, j); return d; }
    return NULL;
}
static uint32_t *cdat_get(uint32_t n) {   /* a block for a copy: the oldest kept one, else the heap */
    const int c = cdp_class(n);
    if (c >= 0 && cdpn[c]) {
        int o = 0;
        for (int j = 1; j < cdpn[c]; j++) if (cdp[c][j].age < cdp[c][o].age) o = j;
        uint32_t *d = cdp[c][o].d; cdp_drop(c, o); return d;
    }
    return malloc(n * 4);
}
/* d: n entries copied for the record (hhi, hlo) with fingerprint fp; kept (the oldest kept block freed when full) */
static void cdat_put(uint32_t *d, uint32_t n, uint32_t hhi, uint32_t hlo, uint32_t fp) {
    const int c = cdp_class(n);
    if (!d) return;
    if (c < 0) { free(d); return; }
    if (cdpn[c] == CDP_N) {
        int o = 0;
        for (int j = 1; j < CDP_N; j++) if (cdp[c][j].age < cdp[c][o].age) o = j;
        free(cdp[c][o].d); cdp_drop(c, o);
    }
    cdp[c][cdpn[c]].d = d; cdp[c][cdpn[c]].hhi = hhi; cdp[c][cdpn[c]].hlo = hlo; cdp[c][cdpn[c]].fp = fp;
    cdp[c][cdpn[c]++].age = ++cdp_age;
}
typedef struct {   /* three cache lines: what a draw takes from its view; what finds it; the rest */
    int16_t upl; uint16_t w, h;
    uint16_t amask;                          /* PAL4: used indices (0 unknown) */
    uint8_t state, band, alpha, pal;         /* band: of an upload with a banded level: drawable or not hangs on other uploads (view_get) */
    uint8_t kb;                              /* kst_t.k's low bits: 8 | alpha << 2 | lowest texel alpha level (pvrtex.h FL_AMIN); 0: DT */
    uint8_t ns, sz;                          /* nsu | nsv << 2, and the header's size bits; texture diet (pvrtex.h PVTX_FMT_NS): PVR texture (w >> nsu, h >> nsv);
                                              * UVs stay normalized to w / h = the game's TEX0 TW / TH */
    uint8_t borrow;                          /* vram belongs to the upload (native leaf), not to the view */
    pvr_ptr_t vram; int32_t toff;            /* texture address = vram + toff (VQ small codebook) */
    uint32_t fmt; const dc_tex *dt;
    uint32_t klo, khi;                       /* tex_view: the TEX0 it was last found for (tv_key); klo 0: none */
    uint32_t last_used;
    uint32_t blk;                            /* DT binding: its TBP0; else TBP0 as block offset in the upload */
    uint8_t psm, tw, th, baked;
    uint16_t cbp; uint8_t csa, cpsm;         /* baked CLUT identity (with cseq) */
    uint32_t cseq;
    uint16_t unext;                          /* next view of the same upload (place + 1, ascending vidx; 0: end) */
    uint16_t vidx;                           /* table index (order of the chains and of every scan's ties); the entry's
                                              * place in views[] is only storage */
    uint16_t px, py; uint8_t pinned;
    uint8_t ghost;                           /* kept across a replaced upload (see park): 1 with the parked VRAM,
                                              * 2 attached to the upload that took it, not a view yet (no index) */
    uint32_t bytes, fail_frame, blocks;
    float dus, dvs;                          /* DT binding with a UV map (dc_gs_pvr_bind_dt_uv): DC texture units per
                                              * TEX0-normalized unit; 0 = plain binding (UVs normalized to dt->w/h) */
    const pvtx_rec_t *rec;                   /* pack record (re-creatable) */
} __attribute__((aligned(32))) view_t;
_Static_assert(sizeof(void *) != 4 || (sizeof(view_t) == 96 && offsetof(view_t, klo) == 32 && offsetof(view_t, px) == 64), "view_t: its three cache lines");
static upl_t upl[UPL_MAX];
static view_t views[VIEW_MAX];
static int nviews;   /* indices handed out (vidx < nviews) */
static int npv;      /* places of views[] handed out */
/* Table census (GS-PVR line "tables"): live / peak uploads, upl_hi, live / peak views (upl >= 0 or DT bound) and
 * native-leaf record copies, the measured sizes for UPL_MAX / VIEW_MAX / RC_MAX */
static uint16_t upl_hi_peak, view_live, view_peak, rc_live, rc_peak;
static uint32_t rc_ovf, us_repl;   /* us_repl: IMAGE uploads begun over overlapped ones (upl_take) */
#ifndef DC_NOSTATS
static uint16_t upl_peak;
#endif
/* rcp: the record copies of native-leaf uploads (upl[].r0 of an inl upload: 1 record, or 2 in an even place and the next), out
 * of the upload table: first free place by bit mask; more uploads, live or asleep (gs_pvr_set.h), than RC_MAX take a malloc'd
 * copy (rc ovf). */
#define RC_MAX 384   /* peak 279 records (that chain), 235 (night 0x3C); a pair takes two places */
static pvtx_rec_t rcp[RC_MAX];
static uint32_t rcu[RC_MAX / 32];
/* rcx: where the copy's upload came from (inl_attach): the transfer's source address, its asset's stub (address,
 * check, blk, span), the record range [i, j) and the block's record count; ok 0: unknown (see inl_fast) */
static struct { uintptr_t src, stub; uint32_t check, span; int32_t blk; uint8_t i, j, nrec, ok; } rcx[RC_MAX];
static inline int rc_idx(const pvtx_rec_t *r) { return r >= rcp && r < rcp + RC_MAX ? (int)(r - rcp) : -1; }
static pvtx_rec_t *rc_get(int n) {
    pvtx_rec_t *r = NULL;
    for (unsigned w = 0; w < RC_MAX / 32; w++) {
        const uint32_t f = n > 1 ? ~rcu[w] & ~(rcu[w] >> 1) & 0x55555555u : ~rcu[w];
        if (f) { const unsigned b = __builtin_ctz(f); rcu[w] |= (n > 1 ? 3u : 1u) << b; r = &rcp[w * 32 + b]; break; }
    }
    if (!r) { r = malloc(n * sizeof *r); rc_ovf++; }
    if (r && ++rc_live > rc_peak) rc_peak = rc_live;
    if (r && rc_idx(r) >= 0) rcx[rc_idx(r)].ok = 0;
    return r;
}
static void rc_put(const pvtx_rec_t *r, int n) {
    if (!r) return;
    rc_live--;
    const int k = rc_idx(r);
    if (k >= 0) rcu[k / 32] &= ~((n > 1 ? 3u : 1u) << (k % 32));
    else free((void *)r);
}
/* Indexes (no O(uploads x views) scans: 256 views x 96 B and 512 uploads x 140 B miss the 16 KiB D-cache on every
 * IMAGE upload): ub[].b0/.b1 = GS block range [dbp, dbp + blocks) of each upload (b1 = 0: slot unused; capped at
 * 0xFFFF, above every block address), with what else a texture swap asks of a slot in the same 8 bytes; dtm = DT-bound views (bit per view index), upl[].vhead = the upload's views, in
 * ascending view index: a lookup finds the live upload that holds TBP0, then the view in its chain, so an upload that
 * leaves GS memory or comes back changes no index of views. */
typedef struct { uint16_t b0, b1; uint8_t set, hv, st, pu; } ub_t;   /* st: US_* (gs_pvr_us.h); pu: the palette its CLUT was bound to last (pal_bind) */
static ub_t ub[UPL_MAX] __attribute__((aligned(32)));
enum { US_FREE = 0, US_LIVE, US_ASLEEP };   /* in us[] / kept by its set */
/* upl_hi: 1 + the highest live upload slot. Slots are taken lowest-free-first and every slot at or above upl_hi is
 * free, so the table scans (one per IMAGE upload, view miss, CLUT bind, target clear) stop there: same slots visited
 * in the same order as a scan of all UPL_MAX (the b51 title spent 7% of its CPU in the full scan per upload) */
static int upl_hi;
/* us[0..nus): the live uploads' slots by first block (b0). Live uploads never overlap (xfer_start releases every
 * upload its range overlaps before it adds one; ranges are never empty), so this is also the order by b1 and the
 * uploads a range overlaps are one run of us[]: binary searches replace the scans of every slot below upl_hi (b55a DR
 * gameplay: ~175 IMAGE uploads per frame, two scans each). Several matches are handled in ascending slot order, the
 * scans' order (release order = VRAM free / park order). uu: slots taken (bit per slot: live or asleep), for the lowest free one. */
static uint16_t us[UPL_MAX], uo[UPL_MAX];
static uint32_t uu[UPL_MAX / 32];
/* Upload sets (gs_pvr_set.h): ub[].set: 1 + the set an upload slot belongs to (0: none); ub[].hv: the slot's upl_t holds VRAM or
 * views; US_ASLEEP: slots out of us[] and of every lookup like a released upload, but the slot, its records, CLUT copy, VRAM
 * and views are kept for its set */
#define RS_N 176u   /* sets: peaks 138 (stg061 -> stg174 -> stg031), 117 (night 0x3C); below 255 (ub[].set, sh, rset_t.nx) */
#define RS_T 2u     /* transfers of a set: the game sends 1 or 2; a longer packet goes transfer by transfer */
static inline int upl_live_at(int i) { return ub[i].st == US_LIVE; }
static int us_keep;
#pragma GCC push_options
#pragma GCC optimize("O2")
#include "gs_pvr_us.h"
#pragma GCC pop_options
/* View indices and places. A view's index (vidx) is what the table position was before views could outlive their
 * upload: view_get takes nviews++ up to VIEW_MAX, then the lowest free index (vfm: free indices below nviews, bit per
 * index), dc_gs_pvr_bind_dt_uv the lowest free one first. Everything that depends on the order of views goes by vidx
 * (the chains below, the LRU ties in tex_evict and view_valloc), so the views a frame creates, finds, evicts and frees
 * are the same ones in the same order whatever places they occupy. The place in views[] (pfm: freed places, bit per
 * place; npv: places handed out) only stores the entry: a ghost keeps its place without an index. */
static uint32_t vfm[(VIEW_MAX + 31) / 32], pfm[(VIEW_MAX + 31) / 32];
static inline void vfm_put(unsigned k, int free_) {
    if (free_) vfm[k / 32] |= 1u << (k % 32); else vfm[k / 32] &= ~(1u << (k % 32));
}
static int vfm_first(void) {
    for (unsigned w = 0; w < (VIEW_MAX + 31) / 32; w++) if (vfm[w]) return (int)(w * 32 + __builtin_ctz(vfm[w]));
    return -1;
}
static uint32_t dtm[(VIEW_MAX + 31) / 32];
/* dtm_any, dtm_chg: dt_any(): any dtm bit, recomputed after a bit changed */
#define DT_EACH(k) for (unsigned dw_ = 0; dw_ < (VIEW_MAX + 31) / 32; dw_++) \
    for (uint32_t dm_ = dtm[dw_], k; dm_ && (k = dw_ * 32 + __builtin_ctz(dm_), 1); dm_ &= dm_ - 1)
static void ul_link(view_t *v) {
    uint16_t me = (uint16_t)(v - views) + 1, *p;
    for (p = &upl[v->upl].vhead; *p && views[*p - 1].vidx < v->vidx; p = &views[*p - 1].unext) {}
    v->unext = *p; *p = me; ub[v->upl].hv = 1;
}
static void ul_unlink(view_t *v) {
    uint16_t me = (uint16_t)(v - views) + 1, *p;
    for (p = &upl[v->upl].vhead; *p && *p != me; p = &views[*p - 1].unext) {}
    if (*p) *p = v->unext;
}
static void view_link(view_t *v) {   /* v->vidx, v->blk and v->upl (or v->dt) set */
    const unsigned k = (unsigned)(v - views);
    if (v->dt) { dtm[k / 32] |= 1u << (k % 32); dtm_chg = 1; return; }
    ul_link(v);
}
static void view_unindex(view_t *v) {   /* before v is cleared */
    const unsigned k = (unsigned)(v - views);
    if (!v->dt && v->upl < 0) return;
    if (v->dt) { dtm[k / 32] &= ~(1u << (k % 32)); dtm_chg = 1; return; }
    ul_unlink(v);
}
static uint32_t upl_seq;
static uint32_t tex_budget = 0xFFFFFFFFu;

static unsigned psm_bpp(unsigned psm) {
    switch (psm) { case 0: return 32; case 1: return 24; case 2: case 10: return 16; case 0x13: return 8; case 0x14: return 4; }
    return 0;
}
/* Whole-struct clear followed by field stores: the barrier keeps GCC from trimming the memset head the stores overwrite
 * (a clear from an unaligned offset becomes an SH-4 byte loop: g97 Dragon Road, view_get + view_free ~0.3 ms per frame) */
#define ZCLEAR(P) do { memset((P), 0, sizeof *(P)); __asm__ volatile("" ::: "memory"); } while (0)
static void view_drop_vram(view_t *v) {
    if (!v->dt && !v->borrow && v->vram) { vfree(v->vram, v->bytes, v->last_used); vram_tex -= v->bytes; }
    v->vram = NULL; v->bytes = 0; v->borrow = 0;
}
static void view_pfree(view_t *v) {   /* the place: unlinked, index given back (or none) */
    const unsigned k = (unsigned)(v - views);
    ZCLEAR(v); v->upl = -1; pfm[k / 32] |= 1u << (k % 32);
}
static void view_free(view_t *v) {   /* a view (not a ghost) */
    if (v->upl >= 0 || v->dt) view_live--;
    view_drop_vram(v); view_unindex(v); vfm_put(v->vidx, 1); view_pfree(v);
}
static void ghost_kill(view_t *v) {   /* a ghost out of the chains it is in (its park entry's list: the caller) */
    if (v->ghost == 2) ul_unlink(v);   /* a parked ghost (1) is in no chain */
    view_pfree(v);
}
static void ghost_drop_one(void);
static view_t *view_palloc(void) {    /* a place for a view that has its index: there is one, or a ghost holds it */
    if (npv < VIEW_MAX) return &views[npv++];
    for (int pass = 0; pass < 2; pass++) {
        for (unsigned w = 0; w < (VIEW_MAX + 31) / 32; w++)
            if (pfm[w]) { const unsigned b = __builtin_ctz(pfm[w]); pfm[w] &= ~(1u << b); return &views[w * 32 + b]; }
        ghost_drop_one();
    }
    return NULL;
}

/* Native-leaf texture VRAM released by a GS overwrite, kept for a re-upload of the same record (the game uploads
 * the same asset to GS memory again: texture swapping, staging copies). Content-exact: key = record identity
 * (transfer hash + size, native format / size / flags / aux) + fingerprint of the native data; nothing is evicted
 * that a draw could still need (a released GS texture can only come back by being uploaded again). Held for the
 * rest of the frame it was released in and the next one (PARK_TICKS flips), then freed as the upload would have
 * been; freed first under VRAM pressure (tex_evict).
 * PARK_MAX: more than the distinct textures a frame cycles through GS memory, or the oldest copy goes just before its
 * re-upload, every frame (64, b196p..348f6222: Dragon Road needs 68-73 and loaded 14 textures / 77 KB per update again,
 * the Apotos night street 3.8 / 8.7 KB; with room for all: 0). Line "GS-PVR UPL", "table full", shows it. The parked
 * copies' VRAM is bounded by those textures, not by the table (Dragon Road 94 KB; thrashing held 128 KB). */
#define PARK_MAX 128
#define PARK_TICKS 2
/* Ghosts: the views of the released upload that are a function of that record alone (the record's texture view, the
 * marker of a T4 record baked at build time; at most one of each) stay in views[] with the parked VRAM (vg: first
 * place + 1, chained by unext), without an index and out of every count, exactly as if freed. The upload that takes
 * the VRAM back gets them attached (ghost 2); view_get turns one into the view it would otherwise build, after the same
 * record selection (view_pick), with the index, counters and stamps of a new view. Freed with the park entry, or when
 * a view needs the place (view_palloc). An upload asleep in a set (gs_pvr_set.h) keeps its views as they are. */
/* b32: VRAM block size in 32-byte units (what rec_vram allocates), toff: 0 .. -2048 (rec_vram), tick: low bits of park_tick */
typedef struct { pvr_ptr_t p; uint32_t stamp, hhi, hlo, usize, word, fmt, size, aux, fp; uint16_t b32, vg; int16_t toff; uint8_t tick; } park_t;
_Static_assert(sizeof(pvr_ptr_t) != 4 || sizeof(park_t) == 48, "park_t: 48 bytes");
static park_t park[PARK_MAX];
static uint32_t park_k[PARK_MAX];   /* hlo ^ fp of park[j]: park_take's first test, 4 bytes per entry (park_t is 48) */
static int npark;
/* park_k index: chains of entries by key hash (head / next: index + 1, 0 = end), so park_take tests the entries with
 * its key instead of all of them (b196p Dragon Road: ~365 takes a frame over a full table of 64, 0.4 ms/frame) */
#define PARK_HN 64u
#define PARK_H(k) (((k) ^ (k) >> 6 ^ (k) >> 12 ^ (k) >> 18 ^ (k) >> 24) & (PARK_HN - 1))
static uint8_t park_hd[PARK_HN], park_nx[PARK_MAX];
_Static_assert(PARK_MAX < 255, "park_hd / park_nx: index + 1 in a byte");
static void park_hunlink(int j) {   /* entry j out of its key's chain */
    uint8_t *p = &park_hd[PARK_H(park_k[j])];
    while (*p != j + 1) p = &park_nx[*p - 1];
    *p = park_nx[j];
}
static uint32_t rec_word(const pvtx_rec_t *R) { uint32_t w; memcpy(&w, &R->kind, 4); return w; }   /* kind psm twth flags */
/* Leaf bytes the backend parses on every upload (stub, block, fingerprint ranges, CLUT entries) are copied out through
 * dc_vm_peek: a resident ANON page is read through P1 (not a use for its clock) and an evicted one from the snapshot
 * dc_vmem keeps of the lines read here, so a texture whose pixels are already in VRAM does not keep its source pages in
 * the paged working set (docs/MEMORY_FIT.md 19.5). Same bytes as reading them in place; without a copy (first read,
 * snapshot dropped) they are read in place (pages in) and registered. Weak: backend harnesses link without dc_vmem. */
extern int dc_vm_peek(uint32_t va, void *dst, uint32_t n) __attribute__((weak));
extern const volatile uint32_t *dc_vm_apt(uint32_t va) __attribute__((weak));   /* src/mem/dc_vmem.h */
extern unsigned dc_vm_snap_set(uint32_t va) __attribute__((weak));
extern uint32_t dc_vm_snap_ser[] __attribute__((weak));
static void lrd(void *dst, const void *p, uint32_t n) {
    int rc = dc_vm_peek ? dc_vm_peek((uint32_t)(uintptr_t)p, dst, n) : -1;
    if (!rc) return;
    memcpy(dst, p, n);
    if (rc > 0) dc_vm_peek((uint32_t)(uintptr_t)p, dst, n);   /* resident now: its lines are registered */
}
/* lw: leaf bytes [a, a + n) copied by ONE lrd at the first bytes of an IMAGE transfer whose source is a native-leaf
 * stub (xfer_feed -> stub_block), for the reads of that transfer's identification and attach (stub, block header,
 * records, the first record's data head: .svr leaves keep them contiguous after the stub). A peek costs ~2.4 us per
 * call on top of the copy (g67: ~880 per Dragon Road frame, 3-4 per upload); one call replaces up to four. n <= the
 * transfer's first chunk (bytes the GIF packet reads at a). Valid only inside that xfer_feed call (no game code runs
 * in between, nothing here writes game memory): the bytes are the ones the separate reads would copy. */
#define LW_MAX 256u
static struct { uintptr_t a; uint32_t n; uint8_t b[LW_MAX] __attribute__((aligned(32))); } lw;
static inline const uint8_t *lw_at(const void *p, uint32_t n) {   /* [p, p + n) inside the window, else NULL */
    const uintptr_t o = (uintptr_t)p - lw.a;
    return o < lw.n && n <= lw.n - o ? lw.b + o : NULL;
}
static void lrdw(void *dst, const void *p, uint32_t n) {
    const uint8_t *w = lw_at(p, n);
    if (w) memcpy(dst, w, n); else lrd(dst, p, n);
}
static const uint8_t *lget(uint8_t *tmp, const void *p, uint32_t n) {   /* the bytes [p, p + n): window or tmp */
    const uint8_t *w = lw_at(p, n);
    if (w) return w;
    lrd(tmp, p, n);
    return tmp;
}
static uint32_t rec_fp(const pvtx_rec_t *R, const uint8_t *d) {   /* first + last 64 bytes of the native data */
    const uint32_t n = R->size < 64 ? R->size : 64;
    uint8_t h[128] __attribute__((aligned(8))), t[64] __attribute__((aligned(8)));
    const uint8_t *hp, *tp;
    if (R->size <= 128 && !lw_at(d, R->size)) { hp = h; lrd(h, d, R->size); tp = h + R->size - n; }   /* both in one read */
    else { hp = lget(h, d, n); tp = lget(t, d + R->size - n, n); }
    return (uint32_t)pvr_hash(hp, n) ^ (uint32_t)(pvr_hash(tp, n) >> 32);
}
static void park_del(int j) {   /* the last entry takes index j (in its chain too) */
    park_hunlink(j);
    if (j != --npark) {
        uint8_t *p = &park_hd[PARK_H(park_k[npark])];
        while (*p != npark + 1) p = &park_nx[*p - 1];
        *p = (uint8_t)(j + 1); park_nx[j] = park_nx[npark];
        park[j] = park[npark]; park_k[j] = park_k[npark];
    }
}
/* Upload census (dev builds, line "GS-PVR UPL"): why a native-leaf texture upload had to load its data into VRAM. A parked
 * copy given back leaves its key and the reason here (direct mapped); the load that wanted it reads them. */
enum { PF_FULL = 0, PF_AGE, PF_VRAM, PF_N, PF_PARK = -1 };   /* park_free: table full, not re-uploaded for PARK_TICKS, VRAM needed */
#ifndef DC_NOSTATS
#define PL_N 128u
static struct { uint32_t k; uint8_t why; } pl[PL_N];
static struct { uint32_t drop[PF_N], load[PF_N + 1], load_b[PF_N + 1], ld_us, swap, same, clut, npk, cswap, ccopy, ccopy_b, mark, skup, dsp, dsp_n, dsp_max, dsp_old; uint32_t pkb; } uc;   /* load[PF_N]: first use (or key gone from pl) */
static inline unsigned pl_slot(uint32_t k) { return (k ^ k >> 9 ^ k >> 18) & (PL_N - 1); }
#endif
static void park_free(int j, int why) {
    park_t *e = &park[j];
#ifndef DC_NOSTATS
    uc.drop[why]++; pl[pl_slot(park_k[j])].k = park_k[j]; pl[pl_slot(park_k[j])].why = (uint8_t)(why + 1);
#else
    (void)why;
#endif
    for (uint16_t k = e->vg; k; ) { view_t *v = &views[k - 1]; k = v->unext; ghost_kill(v); }
    const uint32_t bytes = e->b32 * 32u;
    vfree(e->p, bytes, e->stamp); vram_tex -= bytes;
    gs_pvr_tex_stats.inl_park -= bytes; gs_pvr_tex_stats.inl_drop++;
    park_del(j);
}
/* first entry of the lowest tick. Every entry's tick is park_tick or park_tick - 1 (park_put stamps park_tick; park_age,
 * the only place that advances park_tick, frees what reaches PARK_TICKS = 2), so the first entry not of park_tick is the
 * one the full minimum scan picked, else entry 0 */
_Static_assert(PARK_TICKS == 2, "park_oldest: ticks in {park_tick - 1, park_tick}");
static int park_oldest(void) { for (int j = 0; j < npark; j++) if (park[j].tick != (uint8_t)park_tick) return j; return 0; }
static void ghost_drop_one(void) {   /* view_palloc: every place taken, at least one by a ghost */
    for (int i = 0; i < npv; i++) {
        view_t *v = &views[i];
        if (!v->ghost) continue;
        if (v->ghost == 1)
            for (int j = 0; j < npark; j++)
                for (uint16_t *p = &park[j].vg; *p; p = &views[*p - 1].unext) if (*p == i + 1) { *p = v->unext; break; }
        ghost_kill(v);
        return;
    }
}
static void park_put(const upl_t *U, uint32_t stamp, uint16_t vg) {
    const pvtx_rec_t *R = &U->r0[U->vk];
    if (npark == PARK_MAX) park_free(park_oldest(), PF_FULL);
    park_k[npark] = R->hlo ^ U->vfp;
    { uint8_t *h = &park_hd[PARK_H(park_k[npark])]; park_nx[npark] = *h; *h = (uint8_t)(npark + 1); }
    park_t *e = &park[npark++];
    e->p = U->vram; e->b32 = (uint16_t)(U->vbytes / 32); e->toff = (int16_t)U->vtoff; e->stamp = stamp; e->tick = (uint8_t)park_tick;
    e->hhi = R->hhi; e->hlo = R->hlo; e->usize = R->usize; e->word = rec_word(R); e->fmt = R->fmt; e->size = R->size;
    e->aux = R->aux; e->fp = U->vfp; e->vg = vg;
    gs_pvr_tex_stats.inl_park += U->vbytes;
#ifndef DC_NOSTATS
    if ((uint32_t)npark > uc.npk) uc.npk = (uint32_t)npark;
    if (gs_pvr_tex_stats.inl_park > uc.pkb) uc.pkb = (uint32_t)gs_pvr_tex_stats.inl_park;
#endif
}
static int park_take(const pvtx_rec_t *R, uint32_t fp) {   /* index of the parked copy of record R, -1 if none */
    const uint32_t k = R->hlo ^ fp;
    int b = -1;                                              /* the lowest matching index, as a scan of all entries */
    for (unsigned x = park_hd[PARK_H(k)]; x; x = park_nx[x - 1]) {
        const int j = (int)x - 1;
        if (park_k[j] != k || (b >= 0 && j > b)) continue;
        const park_t *e = &park[j];
        if (e->hlo == R->hlo && e->hhi == R->hhi && e->usize == R->usize && e->word == rec_word(R) && e->fmt == R->fmt &&
            e->size == R->size && e->aux == R->aux && e->fp == fp) b = j;
    }
    return b;
}
static void rs_age(void);
static void park_age(void) {   /* once per flip */
    park_tick++;
    for (int j = 0; j < npark; ) if ((uint8_t)(park_tick - park[j].tick) >= PARK_TICKS) park_free(j, PF_AGE); else j++;
    rs_age();
}

/* The views of an upload that leaves GS memory: freed, except the ones that become its record's ghosts (at most two: the
 * record's view, the T4 marker), returned as a chain; *stamp: raised to the newest frame a view was used in */
static uint16_t upl_ghosts(upl_t *U, uint32_t *stamp) {
    const pvtx_rec_t *R = U->inl && U->vram ? &U->r0[U->vk] : NULL;   /* kept with the upload's VRAM */
    view_t *keep[2] = { NULL, NULL };   /* ghosts: the record's view, the T4 marker */
    uint16_t vg = 0;
    while (U->vhead) {   /* its views, ascending index (view_free unlinks the head) */
        view_t *v = &views[U->vhead - 1];
        if (!v->ghost && v->last_used > *stamp) *stamp = v->last_used;
        if (R && !(R->flags & PVTX_FL_BANDS) && !v->px && !v->py && v->psm == R->psm && (v->tw | (v->th << 4)) == R->twth &&
            ((v->state == 1 && v->borrow) || v->state == 4)) {
            view_t **k = &keep[v->state == 4], *o = *k;
            if (!o || (o->ghost && !v->ghost) || (!o->ghost == !v->ghost && v->last_used >= o->last_used)) {
                U->vhead = v->unext; *k = v;   /* out of the upload's chain */
                v = o;
                if (!v) continue;
            }
        }
        if (v->ghost) ghost_kill(v); else view_free(v);   /* (a replaced candidate is out of the chain already) */
    }
    for (int k = 0; k < 2; k++) {
        view_t *v = keep[k];
        if (!v) continue;
        if (!v->ghost) { view_live--; vfm_put(v->vidx, 1); }   /* as view_free: no longer a view, its index is free */
        v->ghost = 1; v->upl = -1;
        v->unext = vg; vg = (uint16_t)(v - views) + 1;
    }
    return vg;
}
static void rs_free(unsigned s, int why);
static __attribute__((noinline)) void upl_release(int i) {
    if (ub[i].set) rs_free(ub[i].set - 1u, PF_PARK);   /* its set can not come back whole */
    upl_t *U = &upl[i];
    uint32_t stamp = U->vstamp;
    const uint16_t vg = upl_ghosts(U, &stamp);
    if (U->vram) {   /* GS copy overwritten: park the native copy (same record re-uploaded -> no load) */
        gs_pvr_tex_stats.inl_vram -= U->vbytes;
        if (U->inl) park_put(U, stamp, vg);
        else { vfree(U->vram, U->vbytes, stamp); vram_tex -= U->vbytes; }
    }
    if (U->cdat) { const pvtx_rec_t *C = &U->r0[U->cn >> 12]; cdat_put(U->cdat, U->cn & 0x1FF, C->hhi, C->hlo, U->cfp); }   /* its record */
    if (U->inl) rc_put(U->r0, U->nr);
    us_del(i);
    memset(U, 0, sizeof *U); ub[i].b0 = ub[i].b1 = 0; ub[i].hv = 0; ub[i].pu = 0;
    while (upl_hi && !ub[upl_hi - 1].b1) upl_hi--;
}
#pragma GCC push_options
#pragma GCC optimize("O2")
#include "gs_pvr_set.h"
#pragma GCC pop_options

/* Evict least-recently-used re-creatable textures whose frames retired until `need` bytes could be allocated.
 * Returns number of bytes released. */
static uint32_t tex_evict(uint32_t need) {
    uint32_t r = retired(), got = 0;
    pd_sync(); zq_reap();
    while (got < need && npark) { int j = park_oldest(); got += park[j].b32 * 32u; park_free(j, PF_VRAM); }   /* unused by any draw */
    while (got < need) { const uint32_t n = rs_evict(PF_VRAM); if (!n) break; got += n; }                     /* the same: asleep */
    while (got < need) {
        view_t *best = NULL;
        for (int k = 0; k < npv; k++) {
            view_t *v = &views[k];
            if (!v->vram || v->dt || v->pinned || v->borrow || v->state != 1 || v->last_used > r) continue;
            if (v->upl < 0 || !v->rec) continue;   /* not re-creatable */
            if (!best || v->last_used < best->last_used || (v->last_used == best->last_used && v->vidx < best->vidx)) best = v;
        }
        if (!best) break;
        got += best->bytes; S.evict++; S.evict_bytes += best->bytes;
        pvr_mem_free(best->vram); vram_tex -= best->bytes;
        best->vram = NULL; best->bytes = 0; best->state = 0;
    }
    return got;
}
static int vram_drain(void);
/* The game link's allocator (src/mem/dc_pvrmem.c) answers exactly: the largest contiguous free block, so an allocation
 * is asked only when it is served and none is ever refused. Without it (backend harnesses on KOS's dlmalloc: no such
 * query, and every failure prints "out of PVR memory") the free total stands in: the release steps are sized for the
 * bytes plus a fragmentation margin, and dlmalloc is asked whenever the bytes themselves are free (it may refuse on
 * fragmentation; asking only with the margin free failed 283 allocations of pvrtest_inl_tight, 2026-12-21).
 * pvr_mem_available() is cheap with dc_pvrmem; under dlmalloc it walks the free bins, so the estimate from the last
 * flip's snapshot (free then, minus what this backend holds more now) is used while it is VRAM_NEAR clear. */
#define VRAM_SLACK(b) (32768u + (b) / 4)   /* dlmalloc only: fragmentation margin of a checked request */
#define VRAM_NEAR (256u << 10)
static uint32_t av_snap, live_snap;
static inline uint32_t vram_live(void) { return vram_tex + vram_rtt + vram_zq; }
static void vram_snap(void) { av_snap = (uint32_t)pvr_mem_available(); live_snap = vram_live(); }
static int vram_fits(uint32_t bytes) {   /* 1: pvr_mem_malloc(bytes) is served now */
    if (dc_pvrmem_largest) return dc_pvrmem_largest() >= bytes;
    const uint32_t want = bytes + VRAM_SLACK(bytes);
    if ((int64_t)av_snap - ((int64_t)vram_live() - live_snap) >= (int64_t)want + VRAM_NEAR) return 1;
    return (uint32_t)pvr_mem_available() >= want;
}
static uint32_t vram_short(uint32_t bytes) {   /* bytes the free total lacks for `bytes` (0: enough in all; may be split) */
    if (vram_fits(bytes)) return 0;
    const uint32_t want = bytes + (dc_pvrmem_largest ? 0u : VRAM_SLACK(bytes)), a = (uint32_t)pvr_mem_available();
    return a >= want ? 0 : want - a;
}
/* the allocation: dc_pvrmem only when the largest hole fits (S.vram_kos counts refusals: 0 expected); dlmalloc
 * whenever the bytes are free (refusals there = fragmentation) */
static pvr_ptr_t vram_try(uint32_t bytes) {
    if (dc_pvrmem_largest ? dc_pvrmem_largest() < bytes : (uint32_t)pvr_mem_available() < bytes) return NULL;
    pvr_ptr_t p = pvr_mem_malloc(bytes);
    if (!p && (++S.vram_kos <= 8 || !(S.vram_kos & 63)))
        printf("GS-PVR: VRAM %lu B refused by the allocator (#%u, free %lu B; tex %lu rtt %lu)\n", (unsigned long)bytes,
               S.vram_kos, (unsigned long)pvr_mem_available(), (unsigned long)vram_tex, (unsigned long)vram_rtt);
    return p;
}
static pvr_ptr_t vram_alloc(uint32_t bytes, int is_tex) {
    if (is_tex && vram_tex + bytes > tex_budget) tex_evict(vram_tex + bytes - tex_budget);
    if (!vram_fits(bytes)) zq_reap();
    /* VRAM tenants by what giving the bytes back costs: L2 slots holding nothing unique (empty, or a page a RAM frame also
     * holds: src/mem/dc_cold.c), re-creatable textures of retired frames (they come back from RAM), raw-tier ANON pages
     * (a 64 KiB copy back into a RAM frame each, src/mem/dc_vmem.c), L2 code pages down to the floor (play code is
     * pinned in RAM since b84: a victim slot is rarely hit), zvram zframes last (each one moves compressed ANON blocks
     * into main RAM frames: g75 DR f7000-7300, zvram 1024 -> 384 KiB, RAM zframes 18 -> 33, 5 s of ANON thrash).
     * First pass: the free total, sized by its shortfall. */
    const uint32_t sl = dc_pvrmem_largest ? 0u : VRAM_SLACK(bytes);   /* the margin inside vram_short's total */
    uint32_t s = vram_short(bytes);
    if (s && dc_cold_l2_release_idle && dc_cold_l2_release_idle(s)) s = vram_short(bytes);
    for (int tries = 0; s && tries < 4; tries++) { if (!tex_evict(s)) break; s = vram_short(bytes); }
    if (s && dc_vm_vraw_release && dc_vm_vraw_release(s)) s = vram_short(bytes);
    if (s && dc_cold_l2_release_keep && dc_cold_l2_release_keep(s)) s = vram_short(bytes);
    if (s && dc_zvram_release && dc_zvram_release(s)) s = vram_short(bytes);
    /* the bytes themselves still not free: frees waiting on this frame (a mid-frame flush; not for the margin alone) */
    if (s > sl && is_tex && vram_zq >= s - sl && vram_drain()) s = vram_short(bytes);
    if (s > sl) { S.vram_short++; return NULL; }   /* not enough VRAM in all */
    pvr_ptr_t p = vram_try(bytes);
    /* Second pass, contiguity (the total is there, no hole is large enough): the same cost order, then this frame's
     * deferred frees (a mid-frame flush) as the last resort. The VRAM tenants stack down from the top of VRAM and give
     * back their lowest blocks first (src/mem/dc_pvrmem.h), so their releases widen the hole above the textures.
     * A request larger than one tenant frame (64 KiB): one run of adjacent L2 slots makes the hole at once (b194p title
     * frame: 131 KiB textures, 450 KiB free in tenant-sized pieces); a run holding code pages only after the texture
     * evictions (textures come back from RAM, code pages from the disc). L2 keeps its floor (src/mem/dc_cold.c). */
    if (!p && bytes > (64u << 10) && dc_cold_l2_release_span && dc_cold_l2_release_span(bytes + 64, 0)) p = vram_try(bytes);
    /* one slot at a time only when one slot can be enough: a larger request emptied every spare one down to the floor, file pages read ahead
     * included (a disc read each), and still found no hole; it takes one run with code pages below (tests/mem/l2span_host.c) */
    while (!p && bytes <= (64u << 10) && dc_cold_l2_release_idle && dc_cold_l2_release_idle(bytes)) p = vram_try(bytes);
    /* a large target (screen capture buffer, 480 or 600 KiB) needs one contiguous hole: scattered 64 KiB L2 slots, textures and
     * raw pages seldom make it (g105 DR: 25 L2 slots and the raw tier went for nothing, then 10 zvram zframes did), a run
     * of adjacent zvram zframes does by itself (src/mem/dc_zvram.c) */
    if (!p && !is_tex && bytes >= ZV_RUN_MIN && dc_zvram_release_run && dc_zvram_release_run(bytes)) p = vram_try(bytes);
    /* (a release that only queued its VRAM - parked textures the frame being built still reads - changed nothing in
     * the heap; asked again only when the free bytes moved) */
    for (int tries = 0; !p && tries < 4; tries++) {
        const uint32_t a0 = (uint32_t)pvr_mem_available();
        if (!tex_evict(bytes)) break;
        if ((uint32_t)pvr_mem_available() != a0) p = vram_try(bytes);
    }
    while (!p && dc_vm_vraw_release && dc_vm_vraw_release(bytes)) p = vram_try(bytes);
    if (!p && bytes > (64u << 10) && dc_cold_l2_release_span && dc_cold_l2_release_span(bytes + 64, 1)) p = vram_try(bytes);
    while (!p && dc_cold_l2_release_keep && dc_cold_l2_release_keep(bytes)) p = vram_try(bytes);
    while (!p && dc_zvram_release && dc_zvram_release(bytes)) p = vram_try(bytes);
    if (!p && is_tex && vram_zq >= bytes && vram_drain()) p = vram_try(bytes);
    static unsigned nns;
    if (!p && (++nns <= 8 || !(nns & 63)))
        printf("GS-PVR: VRAM %lu B (%s) not served (#%u): free %lu B, largest hole %lu B, nothing left to release\n",
               (unsigned long)bytes, is_tex ? "texture" : "target", nns, (unsigned long)pvr_mem_available(),
               (unsigned long)(dc_pvrmem_largest ? dc_pvrmem_largest() : 0u));
    if (p) {
        if (is_tex) { vram_tex += bytes; if (vram_tex > vram_tex_peak) vram_tex_peak = vram_tex; }
        else { vram_rtt += bytes; if (vram_rtt > vram_rtt_peak) vram_rtt_peak = vram_rtt; }
    }
    return p;
}

/* ---------------- build-time texture pack (pvrtex.h) ---------------- */
static struct { const void *base; const pvtx_rec_t *rec; uint32_t n; const uint8_t *data; } pks[GS_PVR_MAX_PACKS];
static int npk;
gs_pvr_tex_stats_t gs_pvr_tex_stats;
#define TS gs_pvr_tex_stats
/* first record of key (h, usize) over the attached packs (+ count, data base), NULL if none */
static const pvtx_rec_t *pk_find(uint64_t h, uint32_t usize, uint8_t *nr, const uint8_t **data) {
    uint32_t hhi = (uint32_t)(h >> 32), hlo = (uint32_t)h;
    for (int p = 0; p < npk; p++) {
        const pvtx_rec_t *rec = pks[p].rec;
        uint32_t lo = 0, hi = pks[p].n, k = 0;
        while (lo < hi) {
            uint32_t m = (lo + hi) >> 1; const pvtx_rec_t *r = &rec[m];
            if (r->hhi < hhi || (r->hhi == hhi && (r->hlo < hlo || (r->hlo == hlo && r->usize < usize)))) lo = m + 1; else hi = m;
        }
        while (lo + k < pks[p].n && rec[lo + k].hhi == hhi && rec[lo + k].hlo == hlo && rec[lo + k].usize == usize) k++;
        if (k) { *nr = (uint8_t)(k < 255 ? k : 255); *data = pks[p].data; return &rec[lo]; }
    }
    *nr = 0; *data = NULL;
    return NULL;
}
int gs_pvr_attach_pack(const void *pack, uint32_t bytes) {
    VU_SCLOSE();
    const pvtx_hdr_t *h = (const pvtx_hdr_t *)pack;
    if (!pack || ((uintptr_t)pack & 31) || bytes < sizeof *h || h->magic != PVTX_MAGIC || h->version != PVTX_VERSION ||
        h->rec_off + (uint64_t)h->nrec * sizeof(pvtx_rec_t) > bytes || (uint64_t)h->data_off + h->data_size > bytes || (h->data_off & 31)) {
        printf("PVRTEX: invalid pack (%u bytes)\n", (unsigned)bytes); return -1;
    }
    for (int p = 0; p < npk; p++) if (pks[p].base == pack) return 0;
    if (npk == GS_PVR_MAX_PACKS) { printf("PVRTEX: pack table full\n"); return -1; }
    pks[npk].base = pack; pks[npk].rec = (const pvtx_rec_t *)((const uint8_t *)pack + h->rec_off); pks[npk].n = h->nrec;
    pks[npk].data = (const uint8_t *)pack + h->data_off; npk++;
    printf("PVRTEX: pack %u records (tex %u, clut %u), data %u bytes (%d attached)\n", (unsigned)h->nrec, (unsigned)h->ntex,
           (unsigned)h->nclut, (unsigned)h->data_size, npk);
    return 0;
}
static void upl_release(int i);
int gs_pvr_detach_pack(const void *pack) {
    VU_SCLOSE(); pd_sync();
    for (int p = 0; p < npk; p++) {
        if (pks[p].base != pack) continue;
        const pvtx_rec_t *r0 = pks[p].rec, *r1 = r0 + pks[p].n;
        for (int i = 0; i < upl_hi; i++) if (upl_live_at(i) && upl[i].r0 >= r0 && upl[i].r0 < r1) upl_release(i);
        pks[p] = pks[--npk]; memset(&pks[npk], 0, sizeof pks[npk]);
        dirty = 1;
        return 0;
    }
    return -1;
}
/* An upload used as texture / CLUT without a matching record: a build-coverage bug. Logged once per identity. */
static void tex_miss(const upl_t *U, const char *what, unsigned psm, unsigned w, unsigned h) {
    static uint32_t seen[128]; static unsigned ns;
    uint32_t k = (uint32_t)U->id ^ (uint32_t)(U->id >> 32) * 31u ^ (psm << 24) ^ (w << 12) ^ h ^ (uint32_t)what[0] << 20;
    TS.miss++;
    for (unsigned i = 0; i < 128 && i < ns; i++) if (seen[i] == k) return;
    seen[ns++ & 127] = k;
    printf("PVRTEX MISS %s id=%08lx%08lx size=%u dbp=%04x dpsm=%02x rr=%ux%u view psm=%02x %ux%u\n", what,
           (unsigned long)(U->id >> 32), (unsigned long)(uint32_t)U->id, (unsigned)U->bytes, (unsigned)ub[U - upl].b0, U->psm, U->rrw, U->rrh, psm, w, h);
}

/* Native record data -> PVR VRAM (DMA for >= 4 KiB, else store queues). Texture address = *vram + *toff (a VQ
 * record with a small codebook starts its codebook below the data). sync: wait for the DMA (source may be reused by
 * the game as soon as its upload returns). Returns 0, -2 when VRAM is exhausted. */
static int rec_vram(const pvtx_rec_t *R, const uint8_t *src, int sync, pvr_ptr_t *pv, uint32_t *pbytes, int32_t *ptoff) {
    uint32_t ns = R->kind == PVTX_TEX ? R->fmt & PVTX_FMT_NS : 0;   /* diet: data at (w >> (ns & 3), h >> (ns >> 2)) */
    uint32_t bytes = (R->size + 31) & ~31u, pre = 0, wh = ((1u << (R->twth & 15)) >> (ns & 3)) * ((1u << (R->twth >> 4)) >> (ns >> 2)), alloc = bytes;
    int32_t toff = 0;
    if (R->flags & PVTX_FL_VQ) pre = 2048 - (R->size - wh / 4);   /* codebook entries below a small codebook */
    pvr_ptr_t v = vram_alloc(alloc, 1);
    if (!v) { S.vram_fail++; dc_perf_lost++; warn_once(10, "PVR VRAM exhausted for texture"); return -2; }
    if (pre && ((uint32_t)(uintptr_t)v & 0x7FFFFF) < pre) {   /* codebook base would fall below VRAM start */
        pvr_mem_free(v); vram_tex -= alloc;
        alloc = (bytes + pre + 31) & ~31u; v = vram_alloc(alloc, 1);
        if (!v) { S.vram_fail++; dc_perf_lost++; return -2; }
        toff = (int32_t)pre;
    }
    uint8_t *dst = (uint8_t *)v + toff;
    /* small: store queues, which wait for a DMA still running (no CPU burst to the texture port meanwhile: dc_sqmmu.c) */
    dc_dma_ticket t = bytes >= 4096 ? dc_dma_pvr(src, (uint32_t)(uintptr_t)dst, bytes, DC_DMA_VRAM64, 0, NULL, NULL) : 0;
    if (t) { TS.dma++; if (sync) dc_dma_wait(DC_DMA_PVR, t); }
    else { pvr_txr_load(src, dst, bytes); TS.sq++; }
    DC_STAT(dc_texchk_upload(v, dst, src, bytes));
    if (dc_vm_note_consumed) dc_vm_note_consumed((uint32_t)(uintptr_t)src, bytes);   /* census: the source bytes are dead after the upload (docs/MEMORY_FIT.md 17); weak: backend harnesses link without dc_vmem */
    TS.upload_bytes += bytes;
    *pv = v; *pbytes = alloc; *ptoff = toff - (int32_t)pre;
    return 0;
}

/* ---------------- native leaves (PVN1, pvrtex.h) ----------------
 * ictx: stub of the asset whose transfers are arriving (set by its first transfer; the following ones must come at
 * the next record's src offset, in order, as func_00534AB0 emits them). ivc: stubs whose block hash was checked. */
#define BLK_MAX (16 + 40 * PVN_MAX_REC)            /* block header + records + src offsets */
typedef union { pvn_blk_t h; uint8_t b[BLK_MAX]; } blkcopy_t;
static struct { const uint8_t *stub, *ba; const pvn_blk_t *blk; uint32_t span, check, next, ser, nrec; } ictx;   /* blk: ib[ibk] (NULL: not read
                                                                                             * yet, ictx_blk; nrec records), ba: in the leaf */
/* dc_dma_chain_serial (the DMA owner; weak: absent in the backend harnesses and until it is exported): incremented at
 * every DMA kick and on any path that lets game code run between two transfers.  ictx.ser = its value when the stub
 * was last read and found in place; a following transfer of the asset with the same value comes from the same chain
 * (nothing wrote game memory since), so the stub is still there: no second read of it (b190p Dragon Road: ~140 peeks
 * per frame).  Absent or changed: the stub is read again, as before. */
extern volatile uint32_t dc_dma_chain_serial __attribute__((weak));
static blkcopy_t ib[2];   /* ictx's block copy and the probe buffer of the next first bytes (swapped when that is a stub) */
static unsigned ibk;
/* ivc: stubs whose block hash was checked (g67 Dragon Road: 86 block hashes per frame with 32 entries); sk = stub
 * address | 1 when its block follows it (.svr leaf, blk 16: stub_block reads stub + block + data head in one lrd) */
#define IVC_N 128u
static struct { uintptr_t sk; uint32_t check; } ivc[IVC_N];
static inline unsigned ivc_slot(const void *a) { const uintptr_t x = (uintptr_t)a; return (unsigned)((x >> 4) ^ (x >> 11)) & (IVC_N - 1); }
/* validated block of the stub at a, copied to *out (header, records, src offsets), or NULL; *ba = block in the leaf.
 * avail: bytes readable at a (the transfer's first chunk; 0: none known): a stub followed by its block goes through
 * the window (lw), one lrd when ivc knows it, else two. */
static int sb_nomagic;   /* last stub_block: NULL because the word at a is not the PVN magic (or a is unaligned) */
static const pvn_blk_t *stub_block(const uint8_t *a, uint32_t avail, uint32_t *check, uint32_t *span, const uint8_t **ba, blkcopy_t *out) {
    pvn_stub_t st;
    sb_nomagic = 0;
    if ((uintptr_t)a & 3) { sb_nomagic = 1; return NULL; }
    const unsigned slot = ivc_slot(a);
    const uint32_t wn = avail < LW_MAX ? avail : LW_MAX;
    if (wn >= 32 && ivc[slot].sk == ((uintptr_t)a | 1)) { lrd(lw.b, a, wn); lw.a = (uintptr_t)a; lw.n = wn; }
    lrdw(&st, a, sizeof st);
    if (st.magic != PVN_MAGIC) { sb_nomagic = 1; return NULL; }
    if ((st.blk & 3) || st.blk < 16 || st.blk > (1 << 22) || st.span > (1u << 22)) return NULL;
    const uint8_t *b = a + st.blk;
    if (st.blk == 16 && wn >= 32 && !lw_at(a, wn)) {   /* the rest of the window in one read */
        memcpy(lw.b, &st, sizeof st); lrd(lw.b + 16, a + 16, wn - 16); lw.a = (uintptr_t)a; lw.n = wn;
    }
    pvn_blk_t *B = &out->h;
    lrdw(B, b, 16);
    if (!B->nrec || B->nrec > PVN_MAX_REC || B->data_off < 16 + 36 * B->nrec) return NULL;
    lrdw(out->b + 16, b + 16, 40 * B->nrec);
    if ((ivc[slot].sk & ~(uintptr_t)1) != (uintptr_t)a || ivc[slot].check != st.check) {
        if ((uint32_t)pvr_hash(B, 16 + 36 * B->nrec) != st.check) return NULL;
        ivc[slot].check = st.check; TS.inl_stub++;
    }
    ivc[slot].sk = (uintptr_t)a | (st.blk == 16);
    *check = st.check; *span = st.span; *ba = b;
    return B;
}
/* Native-leaf copies. func_00504520 (texture flag 2) uploads from a cached copy of the SVR payload made by
 * func_005041B0(key = payload, size = GS payload bytes of the header (func_005344D0), name): Heap_Alloc(size) +
 * memcpy(size), cache keyed by (key, name), freed by func_005042D0. A native leaf's data does not end inside that
 * size (baked T8: 16-bit = 2x, T4 bake 4x, the PAL4 tail, .nep blocks appended to the leaf): the copy would stop in
 * the data and the upload would load heap bytes into VRAM (the title screen's blocky tiles). For a valid stub the copy
 * holds stub + block + data, the block right after the stub (blk = 16 in the copy), and never less than the GS size
 * (VQ leaves end inside it: the copy is the original one). The game reads the copy only as upload source (its pixels
 * are the stub). Reached by ld
 * --wrap=func_005041B0 (Makefile GAME_WRAPS; 3 int args); without the wrap, unused. */
extern void *__real_func_005041B0(void *key, int32_t size, void *name) __attribute__((weak));
uint32_t gs_pvr_leaf_bytes(const void *payload) {
    static blkcopy_t lb;
    uint32_t check, span;
    const uint8_t *ba;
    const pvn_blk_t *B = stub_block((const uint8_t *)payload, 0, &check, &span, &ba, &lb);
    if (!B) return 0;
    const pvtx_rec_t *rec = (const pvtx_rec_t *)(B + 1);
    uint32_t e = B->data_off;
    for (uint32_t i = 0; i < B->nrec; i++)
        if (rec[i].size && rec[i].off + ((rec[i].size + 31) & ~31u) > e) e = rec[i].off + ((rec[i].size + 31) & ~31u);
    return 16 + e;
}
void *__wrap_func_005041B0(void *key, int32_t size, void *name) {
    uint32_t n = gs_pvr_leaf_bytes(key);
    if (!n) return __real_func_005041B0(key, size, name);
    pvn_stub_t *c = (pvn_stub_t *)__real_func_005041B0(key, (int32_t)n > size ? (int32_t)n : size, name);
    const pvn_stub_t *st = (const pvn_stub_t *)key;
    if (c && c->blk != 16) {   /* new copy of a stub whose block is elsewhere (.nep): block after the stub (a hit: done) */
        memcpy(c + 1, (const uint8_t *)key + st->blk, n - 16);
        c->blk = 16;
    }
    return c;
}
/* First bytes of an IMAGE transfer at address a: identify it from a native leaf (ictx sequence kept). 1 = identified:
 * records [*pi, *pj) of block *pB, data in the leaf at *pba. */
/* stub_block's first test of a transfer at a without reading it: the word at a lies in the hashed part of ictx's block
 * copy (header, records, src offsets: a .svr leaf's next transfer at a 16-entry CLUT's src offset, 64, lands there)
 * and is not the PVN magic, so the read would return NULL. The copy holds the bytes the leaf had at the asset's first
 * transfer; the transfer is identified only if the stub (magic + check of that block) is still there. */
static int inl_nonstub(const uint8_t *a) {
    if (!ictx.stub || !ictx.blk) return 0;
    const uintptr_t o = (uintptr_t)a - (uintptr_t)ictx.ba;
    if (o > 16 + 36 * ictx.blk->nrec - 4) return 0;
    uint32_t w;
    memcpy(&w, (const uint8_t *)ictx.blk + o, 4);
    return w != PVN_MAGIC;
}
/* ictx's block copy, read now when the asset was identified without it (inl_fast): the bytes stub_block copies, of a
 * block whose stub was just found in place under the same check. NULL: not that block (record count). */
static const pvn_blk_t *ictx_blk(void) {
    if (ictx.blk) return ictx.blk;
    blkcopy_t *o = &ib[ibk ^ 1];
    lrd(o->b, ictx.ba, 16 + 40 * ictx.nrec);
    if (o->h.nrec != ictx.nrec) return NULL;
    ibk ^= 1; ictx.blk = &o->h;
    return ictx.blk;
}
/* nsm: record data known not to begin with the PVN magic: (data address, its asset's stub address + check), noted when
 * a transfer there was read, was no stub, and was identified as that asset's next record. Native record data is
 * written once by the asset load (see fpm): with the stub in place under the same check the word is the one read
 * then, so stub_block would return NULL again. Used only inside the chain that verified the stub (ictx.ser), where
 * nothing wrote game memory since; otherwise the bytes are read, as before (one peek per following transfer). */
#define NSM_N 128u
static struct { uintptr_t a, stub; uint32_t check; } nsm[NSM_N];
static inline unsigned nsm_slot(const uint8_t *a) { const uintptr_t x = (uintptr_t)a; return (unsigned)((x >> 4) ^ (x >> 11) ^ (x >> 18)) & (NSM_N - 1); }
static int inl_identify(uint32_t bytes, const void *p, uint32_t avail, const pvn_blk_t **pB, const uint8_t **pba, uint32_t *pi, uint32_t *pj) {
    const uint8_t *a = (const uint8_t *)p, *ba;
    uint32_t check, off, span;
    const unsigned ns = nsm_slot(a);
    int nomagic = 0;
    const pvn_blk_t *B = NULL;
    if (inl_nonstub(a)) { }
    else if (ictx.stub && &dc_dma_chain_serial && ictx.ser == dc_dma_chain_serial && nsm[ns].a == (uintptr_t)a &&
             nsm[ns].stub == (uintptr_t)ictx.stub && nsm[ns].check == ictx.check) { }
    else { B = stub_block(a, avail, &check, &span, &ba, &ib[ibk ^ 1]); nomagic = sb_nomagic; }
    if (B) {
        ibk ^= 1;                                        /* B = &ib[ibk].h: the probe buffer becomes ictx's copy */
        ictx.stub = a; ictx.blk = B; ictx.ba = ba; ictx.span = span; ictx.check = check; ictx.next = 0; off = 0; ictx.nrec = B->nrec;
        if (&dc_dma_chain_serial) ictx.ser = dc_dma_chain_serial;
    } else {
        if (!ictx.stub) return 0;
        off = (uint32_t)(a - ictx.stub);
        if (a < ictx.stub || off >= ictx.span || off == 0 || ictx.next >= ictx.nrec) { ictx.stub = NULL; return 0; }
        if (!&dc_dma_chain_serial || ictx.ser != dc_dma_chain_serial) {
            pvn_stub_t st;                               /* the asset must still be there */
            lrdw(&st, ictx.stub, sizeof st);
            if (st.magic != PVN_MAGIC || st.check != ictx.check) { ictx.stub = NULL; return 0; }
            if (&dc_dma_chain_serial) ictx.ser = dc_dma_chain_serial;
        }
        B = ictx_blk(); ba = ictx.ba;
        if (!B) { ictx.stub = NULL; return 0; }
    }
    const pvtx_rec_t *rec = (const pvtx_rec_t *)(B + 1);
    const uint32_t *src = (const uint32_t *)(rec + B->nrec);
    uint32_t i = ictx.next, j = i;
    while (j < B->nrec && src[j] == off) j++;
    if (j == i || rec[i].usize != bytes) { TS.inl_bad++; ictx.stub = NULL; return 0; }
    ictx.next = j;
    if (nomagic) { nsm[ns].a = (uintptr_t)a; nsm[ns].stub = (uintptr_t)ictx.stub; nsm[ns].check = ictx.check; }
    *pB = B; *pba = ba; *pi = i; *pj = j;
    return 1;
}
/* fpm: data fingerprints (rec_fp) by asset and record: block address + check of the identified asset (ictx) + record
 * index. A leaf's native data is written once by the asset load and read only (the game addresses the original
 * payload, which a native leaf no longer holds; its in-place CLUT entries are the stub's bytes): while its stub is in
 * place with the same check (verified by this transfer's identification), the bytes rec_fp reads are the ones it read
 * before. g67 Dragon Road: ~110 fingerprints per frame, two peeks and two 64-byte hashes each. */
#define FPM_N 128u
static struct { uintptr_t ba; uint32_t check, fp, idx; } fpm[FPM_N];
static uint32_t fpm_hit;
static uint32_t rec_fpm(const pvtx_rec_t *R, const uint8_t *d, uint32_t idx) {
    const uintptr_t ba = (uintptr_t)ictx.ba;
    const unsigned h = (unsigned)((ba >> 5) ^ (ba >> 12) ^ (idx * 0x9E37u)) & (FPM_N - 1);
    if (fpm[h].ba == ba && fpm[h].check == ictx.check && fpm[h].idx == idx) { fpm_hit++; return fpm[h].fp; }
    const uint32_t fp = rec_fp(R, d);
    fpm[h].ba = ba; fpm[h].check = ictx.check; fpm[h].idx = idx; fpm[h].fp = fp;
    return fp;
}
/* cfm: the same for a CLUT record's entries (all of them: at most 1 KiB), so the identical re-upload of a CLUT (the
 * game re-sends every CLUT each frame) compares fingerprints, as it does for the texture record, instead of reading
 * the entries from the leaf and comparing them with the upload's copy: the entries are native data of the leaf like
 * the texture's, trusted the same way, under the stub check of this transfer's identification (b190p Dragon Road:
 * a 1 KiB peek, copy and compare per 256-colour CLUT re-upload).  Separate table: fpm is full with texture records.
 * A miss hashes the entries (inl_attach: its copy; inl_same: read from the leaf). */
#define CFM_N 256u
static struct { uintptr_t ba; uint32_t check, fp, idx; } cfm[CFM_N];
static inline uint32_t clut_fp(const void *e, uint32_t n) { const uint64_t h = pvr_hash(e, n); return (uint32_t)h ^ (uint32_t)(h >> 32); }
static inline unsigned cfm_slot(uint32_t idx) { const uintptr_t ba = (uintptr_t)ictx.ba; return (unsigned)((ba >> 5) ^ (ba >> 12) ^ (idx * 0x9E37u)) & (CFM_N - 1); }
static void cfm_put(uint32_t idx, uint32_t fp) {
    const unsigned h = cfm_slot(idx);
    cfm[h].ba = (uintptr_t)ictx.ba; cfm[h].check = ictx.check; cfm[h].idx = idx; cfm[h].fp = fp;
}
/* e: the record's entries when the caller has them (n bytes), else NULL: read from the leaf at d */
static uint32_t clut_fpm(const uint8_t *d, uint32_t n, uint32_t idx, const void *e) {
    const unsigned h = cfm_slot(idx);
    if (cfm[h].ba == (uintptr_t)ictx.ba && cfm[h].check == ictx.check && cfm[h].idx == idx) return cfm[h].fp;
    uint32_t c[256];
    const uint32_t fp = clut_fp(e ? e : lget((uint8_t *)c, d, n), n);
    cfm_put(idx, fp);
    return fp;
}
/* An identified transfer becomes upload U: records copied, CLUT entries copied, texture data in VRAM (parked or loaded). */
static void inl_attach(upl_t *U, const pvn_blk_t *B, const uint8_t *ba, uint32_t i, uint32_t j, const void *srca) {
    const pvtx_rec_t *rec = (const pvtx_rec_t *)(B + 1);
    uint64_t t0 = DC_STAT_NS();
    U->nr = j - i > 2 ? 2 : (uint8_t)(j - i);
    pvtx_rec_t *rc = rc_get(U->nr);
    if (!rc) U->nr = 0;
    if (rc) memcpy(rc, &rec[i], U->nr * sizeof *rec); else TS.inl_fail++;
    U->r0 = rc; U->rdata = NULL; U->inl = 1; U->done = 1;
    U->id = ((uint64_t)rec[i].hhi << 32) | rec[i].hlo;
    CM(cm_id(ub[U - upl].b0, U->id));
    for (uint32_t k = 0; k < U->nr; k++) {
        const pvtx_rec_t *R = &U->r0[k];
        const uint8_t *d = ba + R->off;                  /* record data in the leaf */
        if (R->kind == PVTX_CLUT && !U->cdat && R->fmt && R->fmt <= 256) {
            const unsigned h = cfm_slot(i + k);   /* fingerprint known (cfm): a kept copy of this record, no copy */
            uint32_t *c = cfm[h].ba == (uintptr_t)ictx.ba && cfm[h].check == ictx.check && cfm[h].idx == i + k
                          ? cdat_take(R->fmt, R->hhi, R->hlo, cfm[h].fp) : NULL;
#ifndef DC_NOSTATS
            if (c) uc.cswap++; else { uc.ccopy++; uc.ccopy_b += R->fmt * 4u; }
#endif
            if (c) { U->cdat = c; U->cn = (uint16_t)(R->fmt | k << 12); U->cfp = cfm[h].fp; }
            else if ((U->cdat = cdat_get(R->fmt))) { U->cn = (uint16_t)(R->fmt | k << 12); lrdw(U->cdat, d, R->fmt * 4); U->cfp = clut_fpm(d, R->fmt * 4, i + k, U->cdat); }
            else TS.inl_fail++;
        } else if (R->kind == PVTX_TEX && !U->vram) {
            uint32_t fp = rec_fpm(R, d, i + k);
            int j = park_take(R, fp);
            if (j < 0 && rs_steal(R, fp)) j = park_take(R, fp);   /* asleep in a set (another DBP, another packet) */
            U->vk = (uint8_t)k; U->vfp = fp; uvh[U - upl] = VFP_H(fp);
#ifndef DC_NOSTATS
            uc.swap += j >= 0;
#endif
            if (j >= 0) {               /* same record released by a GS overwrite: its VRAM still holds the data */
                const park_t *e = &park[j];
                U->vram = e->p; U->vbytes = e->b32 * 32u; U->vtoff = e->toff; U->vstamp = e->stamp;
                TS.inl_park -= U->vbytes; TS.inl_reuse++; TS.inl_reuse_bytes += U->vbytes; TS.inl_vram += U->vbytes;
                for (uint16_t g = e->vg; g; ) {   /* its ghosts: attached to this upload (view_get) */
                    view_t *v = &views[g - 1];
                    g = v->unext;
                    v->ghost = 2; v->upl = (int16_t)(U - upl); v->toff = U->vtoff;
                    if (v->borrow) v->vram = U->vram;   /* the T4 marker holds none: view_drop_vram would free it as its own */
                    ul_link(v);
                }
                park_del(j);
            } else {
#ifndef DC_NOSTATS
                const uint32_t pk = R->hlo ^ fp;
                const unsigned ps = pl_slot(pk), why = pl[ps].k == pk && pl[ps].why ? pl[ps].why - 1u : (unsigned)PF_N;
                const uint64_t tl = DC_STAT_NS();
                uc.load[why]++; uc.load_b[why] += R->size;
#endif
                if (rec_vram(R, d, 1, &U->vram, &U->vbytes, &U->vtoff) == 0) TS.inl_vram += U->vbytes;
                else TS.inl_fail++;
#ifndef DC_NOSTATS
                uc.ld_us += (uint32_t)((DC_STAT_NS() - tl) / 1000);
#endif
            }
        }
    }
    const int x = rc ? rc_idx(rc) : -1;
    if (x >= 0 && j <= 255) {
        rcx[x].src = (uintptr_t)srca; rcx[x].stub = (uintptr_t)ictx.stub; rcx[x].check = ictx.check; rcx[x].span = ictx.span;
        rcx[x].blk = (int32_t)(ictx.ba - ictx.stub); rcx[x].i = (uint8_t)i; rcx[x].j = (uint8_t)j; rcx[x].nrec = (uint8_t)B->nrec; rcx[x].ok = 1;
    }
    TS.inl++; TS.inl_bytes += U->bytes; TS.inl_ns += DC_STAT_NS() - t0;
}
/* Would inl_attach turn the identified records into exactly what upload O holds? Same records, the CLUT entries it
 * would copy equal to O's copy (by fingerprint: cfm), and its texture record = O's VRAM record with the same data
 * fingerprint (park_take's test). Anything O lacks (a failed copy or load) -> no: the normal path retries it. */
static int inl_same_recs(const upl_t *O, const uint8_t *ba, uint32_t i, uint32_t nr);
static int inl_same(const upl_t *O, const pvn_blk_t *B, const uint8_t *ba, uint32_t i, uint32_t j) {
    const pvtx_rec_t *rec = (const pvtx_rec_t *)(B + 1);
    const uint32_t nr = j - i > 2 ? 2 : j - i;
    if (!O->inl || !O->done || O->nr != nr || memcmp(O->r0, &rec[i], nr * sizeof *rec)) return 0;
    return inl_same_recs(O, ba, i, nr);
}
/* the data part: O's records are the transfer's */
static int inl_same_recs(const upl_t *O, const uint8_t *ba, uint32_t i, uint32_t nr) {
    int clut = 0, tex = 0;
    for (uint32_t k = 0; k < nr; k++) {
        const pvtx_rec_t *R = &O->r0[k];
        const uint8_t *d = ba + R->off;
        if (R->kind == PVTX_CLUT && !clut && R->fmt && R->fmt <= 256) {
            clut = 1;
            if (!O->cdat || clut_fpm(d, R->fmt * 4, i + k, NULL) != O->cfp) return 0;
        } else if (R->kind == PVTX_TEX && !tex) {
            tex = 1;
            if (!O->vram || O->vk != k || rec_fpm(R, d, i + k) != O->vfp) return 0;
        }
    }
    return 1;
}

/* inl_fast: the transfer at address a over upload O of its geometry (xfer.same) comes from where O came from (rcx: same
 * source address, same stub address / check / blk / span, O's record range next in the asset's sequence). Then
 * inl_identify would find O's record range again: the block of a stub in place under a check that was verified (ivc)
 * is the block O's records were copied from, as ivc already assumes when it skips the block hash. So the block is not
 * read (ictx.blk stays NULL until something needs it: ictx_blk), only what decides: the 16 stub bytes at a (first
 * transfer: one small peek instead of the 256-byte window and the block copy), or that a holds no stub (a following
 * transfer: nsm inside the chain, else its first word) and, outside the chain, the stub again, as inl_identify.
 * 1: identified, ictx as inl_identify leaves it, records [*pi, *pj); 0: not identified (ictx reset, as inl_identify);
 * -1: not this case, nothing changed: inl_identify decides. */
static int inl_fast(const upl_t *O, const uint8_t *a, uint32_t *pi, uint32_t *pj) {
    const int x = O->r0 ? rc_idx(O->r0) : -1;
    if (x < 0 || !rcx[x].ok || rcx[x].src != (uintptr_t)a || ((uintptr_t)a & 3)) return -1;
    pvn_stub_t st;
    if (rcx[x].stub == (uintptr_t)a) {   /* the asset's first transfer: its stub */
        const unsigned slot = ivc_slot(a);
        if ((ivc[slot].sk & ~(uintptr_t)1) != (uintptr_t)a || ivc[slot].check != rcx[x].check) return -1;
        lrd(&st, a, sizeof st);
        if (st.magic != PVN_MAGIC || st.check != rcx[x].check || st.blk != rcx[x].blk || st.span != rcx[x].span) return -1;
        ivc[slot].sk = (uintptr_t)a | (st.blk == 16);
        ictx.stub = a; ictx.blk = NULL; ictx.ba = a + st.blk; ictx.span = st.span; ictx.check = st.check; ictx.nrec = rcx[x].nrec;
        if (&dc_dma_chain_serial) ictx.ser = dc_dma_chain_serial;
        ictx.next = rcx[x].j;
        *pi = 0; *pj = rcx[x].j;
        return 1;
    }
    if (!ictx.stub || rcx[x].stub != (uintptr_t)ictx.stub || rcx[x].check != ictx.check || rcx[x].i != ictx.next ||
        rcx[x].nrec != ictx.nrec || rcx[x].span != ictx.span) return -1;
    const unsigned ns = nsm_slot(a);
    int nomagic = 0;
    if (!inl_nonstub(a) &&
        !(&dc_dma_chain_serial && ictx.ser == dc_dma_chain_serial && nsm[ns].a == (uintptr_t)a && nsm[ns].stub == (uintptr_t)ictx.stub &&
          nsm[ns].check == ictx.check)) {
        uint32_t w;
        lrd(&w, a, 4);
        if (w == PVN_MAGIC) return -1;
        nomagic = 1;
    }
    if (!&dc_dma_chain_serial || ictx.ser != dc_dma_chain_serial) {
        lrd(&st, ictx.stub, sizeof st);                  /* the asset must still be there */
        if (st.magic != PVN_MAGIC || st.check != ictx.check) { ictx.stub = NULL; return 0; }
        if (&dc_dma_chain_serial) ictx.ser = dc_dma_chain_serial;
    }
    ictx.next = rcx[x].j;
    if (nomagic) { nsm[ns].a = (uintptr_t)a; nsm[ns].stub = (uintptr_t)ictx.stub; nsm[ns].check = ictx.check; }
    *pi = rcx[x].i; *pj = rcx[x].j;
    return 1;
}

/* current IMAGE transfer: identified from a native leaf (first bytes) or by a streaming hash as it arrives (no copy
 * of the bytes; skipped when no pack is attached outside development builds).
 * same: the transfer has the geometry (DBP, size, PSM) of the one live native-leaf upload it overlaps and touches no
 * DT binding or render target: whether it replaces that upload is decided at its first bytes (b0..psm: the begin
 * parameters). An identical re-upload (the game re-sends its textures every frame: about half of the b51 title's 63
 * uploads per frame reused parked VRAM) keeps the upload, its views, its VRAM and the draw state; anything else runs
 * the begin then, before the bytes are identified, as before. */
/* kl / kgen: us_lt(b1) of the begin and the us[] generation it was made in (us_gen: every change of us[]), for the
 * begin a candidate runs at its first bytes after all: no second search while us[] is the one searched. */
static struct { int u, same; uint32_t got, total; pvr_hash_t hs; uint32_t b0, b1, bytes, rrw, rrh, psm; int kl; uint32_t kgen; } xfer = { -1, 0, 0, 0, { 0, 0, 0, 0, { 0 } }, 0, 0, 0, 0, 0, 0, 0, 0 };
static void tgt_invalidate_range(uint32_t b0, uint32_t b1);
static int tgt_overlaps_range(uint32_t b0, uint32_t b1);
/* any DT-bound view: DT_EACH walks all VIEW_MAX / 32 mask words per IMAGE upload (g67: ~37% of xfer_start's time, most
 * uploads with no DT binding at all); the OR of the words, kept until view_link / view_unindex change a bit (b190p
 * Dragon Road: the OR pass itself, twice per replaced upload, 0.14 ms per frame) */
static inline int dt_any(void) {
    if (__builtin_expect(dtm_chg, 0)) {
        uint32_t m = 0;
        for (unsigned w = 0; w < (VIEW_MAX + 31) / 32; w++) m |= dtm[w];
        dtm_any = m != 0; dtm_chg = 0;
    }
    return dtm_any;
}

/* kl: us_lt(xfer.b1) when the caller has it for the current us[] (xfer_begin), else -1 */
static void xfer_start(int kl) {   /* the begin of an IMAGE upload: overlapped uploads and DT bindings go, a new slot */
    const uint32_t dbp = xfer.b0, n1 = xfer.b1, bytes = xfer.bytes;
    xfer.u = -1; xfer.same = 0;
    if (kl < 0) kl = us_lt(n1);
    const int slot = upl_take(dbp, n1, &kl);
    if (dt_any()) DT_EACH(k)               /* DT bindings overwritten by an IMAGE upload */
        if (views[k].blk < n1 && dbp < views[k].blk + views[k].blocks) view_free(&views[k]);
    tgt_invalidate_range(dbp, n1);
    if (slot < 0) { warn_once(4, "upload table full"); return; }
    memset(&upl[slot], 0, sizeof upl[slot]);
    upl[slot].bytes = bytes; upl[slot].seq = ++upl_seq;
    upl[slot].rrw = (uint16_t)xfer.rrw; upl[slot].rrh = (uint16_t)xfer.rrh; upl[slot].psm = (uint8_t)xfer.psm;
    ub[slot].b0 = (uint16_t)dbp; ub[slot].b1 = (uint16_t)(n1 < 0xFFFF ? n1 : 0xFFFF);
    if (kl >= 0) us_add_at(slot, kl);        /* not in the place of overlapped ones (upl_take) */
    if (slot >= upl_hi) upl_hi = slot + 1;
    DC_STAT(if (nus > upl_peak) upl_peak = (uint16_t)nus);
    if (upl_hi > upl_hi_peak) upl_hi_peak = (uint16_t)upl_hi;
    xfer.u = slot; xfer.got = 0; xfer.total = bytes;
    CM(cm_put(dbp, n1, 0, 0));
    pvr_hash_init(&xfer.hs, bytes);
}
static void xfer_begin(void) {
    unsigned dpsm = (gs.bitbltbuf >> 56) & 0x3F, bpp = psm_bpp(dpsm);
    uint32_t rrw = gs.trxreg & 0xFFF, rrh = (gs.trxreg >> 32) & 0xFFF, dbp = (gs.bitbltbuf >> 32) & 0x3FFF;
    pd_sync();
    xfer.u = -1; xfer.same = 0;
    if (((gs.trxdir) & 3) != 0) { if ((gs.trxdir & 3) == 2) warn_once(0, "local->local copy ignored"); return; }
    if (!bpp) { warn_once(1, "IMAGE upload with unsupported DPSM ignored"); return; }
    if (((gs.trxpos >> 32) & 0x7FF) || ((gs.trxpos >> 48) & 0x7FF)) warn_once(2, "IMAGE DSAX/DSAY != 0 ignored");
    uint32_t bytes = (rrw * rrh * bpp + 7) / 8;   /* < 2^30: RRW, RRH < 2^12, bpp <= 32 */
    S.uploads++; S.upl_bytes += bytes;
    if (!rrw || !rrh) return;
    uint32_t n1 = dbp + (bytes + 255) / 256;
    xfer.b0 = dbp; xfer.b1 = n1; xfer.bytes = bytes; xfer.rrw = rrw; xfer.rrh = rrh; xfer.psm = dpsm;
    int cand = -1, kl = -1;
    {   /* a live upload at this DBP with this geometry holds exactly [dbp, n1): it is the one overlapped upload the
         * search below finds (live ranges are disjoint) */
        const int hs = us_base(dbp);
        if (hs >= 0) {
            const upl_t *O = &upl[hs];
            if (O->inl && O->done && O->bytes == bytes && O->rrw == rrw && O->rrh == rrh && O->psm == dpsm) cand = hs;
        }
    }
    if (cand < 0) {   /* the one overlapped upload (us[] run of length 1), a native leaf of the same geometry */
        kl = us_lt(n1);
        const int k = kl - 1;
        if (k >= 0 && ub[us[k]].b1 > dbp && !(k >= 1 && ub[us[k - 1]].b1 > dbp)) {
            const upl_t *O = &upl[us[k]];
            if (O->inl && O->done && ub[us[k]].b0 == dbp && O->bytes == bytes && O->rrw == rrw && O->rrh == rrh && O->psm == dpsm) cand = us[k];
        }
    }
    if (cand >= 0 && dt_any()) DT_EACH(k) if (views[k].blk < n1 && dbp < views[k].blk + views[k].blocks) { cand = -1; break; }
    if (cand >= 0 && !tgt_overlaps_range(dbp, n1)) { xfer.u = cand; xfer.same = 1; xfer.got = 0; xfer.total = bytes; xfer.kl = kl; xfer.kgen = kl >= 0 ? us_gen : us_gen - 1; return; }
    xfer_start(kl);
}
#pragma GCC push_options
#pragma GCC optimize("O2")
static void xfer_feed(const void *p, uint32_t n) {
    rl_sync();
    if (xfer.u < 0) return;
    if (n > xfer.total - xfer.got) n = xfer.total - xfer.got;
    if (!xfer.got) {
        const pvn_blk_t *B = NULL; const uint8_t *ba = NULL; uint32_t i = 0, j = 0;
        const int fast = xfer.same ? inl_fast(&upl[xfer.u], (const uint8_t *)p, &i, &j) : -1;
        const int id = fast >= 0 ? fast : inl_identify(xfer.total, p, n, &B, &ba, &i, &j);   /* may open the window (lw) */
        int done = 0;
        if (fast > 0) ba = ictx.ba;
        if (xfer.same) {
            const upl_t *O = &upl[xfer.u];
            if (id && (fast > 0 ? inl_same_recs(O, ba, i, O->nr) : inl_same(O, B, ba, i, j))) {   /* identical re-upload: nothing changes (counted as a park reuse) */
                TS.inl++; TS.inl_bytes += O->bytes;
#ifndef DC_NOSTATS
                if (O->vram) uc.same++; else uc.clut++;
#endif
                if (O->vram) { TS.inl_reuse++; TS.inl_reuse_bytes += O->vbytes; }
                {   const uint32_t s = ub[xfer.u].set; if (s) rs_mix[(s - 1) / 32] |= 1u << (s - 1) % 32; }
                xfer.u = -1; xfer.same = 0;
                done = 1;
            } else {
                xfer_start(xfer.kgen == us_gen ? xfer.kl : -1);
                done = xfer.u < 0;
            }
        }
        if (!done && id && fast > 0 && !(B = ictx_blk())) { ictx.stub = NULL; TS.inl_bad++; done = -1; }   /* (not that block: unidentified) */
        if (!done && id) { inl_attach(&upl[xfer.u], B, ba, i, j, p); xfer.u = -1; dirty |= D_UPL; done = 1; }
        if (done < 0) done = 0;
        lw.n = 0;                                            /* the window ends with this call */
        if (done) return;
    }
    upl_t *U = &upl[xfer.u];
    uint64_t t0 = DC_STAT_NS();
    if (npk) pvr_hash_update4(&xfer.hs, p, n);
    xfer.got += n;
    if (xfer.got >= xfer.total) {           /* complete: identity -> pack records */
        U->id = pvr_hash_final(&xfer.hs); U->done = 1;
        CM(cm_id(ub[U - upl].b0, U->id));
        U->r0 = npk ? pk_find(U->id, U->bytes, &U->nr, &U->rdata) : NULL;
        TS.xfers++; TS.xfer_bytes += U->bytes;
        xfer.u = -1; dirty |= D_UPL;         /* CLUT / texture content changed */
    }
    TS.hash_ns += DC_STAT_NS() - t0;
}
#pragma GCC pop_options

/* ---------------- CLUT / palette banks ---------------- */
/* tv_ci: first upload of the set tex_view just found live (its CLUT as a rule), for the palette bind right after; -1: none */
static inline int clut_at(uint32_t cbp) {            /* the only live upload starting at CBP, -1: none */
    const int i = tv_ci;
    if (i >= 0 && ub[i].b0 == cbp) return i;
    pd_sync();
    return us_base(cbp);
}
static int clut_ok(int i, uint32_t cpsm) {           /* i, if it is a complete CLUT-sized upload with a PSM matching CPSM; else -1 */
    if (i >= 0 && upl[i].done && (cpsm == 0 ? upl[i].psm == 0 : upl[i].psm == 2 || upl[i].psm == 10) && upl[i].rrw * upl[i].rrh <= 256) return i;
    return -1;
}
static int clut_upl(uint32_t cbp, uint32_t cpsm) { return clut_ok(clut_at(cbp), cpsm); }
static const pvtx_rec_t *rec_clut(const upl_t *U) {
    for (uint32_t k = 0; U->r0 && k < U->nr; k++) if (U->r0[k].kind == PVTX_CLUT) return &U->r0[k];
    return NULL;
}

/* Palette RAM: 64 units of 16 entries (a 256-entry CLUT takes 16 units from a bank's start on, or the first 8 of them: pb[].nu; the others are free for 16-entry ones). Units hold CLUT records keyed by
 * record identity (identical CLUTs at different CBPs or re-uploaded share a unit) + CSA + size. A unit is rewritten
 * once no frame in flight uses it; failing that, one not used by the frame being built, after a wait for the PVR (counted: pal_steal). */
static struct { uint64_t id; uint32_t csa, ncol; uint8_t valid, nu; uint16_t ge1, ge80; } pb[64];   /* indexed by first unit; id = CLUT hash;
                                                                                * PAL4: entries with GS alpha >= 1 / >= 0x80 */
static uint32_t unit_last[64];                                                  /* frame stamp of last use */
/* pbm: unit + 1 of the entry last found or bound for a key (direct mapped by key hash; 0: none). A key is in at most one
 * valid entry (bound only when the search finds none, and binding invalidates the entries it overlaps), so a checked
 * hit is the entry the search over all 64 would return. */
#define PBM_N 32u
#define PAL_COLD 64u      /* frames */
static uint8_t pbm[PBM_N];
#define PU(f, cpsm) ((uint8_t)((f) + 1 + ((cpsm) != 0) * 128))   /* ub_t.pu: first unit, whether CPSM was a 16-bit one (clut_ok) */
static inline unsigned pbm_slot(uint64_t id, uint32_t csa, unsigned ncol) {
    const uint32_t x = (uint32_t)id ^ (uint32_t)(id >> 32) ^ csa * 0x9E3779B1u ^ ncol;
    return (x ^ x >> 5 ^ x >> 13 ^ x >> 21) & (PBM_N - 1);
}
static __attribute__((noinline)) int pal_bind_new(int ui, uint32_t csa, uint32_t cpsm, unsigned ncol) {   /* ui: clut_at's */
    ui = clut_ok(ui, cpsm);
    if (ui < 0) { warn_once(6, "CLUT upload not found for TEX0 (CBP)"); return -2; }
    const upl_t *U = &upl[ui];
    const pvtx_rec_t *C = rec_clut(U);
    const uint32_t *cd = C ? (U->inl ? U->cdat : (const uint32_t *)(U->rdata + C->off)) : NULL;
    uint64_t id;
    if (cd) id = ((uint64_t)C->hhi << 32) | C->hlo;
    else {
        tex_miss(U, "clut", cpsm, U->rrw, U->rrh); TS.miss_clut++;
        return -2;
    }
    const int nunit = ncol != 256 ? 1 : C->aux == 128 ? 8 : 16;      /* (aux 128: the texels use the first 128 entries, pvrtex.py pal128) */
    const unsigned ms = pbm_slot(id, csa, ncol);
    int f = (int)pbm[ms] - 1;
    if (!(f >= 0 && pb[f].valid && pb[f].id == id && pb[f].csa == csa && pb[f].ncol == ncol))
        for (f = 0; f < 64 && !(pb[f].valid && pb[f].id == id && pb[f].csa == csa && pb[f].ncol == ncol); f++) {}
    if (f < 64) {
        pbm[ms] = (uint8_t)(f + 1); ub[ui].pu = PU(f, cpsm);
        for (int k = 0; k < nunit; k++) unit_last[f + k] = frame_no;
        DC_STAT(S.pal_hit++);
        return f;
    }
    uint32_t r = retired();
    int best = -1; uint32_t best_age = 0xFFFFFFFFu;
    /* A 256-colour palette needs a whole bank that this frame has not used. The 16-colour ones took the units in turn, every one of the 64 before any again: once 49 had been
     * loaded since the boot a stage's 30 to 40 lay in all four banks, and a button prompt (PAL8) was not drawn, picture after picture (Moray: `full` 100). They keep out
     * of bank p8_b while the others have a unit unused for PAL_COLD frames.  No bank free all the same: the one with the fewest units in use is emptied for the next frame,
     * and until frame p8_to they stay out of it as long as the others have any that is not in use */
    static uint32_t p8_to; static uint8_t p8_b, p8_n = 16;   /* (they keep out of the units the last 256-colour one needed) */
    if (nunit > 1) p8_n = (uint8_t)nunit;
    int in = -1; uint32_t in_age = 0xFFFFFFFFu;       /* the oldest unit in p8_b */
    /* PAL8 from bank 0 upwards, PAL4 from unit 63 downwards */
    for (int c = 0; c < 64; c += nunit > 1 ? 16 : 1) {
        int u = nunit > 1 ? c : 63 - c;
        uint32_t newest = 0;
        for (int k = 0; k < nunit; k++) if (unit_last[u + k] > newest) newest = unit_last[u + k];
        if (newest >= frame_no) continue;             /* used by the frame being built */
        if (nunit == 1 && u >> 4 == p8_b && (u & 15) < p8_n) { if (newest < in_age) { in_age = newest; in = u; } }
        else if (newest < best_age) { best_age = newest; best = u; }
    }
    if (in_age < best_age && (best < 0 || best_age > r || (frame_no >= p8_to && frame_no - best_age < PAL_COLD))) { best = in; best_age = in_age; }
    if (best < 0) {
        int few = 17;
        for (int q = 0; q < 4 && nunit > 1; q++) {
            int n = 0;
            for (int k = 0; k < nunit; k++) n += unit_last[16 * q + k] >= frame_no;
            if (n < few && !(pb[16 * q].valid && pb[16 * q].ncol == 256)) { few = n; p8_b = (uint8_t)q; }
        }
        if (few < 17) {                                /* (what this frame drew with them stays: only their keys go) */
            p8_to = frame_no + PAL_COLD;
            for (int k = 0; k < nunit; k++) pb[16 * p8_b + k].valid = 0;
            for (int i = 0; i < upl_hi; i++) if (ub[i].pu && !pb[(ub[i].pu & 127) - 1].valid) ub[i].pu = 0;
        }
        TS.pal_full++; dc_perf_lost++; return -1;
    }
    if (best_age > r) { TS.pal_steal++; ta_wait_idle(); }   /* an earlier frame may still be drawn with these colours (a console reads them while it
                                                             * draws, Flycast when the render starts); once waited, at once for the rest of the frame */
    {
        const uint32_t *t = cd;
        uint32_t cnt = C->fmt, base = cnt >= 256 ? csa * 16 : 0;
        uint32_t g1 = 0, g8 = 0, pal[16];
        for (unsigned i = 0; i < 16u * (unsigned)nunit; i++) {
            uint32_t e = base + i < cnt ? t[base + i] : 0;
            pal[i & 15] = e;
            if ((i & 15) == 15) ta_pal((uint32_t)best + (i >> 4), pal);
            if (i < 16) { g1 |= (uint32_t)((e >> 24) != 0) << i; g8 |= (uint32_t)((e >> 24) == 255) << i; }   /* GS a >= 1 / >= 0x80 */
        }
        pb[best].ge1 = (uint16_t)g1; pb[best].ge80 = (uint16_t)g8;
        TS.clut_hit++;
    }
    for (int u = 0; u < 64; u++)                       /* entries overlapping the chosen units become invalid */
        if (pb[u].valid) { int n = pb[u].nu; if (u < best + nunit && best < u + n) pb[u].valid = 0; }
    for (int i = 0; i < upl_hi; i++) if (ub[i].pu && !pb[(ub[i].pu & 127) - 1].valid) ub[i].pu = 0;   /* (those of units not rewritten are valid) */
    ub[ui].pu = PU(best, cpsm);
    pb[best].id = id; pb[best].csa = csa; pb[best].ncol = ncol; pb[best].valid = 1; pb[best].nu = (uint8_t)nunit; pbm[ms] = (uint8_t)(best + 1);
    for (int k = 0; k < nunit; k++) unit_last[best + k] = frame_no;
    S.pal_new++;
    return best;
}
/* An upload's CLUT and its record stay as they are until its slot is given back (asleep or not), so the units it was bound to last (ub[].pu, 0: none) still
 * hold it if none of them was written since (pal_bind_new clears pu then) and CSA and size are the same: nothing of upl[], the records or the key is read. */
static int pal_bind(uint32_t cbp, uint32_t csa, uint32_t cpsm, unsigned ncol) {
    const int i = clut_at(cbp);
    const uint32_t u = i >= 0 ? ub[i].pu : 0;
    if (__builtin_expect(u != 0, 1) && u >> 7 == (cpsm != 0)) {
        const uint32_t f = (u & 127) - 1;
        if (pb[f].csa == csa && pb[f].ncol == ncol) {
            for (uint32_t k = f + pb[f].nu; k-- > f; ) unit_last[k] = frame_no;
            DC_STAT(S.pal_hit++);
            return (int)f;
        }
    }
    return pal_bind_new(i, csa, cpsm, ncol);
}

/* Bind a build-time record. Pack: native data straight from the pack into VRAM (re-creatable after eviction).
 * Native leaf: the VRAM the upload loaded at transfer time (borrowed; released with the upload). */
static int view_from_rec(view_t *V, const pvtx_rec_t *R) {
    uint64_t t0 = DC_STAT_NS();
    const upl_t *U = &upl[V->upl];
    const uint8_t *src = U->rdata ? U->rdata + R->off : NULL;
    if (U->inl) {
        if (!U->vram) return -1;            /* preload failed (counted): the source may be gone, nothing to bind */
        V->vram = U->vram; V->toff = U->vtoff; V->bytes = 0; V->borrow = 1; V->rec = NULL;
    } else {
        if (rec_vram(R, src, 0, &V->vram, &V->bytes, &V->toff)) return -2;
        V->rec = R;
    }
    V->fmt = R->fmt & ~PVTX_FMT_NS; V->ns = (uint8_t)(R->fmt & 15); V->sz = (uint8_t)(((V->tw - 3u - (V->ns & 3u)) & 7) << 3 | ((V->th - 3u - (V->ns >> 2)) & 7));
    V->pal = (R->psm == 0x14 && !(R->flags & PVTX_FL_BAKED)) ? 4 : (R->psm == 0x13 && !(R->flags & PVTX_FL_BAKED)) ? 8 : 0;
    V->alpha = (R->flags & PVTX_FL_KIND) != 0;
    V->kb = (uint8_t)(8 | (uint32_t)V->alpha << 2 | (R->flags & PVTX_FL_AMIN) >> PVTX_FL_AMIN_SHIFT);
    V->amask = V->pal == 4 && (R->aux & PVTX_PAL4_MASK) ? (uint16_t)R->aux : 0;
    TS.tex_hit++; TS.upload_ns += DC_STAT_NS() - t0;
    return 0;
}
/* The record of upload U (done) a view with this key binds: 0 and *Rp, -3: none, a T4 record baked at build time
 * (bound through its CLUT pairing), -1: none. */
static int view_pick(const upl_t *U, int at0, unsigned psm, unsigned tw, unsigned th, int baked, uint32_t cbp,
                     uint32_t cpsm, const pvtx_rec_t **Rp) {
    const pvtx_rec_t *R = NULL;
    const uint8_t twth = (uint8_t)(tw | (th << 4));
    if (U->r0 && at0) {
        for (uint32_t k = 0; k < U->nr && !R; k++) {
            const pvtx_rec_t *c = &U->r0[k];
            if (c->kind != PVTX_TEX || c->psm != psm || c->twth != twth) continue;
            if (c->flags & PVTX_FL_BAKED) {   /* colour applied at build time: the CLUT at CBP must be the paired one.  CSA is only where the GS puts it in
                                               * its CLUT buffer: a second layer's texture (context 2) goes beside the first one's */
                if (!baked) continue;
                int ci = clut_upl(cbp, cpsm);
                if (ci < 0 || (uint32_t)upl[ci].id != c->aux) continue;
            } else if (baked && c->psm != 0x13) continue;   /* T8 view: baked record, or PAL8 (CLUT bound at draw) */
            if (c->flags & PVTX_FL_BANDS) {   /* banded level: every extra band must be resident and the paired one */
                uint32_t nb = (c->flags & PVTX_FL_BANDS) >> 4, step = (U->bytes + 255) / 256, ok = 1;
                for (uint32_t b = 1; b <= nb && ok; b++) {
                    int f = 0;
                    const int bi = us_start(ub[U - upl].b0 + b * step);   /* the only live upload starting there */
                    if (bi >= 0) {
                        const upl_t *B = &upl[bi];
                        if (B->done && B->r0)
                            for (uint32_t q = 0; q < B->nr; q++) if (B->r0[q].kind == PVTX_KNOWN && B->r0[q].aux == c->hlo) f = 1;
                    }
                    ok = f;
                }
                if (!ok) continue;
            }
            R = c;
        }
    }
    *Rp = R;
    if (R) return 0;
    if (U->r0 && !baked && psm == 0x14 && at0) {   /* T4 baked at build time (palette RAM plan, t4_plan.py): bound
                                                    * through its CLUT pairing */
        for (uint32_t k = 0; k < U->nr; k++) {
            const pvtx_rec_t *c = &U->r0[k];
            if (c->kind == PVTX_TEX && c->psm == 0x14 && c->twth == twth && (c->flags & PVTX_FL_BAKED)) return -3;
        }
    }
    return -1;
}
static int view_load(view_t *V) {
    upl_t *U = &upl[V->upl];
    const pvtx_rec_t *R = NULL;
    if (!U->done) return -1;
    for (uint32_t k = 0; U->r0 && k < U->nr; k++) if (U->r0[k].kind == PVTX_TEX && (U->r0[k].flags & PVTX_FL_BANDS)) V->band = 1;
    const int rc = view_pick(U, !V->px && !V->py, V->psm, V->tw, V->th, V->baked, V->cbp, V->cpsm, &R);
    if (R) return view_from_rec(V, R);
    if (rc == -3) return -3;
    if (U->r0) TS.miss_view++;
    tex_miss(U, U->r0 ? "view" : "tex", V->psm, V->w, V->h);
    return -1;
}

/* The view with this key of upload ui (live), blk = TBP0 as block offset in it; *gp: when there is none, a view of this texture
 * to be made it: the upload's attached ghost (any CLUT), or its record's view last used with another CLUT upload (the CLUT is
 * uploaded anew and has another seq: one view serves them all, view_get asks view_pick whether the new one is the paired one) */
static view_t *view_find(int ui, uint32_t blk, unsigned psm, unsigned tw, unsigned th, int baked, uint32_t cbp, uint32_t csa, uint32_t cpsm, uint32_t cseq, view_t **gp) {
    for (uint16_t k = upl[ui].vhead; k; k = views[k - 1].unext) {
        view_t *v = &views[k - 1];
        if (v->psm != psm || v->tw != tw || v->th != th || v->baked != baked || v->blk != blk) continue;
        if (v->ghost) { *gp = v; continue; }
        if (baked && (v->cbp != cbp || v->csa != csa || v->cpsm != cpsm || v->cseq != cseq)) { if (v->borrow && !*gp) *gp = v; continue; }
        return v;
    }
    return NULL;
}
/* The index of a new view: nviews++ up to VIEW_MAX, then the lowest free one, else that of the least recently used
 * view whose frame retired (freed here; lowest index among equals); counted. -1: none. */
static int view_valloc(void) {
    int k;
    if (nviews < VIEW_MAX) k = nviews++;
    else if ((k = vfm_first()) < 0) {
        uint32_t r = retired(); view_t *best = NULL;
        for (int i = 0; i < npv; i++) {
            view_t *c = &views[i];
            if (c->ghost || c->upl < 0 || c->pinned || c->last_used > r) continue;   /* not a view, or DT (upl -1) */
            if (!best || c->last_used < best->last_used || (c->last_used == best->last_used && c->vidx < best->vidx)) best = c;
        }
        if (!best) return -1;
        k = best->vidx; view_free(best);
    }
    vfm_put((unsigned)k, 0);
    if (++view_live > view_peak) view_peak = view_live;
    return k;
}
/* view_t4baked: last view_get: NULL because the T4 view is baked (view_load -3): get it with its CLUT */
/* the rest of view_get: anything but a view that is there and drawn before (kept apart: it does not share that path's cache lines) */
static __attribute__((noinline)) view_t *view_get_new(int ui, uint32_t ofs, view_t *v, view_t *g, unsigned psm, unsigned tw, unsigned th, int baked, uint32_t cbp, uint32_t csa, uint32_t cpsm, uint32_t cseq) {
    if (v) {
        if (v->band && (v->state == 1 || v->state == 2)) {   /* its other bands may have gone or come since: ask again */
            const pvtx_rec_t *R;
            view_pick(&upl[ui], !v->px && !v->py, psm, tw, th, baked, cbp, cpsm, &R);
            if (!R) return NULL;
            if (v->state == 2) v->state = 0;                 /* all there now: loaded below */
        }
        if (v->state == 4) { view_t4baked = 1; return NULL; }
        if (v->state == 2) return NULL;
        if (v->state == 3 && v->fail_frame == frame_no) return NULL;     /* VRAM failure: retry next frame */
        if (v->state == 1) { DC_STAT(S.hits++); v->last_used = frame_no; return v; }
    }
    if (g && !v) {   /* a ghost of this texture on its upload, or its view with another CLUT (view_find): the view built
                      * below, if the record selection gives what it holds */
        const upl_t *U = &upl[ui];
        const pvtx_rec_t *R = NULL;
        const int rc = view_pick(U, 1, psm, tw, th, baked, cbp, cpsm, &R);
        if (rc == (g->state == 4 ? -3 : 0) && (rc || (R == &U->r0[U->vk] && U->vram))) {
            if (g->ghost) {
                const int k = view_valloc();
                if (k < 0) { warn_once(13, "view table full"); return NULL; }
                if (k != g->vidx) { ul_unlink(g); g->vidx = (uint16_t)k; ul_link(g); }
                g->ghost = 0;
            }
            g->klo = 0;                                      /* bound to another CLUT: tex_view finds it anew */
            g->cbp = (uint16_t)cbp; g->csa = (uint8_t)csa; g->cpsm = (uint8_t)cpsm; g->cseq = cseq;
            g->last_used = frame_no;
            if (rc) { view_t4baked = 1; return NULL; }
            g->fmt = R->fmt & ~PVTX_FMT_NS; g->alpha = (R->flags & PVTX_FL_KIND) != 0;   /* as loaded (a palette bind rewrites them) */
            TS.tex_hit++;
            return g;
        }
    }
    if (ui < 0) return NULL;
    uint32_t px = 0, py = 0;
    if (ofs) {   /* texture inside a larger upload: page granular offset only */
        unsigned bpp = psm_bpp(upl[ui].psm), pw = bpp == 4 ? 128 : bpp == 8 ? 128 : 64, ph = bpp == 4 ? 128 : bpp == 8 ? 64 : (bpp == 32 ? 32 : 64);
        uint32_t perrow = (upl[ui].rrw + pw - 1) >> (pw == 128 ? 7 : 6);
        if ((ofs & 31) || bpp == 24) { warn_once(11, "TEX0 inside upload at non-page offset unsupported"); return NULL; }
        uint32_t pg = ofs / 32, row = ta_udiv(pg, perrow); px = (pg - row * perrow) * pw; py = row * ph;
    }
    if (!v) {
        const int k = view_valloc();
        if (k < 0) { warn_once(13, "view table full"); return NULL; }
        v = view_palloc();
        ZCLEAR(v);
        v->vidx = (uint16_t)k;
        v->upl = ui; v->px = px; v->py = py; v->psm = psm; v->tw = tw; v->th = th; v->blk = ofs; v->w = 1u << tw; v->h = 1u << th;
        v->baked = baked; v->cbp = cbp; v->csa = csa; v->cpsm = cpsm; v->cseq = cseq;
        view_link(v);
    }
    v->last_used = frame_no;
    int rc = view_load(v);
    if (rc == -3) { v->state = 4; view_t4baked = 1; return NULL; }
    if (rc == -2) { v->state = 3; v->fail_frame = frame_no; return NULL; }
    if (rc) { v->state = 2; return NULL; }
    v->state = 1;
    return v;
}
static __attribute__((noinline)) view_t *view_dt(uint32_t tbp0) {   /* DT binding by block address (any PSM/size): newer than every upload
                                                                     * under it (an upload over its blocks ends it) */
    DT_EACH(i) if (views[i].blk == tbp0) { DC_STAT(S.hits++); return &views[i]; }
    return NULL;
}
static view_t *view_get(uint32_t tbp0, unsigned psm, unsigned tw, unsigned th, int baked, uint32_t cbp, uint32_t csa, uint32_t cpsm, uint32_t cseq) {
    view_t *g = NULL, *v = NULL;
    view_t4baked = 0;
    if (!baked && dt_any() && (v = view_dt(tbp0))) return v;
    int ui = us_base(tbp0); uint32_t ofs = 0;                /* the only live upload holding TBP0 */
    if (ui < 0 && (ui = us_at(tbp0)) >= 0) ofs = tbp0 - ub[ui].b0;
    if (ui >= 0) v = view_find(ui, ofs, psm, tw, th, baked, cbp, csa, cpsm, cseq, &g);
    if (v && v->state == 1 && !v->band) { DC_STAT(S.hits++); v->last_used = frame_no; return v; }
    return view_get_new(ui, ofs, v, g, psm, tw, th, baked, cbp, csa, cpsm, cseq);
}
#ifdef GS_PVR_RUN_CHECK
static void view_chk(const view_t *v, uint32_t tbp0, unsigned psm, unsigned tw, unsigned th, int baked, uint32_t cbp, uint32_t csa, uint32_t cpsm);
static view_t *view_get_chk(uint32_t tbp0, unsigned psm, unsigned tw, unsigned th, int baked, uint32_t cbp, uint32_t csa, uint32_t cpsm, uint32_t cseq) {
    view_t *v = view_get(tbp0, psm, tw, th, baked, cbp, csa, cpsm, cseq);
    view_chk(v, tbp0, psm, tw, th, baked, cbp, csa, cpsm);
    return v;
}
#define view_get view_get_chk
#endif

/* tex_view: the view TEX0 names, with its CLUT (NULL: none, not drawn).
 * A texture of a set (gs_pvr_set.h) is found in one step: the set keeps the place of the view it was last drawn with (rset_t.mv), the view the
 * TEX0 it was found for (klo, khi; CBP as distance from TBP0: a set moves as a whole).  The same answer as tv_find, because
 *  - all uploads of the set are live (nz 0, or its packet put off and nothing over it since: pd_live): the texture's at TBP0, and for a baked view the CLUT's too, a member of the same set (asked when
 *    the view is noted); records, CLUT entries and seq of an upload in a set never change, one that is written over sleeps or ends the set;
 *  - a new set starts with mv 0, one whose uploads get another distance too (rs_move);
 *  - a view freed is cleared, one bound to another CLUT upload loses its key; the view must be the upload's and loaded, its texture address
 *    is read from it as ever;
 *  - no DT binding exists, and views of banded levels are never noted. */
static inline __attribute__((always_inline)) uint32_t tv_khi(const uint32_t lo, const uint32_t hi) { const uint32_t p = lo >> 20 & 0x3F; return p == 0x13 || p == 0x14 ? hi - ((lo & 0x3FFF) << 5) : hi; }
#define TV_KLO(lo) ((lo) >> 14 | 1u << 31)
static __attribute__((noinline)) view_t *tv_find(const uint64_t t0) {
    const unsigned tbp0 = t0 & 0x3FFF, psm = (t0 >> 20) & 0x3F, tw = (t0 >> 26) & 15, th = (t0 >> 30) & 15;
    const unsigned cbp = (t0 >> 37) & 0x3FFF, cpsm = (t0 >> 51) & 15, csa = (t0 >> 56) & 31;
    view_t *V = NULL;
    int ci = -1;
    tv_ci = -1; pd_sync();
    if ((psm == 0x13 || psm == 0x14) && ((t0 >> 55) & 1)) { warn_once(15, "CSM2 CLUT unsupported"); return NULL; }
    if (psm != 0x13) V = view_get(tbp0, psm, tw, th, 0, 0, 0, 0, 0);
    /* T8: colour applied at build time with its paired CLUT, or a PAL8 record ('btn' class leaves: CLUT bound to palette RAM by the caller,
     * 4 banks of 256); T4 baked at build time: paired with its CLUT upload like T8 */
    if (psm == 0x13 || (!V && view_t4baked)) {
        ci = clut_upl(cbp, cpsm);
        V = ci < 0 ? NULL : view_get(tbp0, psm, tw, th, 1, cbp, csa, cpsm, upl[ci].seq);
        DC_STAT(if (V && psm != 0x13) S.t4baked++);
    }
    if (!V) { S.no_tex++; return NULL; }
    if (V->borrow && !V->band && !V->blk && ub[V->upl].set) {
        rset_t *const S1 = &rs[ub[V->upl].set - 1u];
        if (!S1->nz && (ci < 0 || ub[ci].set == ub[V->upl].set)) {
            S1->mv = (uint16_t)(V - views + 1); V->klo = TV_KLO((uint32_t)t0); V->khi = tv_khi((uint32_t)t0, (uint32_t)(t0 >> 32));
        }
    }
    return V;
}
#define HIDE(p) __asm__("" : "+r"(p))   /* p stays in its register: GCC would work out the address again for every field */
static __attribute__((noinline)) uint32_t tv_live(const uint32_t s) { return pd_live(s, rs[s].lo, rs[s].hi); }
/* any: DT bindings are possible (else the caller has asked gs_pvr_hot.odd) */
static inline __attribute__((always_inline)) view_t *tex_view(const uint64_t t0, const int any) {
    const uint32_t lo = (uint32_t)t0, b = lo & 0x3FFF;
    const int i = (int)ubh[DBH(b)].slot - 1;
    if (__builtin_expect(i >= 0, 1) && __builtin_expect(ub[i].b0 == b, 1) && !(any && (dtm_chg | dtm_any))) {
        const uint32_t s1 = ub[i].set, n = pd_n;
        const rset_t *const S1 = &rs[s1 - 1u];
        if (__builtin_expect(s1 != 0, 1) && __builtin_expect(n ? pd[n - 1].s == s1 - 1u || tv_live(s1 - 1u) : !S1->nz, 1)) {      /* sent last: nothing over it */
            view_t *V = &views[(int)S1->mv - 1];
            HIDE(V);
            if (__builtin_expect(S1->mv != 0, 1) && __builtin_expect(V->upl == i && V->klo == TV_KLO(lo) && V->khi == tv_khi(lo, (uint32_t)(t0 >> 32)) && V->state == 1, 1)) {
                DC_STAT(rc_s.tv++; S.hits++; S.t4baked += V->baked && V->psm == 0x14);
                V->last_used = frame_no; if (V->pal) tv_ci = S1->slot[0];
#ifdef GS_PVR_RUN_CHECK
                view_t4baked = 0; pd_sync();
                view_chk(V, b, V->psm, V->tw, V->th, V->baked, (uint32_t)(t0 >> 37) & 0x3FFF, (uint32_t)(t0 >> 56) & 31, (uint32_t)(t0 >> 51) & 15);
#endif
                return V;
            }
        }
    }
    return tv_find(t0);
}

int dc_gs_pvr_bind_dt(uint32_t tbp0, uint32_t blocks, const dc_tex *t) { return dc_gs_pvr_bind_dt_uv(tbp0, blocks, t, 0.0f, 0.0f); }
/* us/vs > 0: the game's texture coordinates are taken as normalized to its TEX0 TW/TH (texel UVs / 2^TW, ST as is)
 * and scaled by us/vs into the DC texture: a picture that fills a different part of the DC texture than of the GS
 * texture (movies: 320x176 of 512x256 on DC for the 512x360 picture of a 512x512 GS texture). */
int dc_gs_pvr_bind_dt_uv(uint32_t tbp0, uint32_t blocks, const dc_tex *t, float us, float vs) {
    VU_SCLOSE();
    dc_gs_pvr_unbind(tbp0);
    view_t *v = NULL;
    int k = vfm_first();
    if (k < 0) { if (nviews >= VIEW_MAX) return -1; k = nviews++; }
    vfm_put((unsigned)k, 0);
    if (++view_live > view_peak) view_peak = view_live;
    v = view_palloc();
    ZCLEAR(v);
    v->vidx = (uint16_t)k;
    v->upl = -1; v->blk = tbp0; v->blocks = blocks ? blocks : 1; v->dt = t; v->w = t->w; v->h = t->h; v->state = 1;
    v->vram = t->vram; v->alpha = ((t->pvr_type >> 27) & 7) != 1;
    if (us > 0.0f && vs > 0.0f) { v->dus = us; v->dvs = vs; }
    view_link(v);
    dirty = 1;
    return 0;
}
void dc_gs_pvr_unbind(uint32_t tbp0) {
    VU_SCLOSE();
    DT_EACH(i) if (views[i].blk == tbp0) { view_live--; view_unindex(&views[i]); vfm_put(views[i].vidx, 1); view_pfree(&views[i]); }
    dirty = 1;
}

/* ---------------- render targets / scenes / segments ---------------- */
typedef struct {
    uint8_t used, screen, psm, sampled;
    uint16_t fbp, fbw, gw, gh;     /* GS FRAME + extent (pixels) */
    uint16_t pw, ph, tw, th;       /* PVR render size, texture allocation (power of two) */
    uint32_t dstates, dsamp;       /* display log: draw states since the last DISPFB write (not counted with DC_NOSTATS), targets sampled (bits) */
    uint64_t dxy, dsc;             /* display log: last XYOFFSET / SCISSOR drawn with */
    float sx, sy;                  /* PVR pixels per GS pixel */
    pvr_ptr_t buf[2];
    int8_t latest, open;           /* buffer with the newest content (-1 none); open scene this frame (-1 none) */
    uint32_t stamp[2];             /* frame stamp of the last frame that rendered into / sampled buf[i] */
    uint32_t nscenes, lastdraw;
    uint8_t flat;                  /* content = one colour (a clear-only scene, not rendered): flat_col */
    uint32_t flat_col;
    uint8_t gcls;                  /* graphics policy class (GC_*, offscreen targets; sticky while the slot lives) */
    uint8_t wide;                  /* screen: the open scene was drawn into with an extent above SCR_NARROW (its capture's width) */
    uint8_t gpend;                 /* draws dropped by the policy: content the game expects, never rendered */
} tgt_t;
/* clear tracking: clr_n = TA entries written by clear pieces (opaque untextured sprites without depth test, full
 * target height, one colour clr_col, left to right without gaps up to cov_x), bg_n = entries before what is drawn: the strip every
 * scene starts with (emit_none), background copy / flat quad, cov_bad = anything else drawn (sprites; other primitives show up as extra entries at the seal) */
typedef struct { int8_t tgt, src, dst; uint8_t self, tr_seen, pt_seen, to_fb, drop, cov_bad, bg_kind, sent; uint16_t reads; int order; uint16_t w; uint32_t clr_n, bg_n, clr_col; float cov_x; uint32_t cr[TA_NLISTS]; uint8_t cm[TA_NLISTS]; float fl[2]; } scn_t;   /* fl: fog_tab; cr, cm: clip_to; sent: at the TA already (streamed); reads: screen capture buffers it samples (bits) */
static tgt_t tg[TGT_MAX];
/* Committed content state per target: where its content lives (latest capture / flat colour) as of the last rendered
 * flip. A skipped game frame (frame skip, src/pvr/dc_gfx_policy.c) builds scenes that are dropped, so the latest /
 * flat / flat_col values its seals and clear-only scenes set describe renders that never happen; skip_flip() puts the
 * committed values back. Real GS memory changes keep both in step: an upload over a target (tgt_invalidate_range) and
 * a slot made anew (tgt_get). */
static struct { int8_t latest; uint8_t flat; uint16_t w; uint32_t flat_col; } tk[TGT_MAX];   /* w: scr_w of latest */
/* tgr0 / tgr1: tgt_range of every used target (unused: empty), for the two range tests each IMAGE upload makes over the
 * table (b190p Dragon Road: 0.47 ms per frame walking the 92-byte entries); recomputed after used / fbp / fbw / psm /
 * gh of a target changed (tgt_get, tgt_geometry, build_full: every store to them sets tgr_chg) */
static uint32_t tgr0[TGT_MAX], tgr1[TGT_MAX];
/* [tgr_lo, tgr_hi): the span of every entry that can pass a range test (tgr1 > 0): an upload range or TBP0 outside it
 * passes none, so the per-target loops are skipped (b196p Dragon Road: two range tests per upload, ~730 uploads a frame,
 * and the TBP0 lookup of every state build; tgt_lookup_tex_any alone 0.66 ms/frame) */
static scn_t scn[SCN_MAX];
static int nscn, seal_ctr, draw_ctr;
static ta_seg_t segs[SEG_MAX];
static uint8_t seg_scn[SEG_MAX];
static int nseg;

static uint32_t pow2_at_least(uint32_t v) { uint32_t p = 8; while (p < v) p <<= 1; return p; }
/* Screen-class targets share the capture buffers scr_buf: a capture is rarely needed past the frame that made it (the
 * displayed scene renders to the framebuffer), and renders are serialized. A scene gets its buffer when it is rendered
 * (scn_dst: sealed, or its list starts to stream): one that nothing still needs. How many that takes follows from the
 * pictures still to be read: the newest of each screen target, and every older one an open scene has sampled (a scene that
 * stays open and samples a target again after each redraw holds them all, up to SCR_N); one or two in every game log. (A
 * buffer per target, by turns, gave the back buffer and the display copy, both open at a flush, the same one: the later
 * capture replaced the earlier, picture squeezed to the back buffer's 512 columns, or black.) A capture is the
 * render area only. A scene whose GS extent is at most 512 PVR pixels wide (the back buffer: FBW 8 under a 640-pixel DISPLAY; tgt_wext):
 * 512x480, 480 KiB, sampled as a plain 512x512 texture. Any other: 640x480, 600 KiB, a 1024x512 stride texture
 * (PVR_TXRFMT_X32_STRIDE). TEXTURE_MODULO is one register for a whole render: 640 / 32 is the only stride in use, so a scene
 * can read captures of both widths. Offscreen targets keep power-of-two buffers.
 * scr_w: width (= pitch) of what buffer k holds, set with the scene that draws it (scn_t.w); scr_a: width it is allocated for. */
#define SCR_STRIDE 640u
#define SCR_NARROW 512u
#define SCR_N (TGT_MAX + 1)
static pvr_ptr_t scr_buf[SCR_N];
static uint32_t scr_stamp[SCR_N];
static uint16_t scr_w[SCR_N], scr_a[SCR_N];
static inline pvr_ptr_t *tgt_bufp(tgt_t *T, int k) { return T->screen ? &scr_buf[k] : &T->buf[k]; }
static inline uint32_t *tgt_stampp(tgt_t *T, int k) { return T->screen ? &scr_stamp[k] : &T->stamp[k]; }
static inline uint32_t scr_bytes(uint32_t w) { return w * 480u * 2u; }   /* 614400 or 491520 */
static inline int tgt_narrow(const tgt_t *T, int k) { return T->screen && scr_w[k] == SCR_NARROW; }
static inline uint32_t tgt_tw(const tgt_t *T, int k) { return tgt_narrow(T, k) ? SCR_NARROW : T->tw; }   /* texture width of buffer k */
static inline uint32_t tgt_txfmt(const tgt_t *T, int k) { return PVR_TXRFMT_RGB565 | PVR_TXRFMT_NONTWIDDLED | (T->screen && !tgt_narrow(T, k) ? PVR_TXRFMT_X32_STRIDE : 0); }
/* width of the target's GS extent in PVR pixels (a screen-class target narrower than the display, e.g. FBW 8 = 512
 * pixels under a 640-pixel DISPLAY, renders 1:1 into the left part of the picture) */
static float tgt_wext(const tgt_t *T) { float w = T->fbw * 64.0f * T->sx; return w < T->pw ? w : T->pw; }

/* The title: its back buffer (FBW 8 under a 640-pixel DISPLAY) is drawn at the display's size, and where the copy to the display is all that is left
 * to draw it goes to the framebuffer itself (copy_gone).  Changes at a flip only, when no such target holds a picture in the other size. */
static int full;
extern uint32_t dc_game_title(void) __attribute__((weak));   /* src/platform/dc_gamecut.c */
static inline int tgt_back(const tgt_t *T) { return T->used && T->screen && T->fbw == 8 && T->fbp != gs.disp_fbp; }
static __attribute__((noinline)) void full_w(tgt_t *T) { if (gs.disp_w == 640 && tgt_back(T)) T->sx = 640.0f / 512.0f; }   /* (apart: tgt_geometry keeps its place in the order list) */
static __attribute__((noinline)) void tgt_resize(tgt_t *T, uint32_t tw, uint32_t th) {   /* size change: buffers re-created, content lost */
    if (!T->screen) for (int i = 0; i < 2; i++) if (T->buf[i]) { vfree(T->buf[i], T->tw * T->th * 2, T->stamp[i]); vram_rtt -= T->tw * T->th * 2; T->buf[i] = NULL; }
    if (T->latest >= 0 && T->tw) warn_once(21, "render target resized: previous content dropped");
    T->latest = -1; T->tw = tw; T->th = th;
}
static void tgt_geometry(tgt_t *T) {
    if (T->screen) {
        float sw = gs.disp_w ? gs.disp_w : T->fbw * 64, sh = gs.disp_h ? gs.disp_h : 448;
        T->sx = 640.0f / sw; T->sy = 480.0f / sh; T->pw = 640; T->ph = 480;
        if (!T->gw) T->gw = (uint16_t)sw;
        if (!T->gh) { T->gh = (uint16_t)sh; tgr_chg = 1; }
        if (__builtin_expect(full, 0)) full_w(T);
        T->wide |= tgt_wext(T) > (float)SCR_NARROW;
    } else {
        T->sx = T->sy = 1.0f;
        T->pw = T->gw > 640 ? 640 : T->gw; T->ph = T->gh > 480 ? 480 : T->gh;
        if (T->gw > 640 || T->gh > 480) warn_once(20, "offscreen target larger than 640x480: clipped");
    }
    fk.geo |= 6;
    uint32_t tw = pow2_at_least(T->pw), th = pow2_at_least(T->ph);
    if (tw != T->tw || th != T->th) tgt_resize(T, tw, th);
}
static int tgt_get(uint32_t fbp, uint32_t fbw, uint32_t psm) {
    int fi = -1;
    for (int i = 0; i < TGT_MAX; i++) {
        if (tg[i].used && tg[i].fbp == fbp) { fi = i; break; }
        if (!tg[i].used && fi < 0) fi = -2 - i;
    }
    if (fi >= 0) {
        tgt_t *T = &tg[fi];
        if (T->fbw != fbw || T->psm != psm) { T->fbw = fbw; T->psm = psm; tgr_chg = 1; if (!T->screen) T->gw = fbw * 64; }
        return fi;
    }
    if (fi == -1) {   /* table full: reuse the target not drawn for the longest time */
        int best = -1;
        for (int i = 0; i < TGT_MAX; i++) if (tg[i].open < 0 && (best < 0 || tg[i].lastdraw < tg[best].lastdraw)) best = i;
        if (best < 0) return -1;
        if (!tg[best].screen) for (int k = 0; k < 2; k++) if (tg[best].buf[k]) { vfree(tg[best].buf[k], tg[best].tw * tg[best].th * 2, tg[best].stamp[k]); vram_rtt -= tg[best].tw * tg[best].th * 2; }
        fi = -2 - best;
    }
    int i = -2 - fi;
    tgt_t *T = &tg[i];
    memset(T, 0, sizeof *T);
    T->used = 1; T->fbp = fbp; T->fbw = fbw; T->psm = psm; T->latest = -1; T->open = -1; tgr_chg = 1;
    tk[i].latest = -1; tk[i].flat = 0;
    T->screen = fbw * 64 >= 512 || fbp == gs.disp_fbp || fbp == gs.last_fbp[0] || fbp == gs.last_fbp[1];
    T->gw = T->screen ? 0 : fbw * 64;
    return i;
}
/* A screen capture buffer that holds no screen target's newest content, with no screen scene open, unused (rendered into,
 * copied from or sampled) for scr_idle_ms goes back to the VRAM heap (the code-page cache grows into it at the same flip,
 * src/mem/dc_cold.c); tgt_buf makes it again when a scene needs it. Needed again within scr_idle_ms of that: the wait doubles, up to 12 s
 * (no ping-pong); needed later: 3 s again. (It doubled at every return, up to 192 s, and never fell: after a few pictures cut in a stage
 * each buffer then stood unused for minutes in the place of nine code slots. Dragon Road, 90 s: 22+45 -> 22+18.)
 * g55 Dragon Road: two background copies at the start of play made the 2nd 1 MiB buffer, then unused but kept - L2
 * code slots 18+32 -> 18+13, 14 disc page-ins/s. */
static uint32_t scr_tail[SCR_N], scr_wide_ms;   /* frame in which the columns from SCR_NARROW on were used last; when a wide capture was made last */
#define SCR_IDLE_MS 3000u
static uint32_t scr_seen[SCR_N], scr_ms[SCR_N], scr_idle_ms = SCR_IDLE_MS, scr_freed, scr_free_ms;   /* scr_free_ms: when the last one went back */
static int scr_held(int k) {   /* screen buffer k holds the newest content of a used screen target, or a screen scene is open */
    for (int i = 0; i < TGT_MAX; i++) if (tg[i].used && tg[i].screen && (tg[i].latest == k || tg[i].open >= 0)) return 1;
    return 0;
}
static void scr_free(int k) { const uint32_t b = scr_bytes(scr_a[k]); vfree(scr_buf[k], b, scr_stamp[k]); vram_rtt -= b; scr_buf[k] = NULL; }
static void scr_idle_free(void) {
    uint32_t now = (uint32_t)timer_ms_gettime64();
    for (int k = 0; k < SCR_N; k++) {
        if (!scr_buf[k]) continue;
        /* a wide buffer that holds narrow captures now (the menus' in a stage): its end goes back, the picture stays where it is */
        if (dc_pvrmem_trim && scr_a[k] > SCR_NARROW && scr_w[k] == SCR_NARROW && scr_tail[k] <= retired() && now - scr_wide_ms >= scr_idle_ms &&
            dc_pvrmem_trim(scr_buf[k], scr_bytes(SCR_NARROW))) {
            vram_rtt -= scr_bytes(scr_a[k]) - scr_bytes(SCR_NARROW); scr_a[k] = SCR_NARROW;
            printf("GS-PVR: screen capture buffer %d now %lu KiB\n", k, (unsigned long)(scr_bytes(SCR_NARROW) >> 10));
        }
        if (!scr_ms[k] || scr_stamp[k] != scr_seen[k]) { scr_seen[k] = scr_stamp[k]; scr_ms[k] = now | 1; continue; }
        if (now - scr_ms[k] < scr_idle_ms) continue;
        if (scr_held(k)) continue;
        scr_free(k);
        printf("GS-PVR: screen capture buffer %d (%lu KiB) back to the VRAM heap after %lu ms unused (%lu given back)\n", k,
               (unsigned long)(scr_bytes(scr_a[k]) >> 10), (unsigned long)(now - scr_ms[k]), (unsigned long)++scr_freed);
        scr_ms[k] = 0; scr_free_ms = now;
    }
}
static int tgt_buf(tgt_t *T, int k, uint32_t w) {   /* w: a screen capture's width */
    pvr_ptr_t *p = tgt_bufp(T, k);
    if (*p) return 1;
    *p = vram_alloc(T->screen ? scr_bytes(w) : T->tw * T->th * 2u, 0);
    if (!*p) { warn_once(22, "PVR VRAM exhausted for render target"); return 0; }
    if (T->screen) scr_a[k] = (uint16_t)w;
    if (T->screen && scr_freed) {
        if ((uint32_t)timer_ms_gettime64() - scr_free_ms >= scr_idle_ms) scr_idle_ms = SCR_IDLE_MS;
        else if (scr_idle_ms < 4 * SCR_IDLE_MS) scr_idle_ms *= 2;
    }
    return 1;
}
static int strm = -1, strm_l = -1;   /* scene whose list strm_l streams to the TA (list_spill), -1 none */
/* The buffer scene si renders into, taken when it is sealed or its list starts to stream: 0 none (VRAM). Offscreen
 * targets: s->dst of their own pair (seg_ensure). Screen targets: a buffer without anything still to be read, that is not
 *  - one an open scene samples or starts from (reads), nor the one an open streamed scene renders into. Sealed
 *    scenes are rendered in the order they were sealed, all before this one: what they read may go;
 *  - the newest content of another target without an open scene (with one, it is in reads, or the scene began with a
 *    clear and nothing needs it). Content neither drawn nor sampled since the last frame goes before VRAM is taken for
 *    one more buffer; the target then has none (it never shows another target's picture).
 * The texture of the current state, whose header is sent again after a flush, is among these: a screen target never samples
 * itself (gfx_class drops that draw), and another target's picture is its newest one until a draw into it, a new state.
 * First the one it goes on from, if nothing else still reads that and it samples it nowhere but in its background copy (self): the
 * PVR writes a tile after shading it and the copy reads each pixel at its own place. A buffer of its own for each such copy took a
 * 2nd and a 3rd 600 KiB from the code slots (0x0C: 43 -> 18 slots for 3 to 13 copies in 120 frames).
 * No VRAM: a buffer in use, not one an open scene still reads or the displayed target's picture (its scene, when
 * nothing is left for it, is sealed after the others: batch_flush). First one the scene samples: its owner's picture
 * is lost, but drawn into this scene already; a console also reads back tiles it has just written where the draw does not
 * fetch each texel at its own pixel (scaled or moved): a wrong picture, so PVR-GUARD "scene samples its own target" counts
 * it (pvr_ta.c). No small way to make that right: it takes a second buffer, which is what is missing (the framebuffers
 * are in the 32-bit area of VRAM, not addressable as a texture). Then any other. Nothing left: 0, the scene is lost (cap_lost): fewer buffers than pictures still to be read. */
static int scn_dst(int si) {
    scn_t *s = &scn[si]; tgt_t *T = &tg[s->tgt];
    tgt_geometry(T);
    int k = s->dst;
    if (T->screen) {
        uint32_t open = 0, need = 0, old = 0;    /* open: never taken */
        for (int j = 0; j < nscn; j++) if (j != si && !scn[j].order) open |= scn[j].reads;
        if (strm >= 0 && tg[scn[strm].tgt].screen) open |= 1u << scn[strm].dst;
        for (int i = 0; i < TGT_MAX; i++) {
            const tgt_t *U = &tg[i];
            if (U == T || !U->used || !U->screen || U->latest < 0 || U->open >= 0) continue;
            if (scr_stamp[U->latest] + 1 < frame_no) old |= 1u << U->latest;
            else if (U->fbp == gs.disp_fbp) open |= 1u << U->latest;
            else need |= 1u << U->latest;
        }
        const uint32_t busy = need | open | s->reads;
        uint32_t w = T->wide ? SCR_STRIDE : SCR_NARROW, small = 0;   /* small: buffers too narrow for it */
        if (T->wide) { scr_wide_ms = (uint32_t)timer_ms_gettime64(); for (int j = 0; j < SCR_N; j++) if (scr_buf[j] && scr_a[j] < w) small |= 1u << j; }
        k = s->src >= 0 && !s->self && scr_buf[s->src] && scr_w[s->src] >= w && !((need | open) >> s->src & 1) ? s->src : -1;
        if (k >= 0) { gs_pvr_stats.cap_own++; w = scr_w[k]; }      /* read and written at one pitch */
        if (k < 0) for (int j = SCR_N - 1; j >= 0; j--) if (!((busy | old | small) >> j & 1) && scr_buf[j]) k = j;
        if (k < 0) for (int j = SCR_N - 1; j >= 0; j--) if (!((busy | small) >> j & 1) && scr_buf[j]) k = j;
        /* too narrow, unused in this frame (no scene waiting to be sent draws into it or reads it): made anew instead of one more */
        if (k < 0) for (int j = SCR_N - 1; j >= 0; j--) if ((small & ~busy) >> j & 1 && scr_stamp[j] != frame_no) k = j;
        if (k >= 0 && small >> k & 1) {
            scr_free(k);
            for (int i = 0; i < TGT_MAX; i++) if (tg[i].screen) { if (tg[i].latest == k) tg[i].latest = -1; if (tk[i].latest == k) tk[i].latest = -1; }
        }
        if (k < 0) for (int j = SCR_N - 1; j >= 0; j--) if (!(busy >> j & 1) && !scr_buf[j]) k = j;
#ifndef DC_NOSTATS
        static int said; int had = 0;
        for (int j = 0; j < SCR_N; j++) had |= scr_buf[j] != NULL;
        if (k >= 0 && !scr_buf[k] && had && said < 8) {
            said++;
            printf("GS-PVR: one more capture buffer (%d, %u wide) for target %x: goes on from %d (sampled too %d), read %x, needed %x, open or shown %x, idle %x, narrow %x, scene %d of %d, streaming %d\n",
                   k, (unsigned)w, (unsigned)T->fbp, s->src, (int)s->self, (unsigned)s->reads, (unsigned)need, (unsigned)open, (unsigned)old, (unsigned)small, si, nscn, strm);
        }
#endif
        if (k >= 0 && !tgt_buf(T, k, w)) k = -1;
        if (k < 0) {
            const uint32_t m[4] = { ~open & s->reads & ~small, ~open & ~small, ~open & s->reads, ~open };
            for (int q = 0; q < 4 && k < 0; q++) for (int j = SCR_N - 1; j >= 0; j--) if ((m[q] >> j & 1) && scr_buf[j]) k = j;
            if (k < 0) return 0;
            gs_pvr_stats.cap_other++;
            if (w > scr_a[k]) w = scr_a[k];                        /* no VRAM for a wide one: without the columns on the right */
        }
        if (w > SCR_NARROW) scr_tail[k] = frame_no;
        else if (scr_w[k] > SCR_NARROW) scr_tail[k] = scr_stamp[k];
        scr_w[k] = s->w = (uint16_t)w;
        for (int i = 0; i < TGT_MAX; i++) if (i != s->tgt && tg[i].screen) {
            if (tg[i].latest == k) tg[i].latest = -1;
            if (tk[i].latest == k) tk[i].latest = -1;
        }
        s->dst = (int8_t)k;
    } else if (!tgt_buf(T, k, 0)) return 0;
    ta_zdrop(*tgt_bufp(T, k));   /* what the kept masks hid there is drawn anew (a scene that goes on has its own already) */
    return 1;
}
static uint32_t scn_w(const scn_t *s) { const tgt_t *T = &tg[s->tgt]; return T->screen ? s->w : T->pw; }          /* render width of a capture, px */
static uint32_t scn_pitch(const scn_t *s) { const tgt_t *T = &tg[s->tgt]; return T->screen ? s->w : T->tw; }
/* GS memory occupied by a target, in 256-byte blocks */
static void tgt_range(const tgt_t *T, uint32_t *b0, uint32_t *b1) {
    const uint32_t h = T->gh ? T->gh : 32;                      /* page rows: 64 (PSMCT16 / 16S) or 32 lines */
    const uint32_t rows = T->psm == 2 || T->psm == 10 ? (h + 63) >> 6 : (h + 31) >> 5;
    *b0 = T->fbp * 32u; *b1 = *b0 + T->fbw * rows * 32u;
}
static __attribute__((noinline)) void tgr_update(void) {
    uint32_t lo = 0xFFFFFFFFu, hi = 0;
    for (int i = 0; i < TGT_MAX; i++) {
        if (tg[i].used) tgt_range(&tg[i], &tgr0[i], &tgr1[i]); else tgr0[i] = tgr1[i] = 0;
        if (tgr1[i]) { if (tgr0[i] < lo) lo = tgr0[i]; if (tgr1[i] > hi) hi = tgr1[i]; }
    }
    tgr_lo = lo; tgr_hi = hi;
    tgr_chg = 0;
}
static void tgt_invalidate_range(uint32_t b0, uint32_t b1) {
    if (__builtin_expect(tgr_chg, 0)) tgr_update();
    if (!(b0 < tgr_hi && tgr_lo < b1)) return;
    for (int i = 0; i < TGT_MAX; i++) {
        if (!(b0 < tgr1[i] && tgr0[i] < b1)) continue;   /* the range test first: same targets pass both */
        tgt_t *T = &tg[i];
        const int live = T->latest >= 0 || T->flat || tk[i].latest >= 0 || tk[i].flat;
        if (!T->used || !(T->gpend || live)) continue;
        T->gpend = 0;
        if (live) { T->latest = -1; T->flat = 0; tk[i].latest = -1; tk[i].flat = 0; }
    }
}
static int tgt_overlaps_range(uint32_t b0, uint32_t b1) {   /* 1: tgt_invalidate_range(b0, b1) would change a target */
    if (__builtin_expect(tgr_chg, 0)) tgr_update();
    if (!(b0 < tgr_hi && tgr_lo < b1)) return 0;
    for (int i = 0; i < TGT_MAX; i++) {
        if (!(b0 < tgr1[i] && tgr0[i] < b1)) continue;
        if (!tg[i].used || (!tg[i].gpend && tg[i].latest < 0 && !tg[i].flat && tk[i].latest < 0 && !tk[i].flat)) continue;
        return 1;
    }
    return 0;
}
/* GS block layouts within a page, inverted: block number -> (row y << 4) | column x. PSMCT32/24 page = 8 x 4 blocks
 * {0,1,4,5,16,17,20,21} {2,3,6,7,18,19,22,23} {8,9,12,13,24,25,28,29} {10,11,14,15,26,27,30,31}; PSMCT16/16S = 4 x 8
 * {0,2,8,10} {1,3,9,11} {4,6,12,14} {5,7,13,15} {16,18,24,26} {17,19,25,27} {20,22,28,30} {21,23,29,31} (rows y) */
static const uint8_t blk32yx[32] = { 0x00,0x01,0x10,0x11,0x02,0x03,0x12,0x13,0x20,0x21,0x30,0x31,0x22,0x23,0x32,0x33,
                                     0x04,0x05,0x14,0x15,0x06,0x07,0x16,0x17,0x24,0x25,0x34,0x35,0x26,0x27,0x36,0x37 };
static const uint8_t blk16yx[32] = { 0x00,0x10,0x01,0x11,0x20,0x30,0x21,0x31,0x02,0x12,0x03,0x13,0x22,0x32,0x23,0x33,
                                     0x40,0x50,0x41,0x51,0x60,0x70,0x61,0x71,0x42,0x52,0x43,0x53,0x62,0x72,0x63,0x73 };
/* Target whose pages contain tbp0 (with valid or pending content); pixel offset of tbp0 in the target. */
static int tgt_lookup_tex_any(uint32_t tbp0, uint32_t *ox, uint32_t *oy, int pend) {
    if (__builtin_expect(tgr_chg, 0)) tgr_update();
    if (tbp0 - tgr_lo >= tgr_hi - tgr_lo) return -1;   /* outside [tgr_lo, tgr_hi) (none: lo > hi, the test fails for all) */
    for (int i = 0; i < TGT_MAX; i++) {
        const uint32_t b0 = tgr0[i];                     /* the cached tgt_range first (unused: empty), as the uploads' tests */
        if (tbp0 < b0 || tbp0 >= tgr1[i]) continue;
        tgt_t *T = &tg[i];
        if (!T->used || (pend ? !T->gpend : (T->latest < 0 && T->open < 0 && !T->flat))) continue;
        uint32_t off = tbp0 - b0, page = off / 32, blk = off % 32;
        int c16 = T->psm == 2 || T->psm == 10;
        uint32_t yx = c16 ? blk16yx[blk] : blk32yx[blk], bx = yx & 15, by = yx >> 4;
        unsigned fbw = T->fbw ? T->fbw : 1;
        *ox = (page % fbw) * 64 + bx * (c16 ? 16 : 8);
        *oy = (page / fbw) * (c16 ? 64 : 32) + by * 8;
        return i;
    }
    return -1;
}
static int tgt_lookup_tex(uint32_t tbp0, uint32_t *ox, uint32_t *oy) { return tgt_lookup_tex_any(tbp0, ox, oy, 0); }

static void strip_end(void); static inline void vq_sync(void);
static void seg_close(void) {
    if (cur_seg < 0) return;
    if (__builtin_expect(dc_tp_n != 0, 0)) { gs_pvr_tp_flush(); strip_end(); vq_sync(); }   /* they belong to this segment */
    for (int l = 0; l < TA_NLISTS; l++) { segs[cur_seg].e[l] = ta_cnt[l]; segs[cur_seg].le[l] = ta_less[l]; }
    cur_seg = cur_scn = cur_sgt = -1;
}
static uint32_t scn_entries(int si) {
    uint32_t n = 0;
    for (int j = 0; j < nseg; j++) if (seg_scn[j] == si) for (int l = 0; l < TA_NLISTS; l++) n += segs[j].e[l] - segs[j].s[l];
    return n;
}
static uint32_t strm_draw;               /* its entries sent that draw something: counted by ta_pack, of unread ones the sample's (ta_opb_draw) */
static uint32_t strm_bytes, strm_vram;   /* streamed scene: TA input bytes sent, parameter bytes the TA stored for them */
static uint32_t strm_ended;       /* strm_done: its lists that take no more entries (bit = list); strm_ended: those of them that have ended at the TA (the others wait in the pool: strm_shut) */
#ifndef DC_NOSTATS
static uint32_t strm_less;               /* this frame: input less stored bytes of its streamed scenes */
static void cut_stat(void) {             /* end of a frame, before ta_frame_end */
    static unsigned p0;
    const uint32_t k = (ta_cur.bytes - strm_less) >> 10;
    if (S.flush_pool != p0 && k > S.cut_kib) S.cut_kib = k;
    p0 = S.flush_pool; strm_less = 0;
}
#endif
static void strm_close(void);
/* retry: no buffer for its capture (scn_dst): the scene stays open and 0 is returned, instead of a lost scene */
static int scene_seal(int si, int to_fb, int retry) {
    scn_t *s = &scn[si]; tgt_t *T = &tg[s->tgt];
    if (cur_scn == si) seg_close();
    s->order = ++seal_ctr;
    T->open = -1;
    if (si == strm) to_fb = 0;   /* rendering into its capture already (dc_gs_pvr_flip presents it) */
    if (to_fb) { s->to_fb = 1; T->latest = -1; T->flat = 0; return 1; }
    if (si != strm && !s->cov_bad && s->clr_n && s->cov_x >= tgt_wext(T) - 0.5f && scn_entries(si) == s->clr_n + s->bg_n) {
        /* clear-only scene (the game clears a target it draws next frame): its content is one colour; not rendered,
         * the next scene of the target starts with a flat quad of that colour instead of a copy of a capture */
        s->drop = 1; T->latest = -1; T->flat = 1; T->flat_col = s->clr_col; S.clear_only++;
        if (s->bg_kind == 1) S.bgcopy--; else if (s->bg_kind == 2) S.flat_bg--;   /* counters: backgrounds rendered */
        return 1;
    }
    if (si != strm && !scn_dst(si)) {
        if (retry) { s->order = 0; T->open = (int8_t)si; return 0; }
        s->drop = 1; gs_pvr_stats.cap_lost++; return 1;
    }
    T->latest = s->dst; T->flat = 0; T->sampled = 0; *tgt_stampp(T, s->dst) = frame_no;
    if (si == strm) strm_close();
    return 1;
}
static void emit_none(scn_t *s);
static void emit_bg(int si);
static void emit_flat(int si, uint32_t argb);
/* User clip of the headers that follow in list l of scene s: in: inside the tiles c[4..7] (x0 y0 x1 y1), else none. The TA applies a
 * change of rectangle or of the header's clip mode one strip early (Dev.Box bug 18, every chip revision): the last strip before it
 * is an invisible one (depth test NEVER) of the old state, in one tile. An unchanged rectangle is not sent again. cm: 0 no strip in the
 * list yet, 1 the last one not clipped, 2 inside; cr: the rectangle sent last (0: none). At most CLIP_ROOM entries. */
#define CLIP_ROOM 5u
static void clip_to(scn_t *s, int l, const uint32_t *c, int in) {
    const uint32_t r = in ? 1u << 31 | c[4] << 15 | c[5] << 10 | c[6] << 5 | c[7] : s->cr[l], m = in ? 2 : 1;
    if (m == s->cm[l] && r == s->cr[l]) return;
    if (s->cm[l]) {
        uint32_t e[32] __attribute__((aligned(32)));
        ta_none(e, l, s->cm[l] == 2 ? s->cr[l] : 0);
        for (int i = 0; i < 4; i++) ta_put32(l, e + 8 * i);
        ta_less[l] += TA_ENTRY_VRAM; DC_STAT(S.clip_n++);
    }
    if (r != s->cr[l]) { ta_put32(l, c); ta_less[l] += TA_ENTRY_VRAM; }
    s->cm[l] = (uint8_t)m; s->cr[l] = r;
}
static void end_clips(const scn_t *s) { for (int l = 0; l < TA_NLISTS; l++) ta_end_clip[l] = s->cm[l] == 2 ? s->cr[l] : 0; ta_fogl[0] = s->fl[0]; ta_fogl[1] = s->fl[1]; }   /* scene s is sent: ta_none, the fog table */
/* The depth masks of the scene before (ta_zkeep), n entries: runs of [clip] header strips. At most 2 n entries: a run has 4 or more. */
static void masks_put(scn_t *s, const uint32_t *e, uint32_t n) {
    const uint32_t *c = e;
    for (; n; n--, e += 8) {
        if (e[0] >> 29 == 1) { c = e; continue; }
        if (e[0] >> 29 == 4) clip_to(s, TA_TR, c, (e[0] >> 16 & 3) == 2);
        ta_put32(TA_TR, e);
    }
}
static void batch_flush(int pool);
static void pool_short(uint32_t need, int all);
static void late_tr(void), late_end(void), strm_flush(void);
static int late_ok(void), rs_late;
static __attribute__((noinline)) void strm_order(void);
/* rs_n: depth steps in the streamed scene (strm_order); rs_z: what they make of the current state's depths: every writer of vertices multiplies by it */
static int pass_next(void);
/* The picture is rendered while the game computes the next one (dc_gs_pvr_chain_end, below strm_close) */
#define CE_WARY 30
#define CE_CALM 300u
int gs_pvr_ce_wary;                      /* pictures for which the first chain's end does not close the scene (one was drawn into after it) */
static uint32_t ce_n;                    /* VIF1 chains since the flip */
static uint32_t ce_calm = CE_CALM;       /* pictures closed by the rule since it was last wrong */
static int ce_tgt = -1;                  /* target whose scene the chain's end closed in this window (-1: none) */
static int ce_disp = -1;                 /* target displayed at the last flip */
static void ce_miss(void);
static int zcarry;   /* a mid-frame flush in this frame: a scene that goes on takes the depth masks along (ta_zkeep) */
/* Pool entries the largest VU1 packet asks for (gs_pvr_vu_begin's room): 341 vertices (VU1 memory: tag + 3 n <= 1024
 * quadwords), a fan, 3 n + 16. Its kernel writes without a NULL test, and begin tests the room before list_ready opens
 * the scene, so what seg_ensure adds to a new scene must leave it: the background copy takes a chunk at most (begin asks
 * for one more when the scene is not open), the depth masks only what is left beyond this. */
#define VU_ROOM_MAX (3u * 341u + 16u)
/* Make sure the current segment records into the open scene of target ti. clear: first primitive overwrites the
 * whole target (no copy of the previous content needed). Returns 0 when nothing can be recorded. */
static int seg_ensure(int ti, int clear) {
    tgt_t *T = &tg[ti];
    if (cur_sgt == ti) return 1;
    if (nseg && T->open >= 0 && seg_scn[nseg - 1] == T->open) {   /* the last segment is this scene's and nothing came behind it (a list was spilled): it goes on. A new one each
                                                                   * time filled the table in boss stages: a cut in every frame for a while, each with the depth lost and a copy */
        const ta_seg_t *const g = &segs[nseg - 1];
        uint32_t x = 0;
        for (int l = 0; l < TA_NLISTS; l++) x |= (g->e[l] ^ ta_cnt[l]) | (g->le[l] ^ ta_less[l]);
        if (!x) { cur_seg = nseg - 1; cur_scn = T->open; cur_sgt = ti; memset(lserial, 0, sizeof lserial); T->lastdraw = ++draw_ctr; return 1; }
    }
    if ((T->open < 0 && nscn >= SCN_MAX) || nseg >= SEG_MAX) batch_flush(0);   /* tables full: submit, go on */
    if (T->open < 0 && nscn && !ta_avail(TA_OP, 10)) {   /* no room for emit_none and a background: a new scene that no draw asked for
                                                        * (list_ready asks for more): the copy to the display, a flat capture */
        int cut = zcarry;
        for (int i = 0; i < nscn; i++) cut |= scn[i].order == 0;   /* another target's scene is open: cut, it takes its masks along */
        batch_flush(1);
        zcarry = cut;                                  /* none (the flip): no masks into the copy, nor into the next frame */
    }
    seg_close();
    int si = T->open, created = 0;
    if (si < 0) {
        if (ti == ce_tgt && !T->sampled) ce_miss();       /* (read since: the copy packet's clear, for the next picture) */
        si = nscn++; created = 1;
        scn_t *s = &scn[si]; memset(s, 0, sizeof *s);
        s->tgt = ti; s->order = 0;
        int prior = T->latest;
        if (prior >= 0 && !clear) { s->src = prior; s->dst = prior ^ 1; }
        else { s->src = -1; s->dst = prior < 0 ? 0 : (T->sampled ? prior ^ 1 : prior); }
        if (T->screen) { s->dst = -1; if (s->src >= 0) s->reads = (uint16_t)(1u << s->src); }   /* dst: scn_dst */
        T->open = si; T->nscenes++; T->wide = tgt_wext(T) > (float)SCR_NARROW;
        /* GS memory under the target is overwritten: textures uploaded there are gone */
        uint32_t b0, b1; tgt_range(T, &b0, &b1);
        pd_sync();
        int no = 0;                                   /* uploads starting in [b0, b1): one us[] run, ascending slot */
        for (int k = us_lt(b0), e = us_lt(b1); k < e; k++) no = us_put(uo, no, us[k]);
        for (int k = 0; k < no; k++) if (ub[uo[k]].set) upl_sleep(uo[k]); else upl_release(uo[k]);
        CM(cm_cut(b0, b1));
    }
    cur_seg = nseg++;
    seg_scn[cur_seg] = (uint8_t)si; cur_scn = si; cur_sgt = ti;
    for (int l = 0; l < TA_NLISTS; l++) { segs[cur_seg].s[l] = segs[cur_seg].e[l] = ta_cnt[l]; segs[cur_seg].ls[l] = segs[cur_seg].le[l] = ta_less[l]; lserial[l] = 0; }
    T->lastdraw = ++draw_ctr;
    if (created) {
        emit_none(&scn[si]);
        if (scn[si].src >= 0) {
            emit_bg(si);
            const uint32_t *e, n = zcarry ? ta_zkeep(*tgt_bufp(T, scn[si].src), &e) : 0;
            if (n && ta_free_chunks() * TA_CHUNK < VU_ROOM_MAX + ((2 * n + TA_CHUNK - 1) & ~(TA_CHUNK - 1))) warn_once(28, "TA pool short: depth masks not kept over a flush");
            else if (n) {
                masks_put(&scn[si], e, n);
                lserial[TA_TR] = 0; scn[si].tr_seen = 1;
            }
        }
        else if (T->flat && !clear) emit_flat(si, T->flat_col);
    }
    return 1;
}

static void hdr_compile(pvr_poly_hdr_t *h, const pvr_poly_cxt_t *cx) { pvr_poly_compile(h, cx); h->cmd |= TA_PCW_STRIP6; }
/* Copy of the target's previous content as the first OP primitive of a scene (ALWAYS, no depth write). */
static void emit_bg(int si) {
    scn_t *s = &scn[si]; tgt_t *T = &tg[s->tgt];
    pvr_ptr_t src = *tgt_bufp(T, s->src);
    if (!src || !ta_avail(TA_OP, 5)) { DC_STAT(ta_guard_bg(src != NULL)); return; }   /* header + 4 vertices, never a partial strip */
    pvr_poly_cxt_t cx; pvr_poly_hdr_t h;
    pvr_poly_cxt_txr(&cx, PVR_LIST_OP_POLY, tgt_txfmt(T, s->src), tgt_tw(T, s->src), T->th, src, PVR_FILTER_NEAREST);
    cx.gen.culling = PVR_CULLING_NONE;
    cx.depth.comparison = PVR_DEPTHCMP_ALWAYS; cx.depth.write = PVR_DEPTHWRITE_DISABLE;
    cx.txr.env = PVR_TXRENV_REPLACE;
    hdr_compile(&h, &cx);
    if (!ta_put32(TA_OP, (const uint32_t *)&h)) return;
    const float w = tgt_narrow(T, s->src) ? (float)SCR_NARROW : (float)T->pw, u1 = w / tgt_tw(T, s->src), v1 = (float)T->ph / T->th;
    float xs[4] = { 0, w, 0, w }, ys[4] = { 0, 0, (float)T->ph, (float)T->ph };
    float us[4] = { 0, u1, 0, u1 }, vs[4] = { 0, 0, v1, v1 };
    for (int i = 0; i < 4; i++) {
        uint32_t d[8];
        d[0] = i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
        memcpy(&d[1], &xs[i], 4); memcpy(&d[2], &ys[i], 4);
        float z = 1.0f; memcpy(&d[3], &z, 4); memcpy(&d[4], &us[i], 4); memcpy(&d[5], &vs[i], 4);
        d[6] = 0xFFFFFFFFu; d[7] = 0;
        ta_put32(TA_OP, d);
    }
    *tgt_stampp(T, s->src) = frame_no;
    lserial[TA_OP] = 0;
    s->bg_n += 5; s->bg_kind = 1; S.bgcopy++;
}
/* The first strip of every pass of every scene: opaque, over all tiles, never passes the depth test. Dev.Box bug 22 (chips 2.2 to 2.42): drawing
 * may hang unless a pre-sorted opaque polygon covers the screen; Sega's register notes ask for one below translucent polygons that are
 * not sorted by the PVR ("Drawing" III). */
static void emit_none(scn_t *s) {        /* every tile of the matrix is drawn, whatever the target's size: all of them */
    pvr_poly_cxt_t cx; pvr_poly_hdr_t h;
    if (!ta_avail(TA_OP, 5)) { DC_STAT(ta_guard_bg(2)); return; }
    pvr_poly_cxt_col(&cx, PVR_LIST_OP_POLY);
    cx.gen.culling = PVR_CULLING_NONE;
    cx.depth.comparison = PVR_DEPTHCMP_NEVER; cx.depth.write = PVR_DEPTHWRITE_DISABLE;
    hdr_compile(&h, &cx);
    ta_put32(TA_OP, (const uint32_t *)&h);
    for (int i = 0; i < 4; i++) {
        uint32_t d[8] = { i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX };
        const float x = i & 1 ? 640.0f : 0, y = i & 2 ? 480.0f : 0, z = 1.0f;
        memcpy(&d[1], &x, 4); memcpy(&d[2], &y, 4); memcpy(&d[3], &z, 4);
        ta_put32(TA_OP, d);
    }
    lserial[TA_OP] = 0; s->cm[TA_OP] = 1; s->bg_n += 5;
}
/* Flat background of a scene that continues a target cleared to one colour (tgt_t.flat): untextured, ALWAYS, no depth
 * write; replaces the copy of a capture (no render of the clear, no texture fetch). */
static void emit_flat(int si, uint32_t argb) {
    scn_t *s = &scn[si]; tgt_t *T = &tg[s->tgt];
    if (!ta_avail(TA_OP, 5)) { DC_STAT(ta_guard_bg(3)); return; }
    tgt_geometry(T);
    pvr_poly_cxt_t cx; pvr_poly_hdr_t h;
    pvr_poly_cxt_col(&cx, PVR_LIST_OP_POLY);
    cx.gen.culling = PVR_CULLING_NONE; cx.gen.shading = PVR_SHADE_FLAT;
    cx.depth.comparison = PVR_DEPTHCMP_ALWAYS; cx.depth.write = PVR_DEPTHWRITE_DISABLE;
    hdr_compile(&h, &cx);
    if (!ta_put32(TA_OP, (const uint32_t *)&h)) return;
    float xs[4] = { 0, (float)T->pw, 0, (float)T->pw }, ys[4] = { 0, 0, (float)T->ph, (float)T->ph }, z = 1.0f;
    for (int i = 0; i < 4; i++) {
        uint32_t d[8] = { i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX, 0, 0, 0, 0, 0, argb, 0 };
        memcpy(&d[1], &xs[i], 4); memcpy(&d[2], &ys[i], 4); memcpy(&d[3], &z, 4);
        ta_put32(TA_OP, d);
    }
    lserial[TA_OP] = 0;
    s->bg_n += 5; s->bg_kind = 2; S.flat_bg++;
}

/* ---------------- GS blend -> PVR ---------------- */
static int map_k(int c1, int cC, int *out) {
    if (!c1 && !cC) { *out = PVR_BLEND_ZERO; return 1; }
    if (c1 == 1 && !cC) { *out = PVR_BLEND_ONE; return 1; }
    if (!c1 && cC == 1) { *out = PVR_BLEND_SRCALPHA; return 1; }
    if (c1 == 1 && cC == -1) { *out = PVR_BLEND_INVSRCALPHA; return 1; }
    return 0;
}
/* al: ALPHA's selectors; C = 3 (reserved on the GS): a factor of exactly 1 (blend_sel) */
static __attribute__((noinline)) void blend_solve(uint64_t al, int *src, int *dst, int *fix) {
    int A = al & 3, B = (al >> 2) & 3, C = (al >> 4) & 3, D = (al >> 6) & 3;
    int s1 = 0, sC = 0, d1 = 0, dC = 0;
    if (A == 0) sC++; else if (A == 1) dC++;
    if (B == 0) sC--; else if (B == 1) dC--;
    if (D == 0) s1++; else if (D == 1) d1++;
    if (C == 3) { s1 += sC; d1 += dC; sC = dC = 0; }
    *fix = C == 2;
    if (!map_k(s1, sC, src) | !map_k(d1, dC, dst)) {
        warn_once(14, "unsupported GS ALPHA combination (subtractive/other): SRCALPHA,INVSRCALPHA used");
        *src = PVR_BLEND_SRCALPHA; *dst = PVR_BLEND_INVSRCALPHA;
    } else if (C == 1) {                                   /* the tile buffer's alpha */
        if (sC) *src = sC > 0 ? PVR_BLEND_DESTALPHA : PVR_BLEND_INVDESTALPHA;
        if (dC) *dst = dC > 0 ? PVR_BLEND_DESTALPHA : PVR_BLEND_INVDESTALPHA;
    }
}
/* ALPHA's selectors with C = 3 for a factor that is 1 whatever is drawn: FIX 0x80, or Ad of a target without alpha (PSMCT24) */
static inline uint32_t blend_sel(const uint64_t al, const uint64_t fr) {
    const uint32_t a = (uint32_t)al & 255, C = a >> 4 & 3;
    return (C == 2 && (uint32_t)(al >> 32 & 255) == 0x80) || (C == 1 && (fr >> 24 & 0x3F) == 1) ? a | 0x30 : a;
}

/* ---------------- depth calibration ---------------- */
static struct { float a, inv_b, b; int ok; float qlo, zlo, qhi, zhi; int n; } zc;
static void fk_z(void); static void fk_build(void);
static void zfit_solve(void) {
    if (zc.qhi - zc.qlo < 0.05f * zc.qhi) return;
    float b = (zc.zhi - zc.zlo) / (zc.qhi - zc.qlo);
    if (!(b > 0.0f)) return;
    zc.b = b; zc.inv_b = 1.0f / b; zc.a = zc.zlo - b * zc.qlo; zc.ok = 1; S.zfit++;
    fk_z();
}
static inline void zfit_sample(float q, float z) {
    if (!(q > 0.0f)) return;
    if (q == 1.0f && zc.ok) { const float zq = (z - zc.a) * zc.inv_b; if (!(zq > 0.99f && zq < 1.01f)) return; }   /* 2D */
    if (!zc.n) { zc.qlo = zc.qhi = q; zc.zlo = zc.zhi = z; zc.n = 1; return; }
    int ch = 0;
    if (q < zc.qlo) { zc.qlo = q; zc.zlo = z; ch = 1; }
    else if (q > zc.qhi) { zc.qhi = q; zc.zhi = z; ch = 1; }
    if (ch) zfit_solve();
}
/* Batched form for the vertex fast path: the extremes of a run of samples, already merged with the current ones.
 * The spread test is monotonic in the extremes, so solving once from the final extremes gives the same fit as
 * per-sample updates (except when the final extremes give b <= 0 but an intermediate pair gave b > 0). */
static void zfit_batch(float qlo, float zlo, float qhi, float zhi) {
    if (!(qlo <= qhi)) return;                                 /* no positive-Q samples */
    int ch = zc.n ? (qlo < zc.qlo || qhi > zc.qhi) : qlo < qhi;
    zc.n = 1; zc.qlo = qlo; zc.zlo = zlo; zc.qhi = qhi; zc.zhi = zhi;
    if (ch) zfit_solve();
}

/* ---------------- state build ----------------
 * Few states come back all the time, with other textures (Dragon Road: 55 % of the builds differ from the one before in the texture alone, most others go back to
 * the one before that: a material's two layers).  kt: what a state without its texture becomes, for an uploaded texture on a screen target; one cache line each.
 * Key  k: bit 3, bits 0-2 the texture's lowest level and alpha; 4-6 a state without depth order, and what the scene held then; 7-17 CLAMP's modes, TEX1's filter,
 *      TFX and TCC, the second context's blend factor; 18-28 PRMODECONT and PRIM.  te: TEST, 19 colour masked, 20 depth masked, 21 target without alpha, 22 clipped.
 *      al, ah: ALPHA, 0 without blending.
 * h0-h2: header words (h2 without the texture's size).  l: 0-1 list, 8 another alpha table than c8lut (fk_alut); 24, 25 counted as pt_op, pt_keep.
 * s: cur's stq .. pt_need.  gs_pvr_hot.kl: the entry cur and fk hold now (NULL: none; the target's constants are new, or a header bit is another). */
#define KST_S 8
typedef struct kst { uint32_t k, te, al, ah, h0, h1, h2, l; uint32_t s[KST_S]; } kst_t;
_Static_assert(offsetof(__typeof__(cur), pt_need) - offsetof(__typeof__(cur), stq) == 4 * (KST_S - 1), "kst_t.s");
#define KT_LG 6     /* (a night stage has some 30 states.  Two places each: with one, in 32, 15 of 61 looks an update at 0x4E made theirs anew) */
/* The last state of each list: its serial, entry and header.  A build that ends in the same again (a material's two layers, one list each; a texture sent anew) takes
 * the serial back where that header is still the list's last one (lserial): it is not sent again.  Not once a list of the scene has ended: the state's depth step is found at its header (strm_order).  e: NULL: none; the clip and the constants change by state_full only. */
static struct { const kst_t *e; uint32_t serial, h[4], rsv[2]; } lh[3] __attribute__((aligned(32)));
static kst_t kt[1u << KT_LG] __attribute__((aligned(128)));       /* (pairs of places: 128 bytes) */
/* ---------------- graphics policy (dc_gfx_policy.h): shadow / post-processing render targets ----------------
 * Offscreen (non screen-class) targets get a class at their first draw that is not a clear (untextured sprite):
 * sampling a render target -> POSTFX (SHADOW when the sampled target is a shadow: blur of a shadow map), untextured
 * geometry -> SHADOW (character silhouette pass), textured -> OTHER (kept). Screen targets: a draw sampling a SHADOW
 * or POSTFX target takes that class; a screen target sampled into ITSELF is POSTFX; a screen target sampled into
 * another screen target is the present copy (always kept). */
enum { GC_NONE = 0, GC_SHADOW, GC_POSTFX, GC_OTHER };
enum { GK_KEEP = 0, GK_DROP_SHADOW, GK_DROP_POSTFX, GK_BLOB };
static int gfx_src;          /* GK_BLOB: target the draw would sample */
static uint32_t gfx_ox, gfx_oy;
static pvr_ptr_t blob_tex;   /* 64x64 ARGB4444 radial blob, black, alpha 15 at the centre -> 0 at radius 1 */
#define BLOB_N 64
static __attribute__((noinline)) int gfx_class(tgt_t *T, int tme, uint64_t t0, unsigned prim_type) {
    int si = -1; uint32_t ox = 0, oy = 0;
    if (tme) { uint32_t tbp0 = t0 & 0x3FFF; si = tgt_lookup_tex(tbp0, &ox, &oy); if (si < 0) si = tgt_lookup_tex_any(tbp0, &ox, &oy, 1); }
    if (!T->screen) {
        if (!T->gcls) {
            if (si >= 0) T->gcls = tg[si].gcls == GC_SHADOW ? GC_SHADOW : GC_POSTFX;
            else if (!tme && prim_type != 6) T->gcls = GC_SHADOW;
            else if (tme) T->gcls = GC_OTHER;   /* (a clear sprite: a later one decides) */
        }
        if (T->gcls == GC_SHADOW) return GK_DROP_SHADOW;
        if (T->gcls == GC_POSTFX) return GK_DROP_POSTFX;
        return GK_KEEP;
    }
    if (si < 0) return GK_KEEP;
    const tgt_t *U = &tg[si];
    if (U->gcls == GC_SHADOW) { gfx_src = si; gfx_ox = ox; gfx_oy = oy; return GK_BLOB; }
    if (U->gcls == GC_POSTFX || (U == T && U->screen)) return GK_DROP_POSTFX;
    return GK_KEEP;
}
dc_gfx_stats_t dc_gfx_stats;
void dc_gfx_report(void) {
#ifndef DC_NOSTATS
    const dc_gfx_stats_t *g = &dc_gfx_stats;
    printf("GFX: GS states: shadow drop %u blob %u, postfx drop %u | "
           "displayer draws %u: particles drawn %u skipped %u, decor skipped %u | character shadow passes skipped %u\n",
           (unsigned)(g->shadow_drop), (unsigned)(g->shadow_blob),
           (unsigned)(g->postfx_drop), (unsigned)(g->disp), (unsigned)(g->part_drawn), (unsigned)(g->part_skip), (unsigned)(g->decor_skip),
           (unsigned)(g->shadow_cut));
    if (dc_gfx_owner_report) dc_gfx_owner_report();
#endif
}
static pvr_ptr_t blob_get(void) {
    if (blob_tex) return blob_tex;
    uint16_t *px = memalign(32, BLOB_N * BLOB_N * 2);   /* once; freed after the upload */
    if (!px) return NULL;
    for (int y = 0; y < BLOB_N; y++) for (int x = 0; x < BLOB_N; x++) {
        float dx = (x + 0.5f) / (BLOB_N / 2) - 1.0f, dy = (y + 0.5f) / (BLOB_N / 2) - 1.0f, r2 = dx * dx + dy * dy;
        float a = r2 >= 1.0f ? 0.0f : (1.0f - r2) * (1.0f - r2);   /* smooth falloff, 0 at the edge */
        px[y * BLOB_N + x] = (uint16_t)((unsigned)(a * 15.0f + 0.5f) << 12);
    }
    blob_tex = vram_alloc(BLOB_N * BLOB_N * 2, 1);
    if (blob_tex) pvr_txr_load(px, blob_tex, BLOB_N * BLOB_N * 2);
    free(px);
    return blob_tex;
}

/* The state the FRAME, ZBUF, SCISSOR and XYOFFSET registers give (target, transform, user clip): kept for a screen target while
 * these registers are the same; ok is cleared by a flip and by a display change (tgt_geometry reads it), always with dirty = D_ALL. */
static struct { uint64_t fr, sc, zb, xy; int ok, none, c; uint32_t chg, same; } geo;   /* none: the scissor holds no pixel; c, chg: context last compared, D_GEO bits since; same: bit c: context c's registers are these, but for ZBUF */
/* 1: the next draw into T comes after translucent ones (2D order promotion): the open scene's, or the depth masks a new scene
 * after a mid-frame flush starts with (seg_ensure): an opaque depth reset in the OP list would come before them */
static int tr_before(tgt_t *T) {
    const uint32_t *e;
    return T->open >= 0 ? scn[T->open].tr_seen : zcarry && T->latest >= 0 && ta_zkeep(*tgt_bufp(T, T->latest), &e);
}
/* blend_solve by the four selectors of ALPHA: src | dst << 3 | fix << 6 | 128 once solved */
static uint8_t bl_t[256];
static inline uint32_t blend_of(uint32_t al) {
    uint32_t b = bl_t[al & 255];
    if (__builtin_expect(!b, 0)) { int s, d, f; blend_solve(al, &s, &d, &f); bl_t[al & 255] = (uint8_t)(b = 128u | (uint32_t)s | (uint32_t)d << 3 | (uint32_t)f << 6); }
    return b;
}
/* pvr_poly_compile's words of a header (tests/pvr/hdr_words.c); words 4-7 are not read by the TA */
typedef struct { uint32_t list, src, dst, zcmp, znowr, fge, clip, tex, fmt, w, h, bilinear, noalpha, uvclamp; const void *ptr; } hdr_in_t;
static inline __attribute__((always_inline)) uint32_t lg8(uint32_t n) { union { float f; uint32_t u; } c; c.f = (float)(int32_t)n; return (c.u >> 23) - 130; }   /* log2(n / 8) */
static inline __attribute__((always_inline)) void hdr_words(uint32_t *h, const hdr_in_t *const i) {
    const uint32_t tr = i->list != TA_OP;
    uint32_t c = PVR_CMD_POLYHDR | TA_PCW_STRIP6 | PVR_TA_CMD_SHADE | (i->list == TA_OP ? PVR_LIST_OP_POLY : i->list == TA_PT ? PVR_LIST_PT_POLY : PVR_LIST_TR_POLY) << 24
                 | (i->clip ? PVR_USERCLIP_INSIDE << 16 : 0) | i->fge << 2;
    uint32_t m1 = i->zcmp << 29 | PVR_CULLING_SMALL << 27 | i->znowr << 26;
    uint32_t m2 = i->src << 29 | i->dst << 26 | (i->fge ? PVR_FOG_VERTEX : PVR_FOG_DISABLE) << 22 | tr << 20, m3 = 0;
    if (i->tex) {
        c |= PVR_TA_CMD_TXRENABLE; m1 |= PVR_TA_PM1_TXRENABLE;
        m2 |= PVR_MIPBIAS_NORMAL << 8 | i->noalpha << 19 | i->uvclamp << 15 | i->bilinear << 13 | (tr ? PVR_TXRENV_MODULATEALPHA : PVR_TXRENV_MODULATE) << 6 | lg8(i->w) << 3 | lg8(i->h);
        m3 = i->fmt | ((uint32_t)(uintptr_t)i->ptr & 0x7FFFFF) >> 3;   /* (8 MiB; PVR_RAM_SIZE is a call) */
    }
    h[0] = c; h[1] = m1; h[2] = m2; h[3] = m3;
}
/* the target and what depends on it; 0: not drawn */
static __attribute__((noinline)) int geo_build(const uint64_t fr, const uint64_t zb, const uint64_t sc, const uint64_t xy) {
    const unsigned fbw = (fr >> 16) & 0x3F, fbp = fr & 0x1FF, fpsm = (fr >> 24) & 0x3F;
    DC_TP_SYNC();                                  /* the kept meshes: what is the same for all of them changes */
    geo.ok = 0; geo.same = 0; gs_pvr_hot.kl = NULL;
    if (!fbw) return 0;
    const int ti = tgt_get(fbp, fbw, fpsm);
    if (ti < 0) { warn_once(25, "render target table full"); return 0; }
    tgt_t *T = &tg[ti];
    float x0 = (float)(sc & 0x7FF), x1 = (float)((sc >> 16) & 0x7FF) + 1, y0 = (float)((sc >> 32) & 0x7FF), y1 = (float)((sc >> 48) & 0x7FF) + 1;
    if (!T->screen) {   /* offscreen extent = largest scissor seen (GS has no explicit target height) */
        uint32_t gw = (uint32_t)x1 > fbw * 64u ? fbw * 64u : (uint32_t)x1, gh = (uint32_t)y1;
        if (gw > T->gw && T->latest < 0 && T->open < 0) T->gw = gw;
        if (gh > T->gh) { T->gh = gh; tgr_chg = 1; }
    }
    tgt_geometry(T);
    if (T->wide && strm >= 0 && T->open == strm && T->screen && scn[strm].w == SCR_NARROW) scene_seal(strm, 0, 0);   /* streams into a narrow capture: goes on in a wide one */
    geo.none = x1 <= x0 || y1 <= y0;
    cur.tgt = ti; T->dxy = xy; T->dsc = sc;
    fk.kx = T->sx / 16.0f; fk.ky = T->sy / 16.0f; fk.geo = 7;
    fk.ofx = (float)(xy & 0xFFFF);
    /* Interlace field offset: the game alternates OFY by 8 (half a GS line: 1824.0 / 1824.5) every frame for the PS2's
     * interlaced output. The PVR shows each frame whole and progressive, so on screen targets that half line is a
     * 0.54-pixel vertical jitter of all geometry and textures at 30 Hz: drop the 1/16 fraction there. */
    fk.ofy = (float)((uint32_t)((xy >> 32) & 0xFFFF) & (T->screen ? ~0xFu : ~0u));
    const unsigned zpsm = (zb >> 24) & 0xF;
    fk.zscale = zpsm == 0 ? 1.0f / 4294967296.0f : zpsm == 1 ? 1.0f / 16777216.0f : 1.0f / 65536.0f;
    fk.zmax = zpsm == 0 ? 0xFFFFFFFFu : zpsm == 1 ? 0xFFFFFFu : 0xFFFFu;
    /* scissor -> PVR user clip (32 px tiles, rounded outward) */
    const float kx = T->sx, ky = T->sy, pw = T->pw, ph = T->ph;
    cur.clip_en = !(x0 <= 0 && y0 <= 0 && x1 * kx >= pw - 1 && y1 * ky >= ph - 1);
    cur.scx0 = x0 * kx; cur.scy0 = y0 * ky; cur.scx1 = x1 * kx; cur.scy1 = y1 * ky;
    if (cur.clip_en) {
        int tx0 = (int)(x0 * kx) / 32, ty0 = (int)(y0 * ky) / 32, tx1 = ((int)(x1 * kx) + 31) / 32 - 1, ty1 = ((int)(y1 * ky) + 31) / 32 - 1;
        if (tx1 > 19) { tx1 = 19; }
        if (ty1 > 14) { ty1 = 14; }
        if (tx1 < tx0) { tx1 = tx0; }
        if (ty1 < ty0) { ty1 = ty0; }
        memset(cur.clip, 0, sizeof cur.clip);
        cur.clip[0] = PVR_CMD_USERCLIP; cur.clip[4] = tx0; cur.clip[5] = ty0; cur.clip[6] = tx1; cur.clip[7] = ty1;
    }
    cur.cr = cur.clip_en ? 1u << 31 | cur.clip[4] << 15 | cur.clip[5] << 10 | cur.clip[6] << 5 | cur.clip[7] : 0;
    cur.gk = (uint32_t)(((uint32_t)(fr >> 32) & 0xFFFFFF) == 0xFFFFFF) << 19 | ((uint32_t)(zb >> 32) & 1) << 20 | (uint32_t)(fpsm == 1) << 21 | (uint32_t)cur.clip_en << 22;
    geo.fr = fr; geo.zb = zb; geo.sc = sc; geo.xy = xy; geo.ok = T->screen != 0;
    return 1;
}
/* a draw that samples a render target si (its latest capture), or with GK_BLOB the shadow blob in a shadow target's place; 0: not drawn */
static __attribute__((noinline)) int tex_target(tgt_t *T, const int gk, const int si, const uint64_t t0, const uint32_t ox, const uint32_t oy, hdr_in_t *H) {
    const unsigned psm = (t0 >> 20) & 0x3F, tw = (t0 >> 26) & 15, th = (t0 >> 30) & 15;
    fk.uf = 1.0f / (16.0f * (1u << tw)); fk.vf = 1.0f / (16.0f * (1u << th));
    if (gk == GK_BLOB) {   /* shadow projection: the blob over the shadow target's extent, same geometry / UVs */
        const tgt_t *U = &tg[gfx_src];
        H->ptr = blob_get();
        if (!H->ptr) return 0;
        H->w = H->h = BLOB_N; H->fmt = PVR_TXRFMT_ARGB4444 | PVR_TXRFMT_NONTWIDDLED;
        float pw = U->pw ? U->pw : 1, ph = U->ph ? U->ph : 1;
        fk.ua = (float)(1u << tw) * U->sx / pw; fk.ub = gfx_ox * U->sx / pw;
        fk.va = (float)(1u << th) * U->sy / ph; fk.vb = gfx_oy * U->sy / ph;
        dc_gfx_stats.shadow_blob++;
        return 1;
    }
    tgt_t *const TT = &tg[si];
    cur.rtt = 1;
    if ((!(psm == 0 || psm == 1) || !(TT->psm == 0 || TT->psm == 1)) && !((psm == 2 || psm == 10) && (TT->psm == 2 || TT->psm == 10))) {
        warn_once(26, "render target sampled with a different PSM (palette/channel tricks) unsupported");
        return 0;
    }
    T->dsamp |= 1u << si;
#ifndef DC_NOSTATS
    if (T->screen && TT->screen && TT != T && TT->open < 0 && !TT->nscenes) uc.dsp_old++;   /* present copy of a picture drawn in an earlier frame */
#endif
    if (TT->open >= 0) scene_seal(TT->open, 0, 0);
    if (TT->latest < 0 && TT->flat) { seg_ensure(si, 0); seg_close(); if (TT->open >= 0) scene_seal(TT->open, 0, 0); }   /* flat: capture it */
    if (strm >= 0 && T->open == strm)   /* the streamed scene samples content not rendered yet: end it first */
        for (int k = 0; k < nscn; k++) if (scn[k].tgt == si && scn[k].order > 0 && !scn[k].sent && !scn[k].drop) { scene_seal(strm, 0, 0); break; }
    if (TT->latest < 0) { warn_once(27, "sampled render target has no content (previous frame / dropped)"); S.no_tex++; return 0; }
    TT->sampled = 1; *tgt_stampp(TT, TT->latest) = frame_no;
    if (TT->screen) cur.reads = 1u << TT->latest;
    H->ptr = *tgt_bufp(TT, TT->latest); H->w = tgt_tw(TT, TT->latest); H->h = TT->th; H->fmt = tgt_txfmt(TT, TT->latest);
    fk.ua = (float)(1u << tw) * TT->sx / H->w; fk.ub = ox * TT->sx / H->w;
    if (full && tgt_back(TT)) fk.ub -= 0.5f * TT->sx / H->w;   /* the game's half texel, for a picture that is stretched: here pixel for pixel */
    fk.va = (float)(1u << th) * TT->sy / TT->th; fk.vb = oy * TT->sy / TT->th;
    return 1;
}
/* alpha test NEVER with AFAIL FB_ONLY 1 / ZB_ONLY 2 / RGB_ONLY 3: the GS writes that part, this backend nothing; each state is reported (the first 8) */
static __attribute__((noinline)) void never_state(const uint32_t te, const uint64_t fr, const uint64_t zb, const uint32_t pa) {
    static struct { uint32_t te; uint64_t fr; } seen[8]; static uint32_t n;
    for (uint32_t i = 0; i < n; i++) if (seen[i].te == te && seen[i].fr == fr) return;
    if (n == 8) return;
    seen[n].te = te; seen[n++].fr = fr;
    printf("GS-PVR: alpha test NEVER with AFAIL %lu not drawn: TEST %05lx FBP %lx PSM %lx FBMSK %08lx ZMSK %lu PRIM %03lx\n", (unsigned long)(te >> 12 & 3), (unsigned long)te,
           (unsigned long)(fr & 0x1FF), (unsigned long)(fr >> 24 & 0x3F), (unsigned long)(fr >> 32), (unsigned long)(zb >> 32 & 1), (unsigned long)(pa & 0x7FF));
}
static inline __attribute__((always_inline)) void cur_new(void) { gs_pvr_hot.kl = NULL; cur.promoted = 0; cur.avmin = 0; cur.pt_need = 0; cur.rtt = 0; cur.reads = 0; }
static void late_off(void);
static __attribute__((noinline)) void state_off(void) { if (__builtin_expect(cur.late, 0)) late_off(); cur.ok = 0; cur_new(); }   /* not drawn */
/* a state not in kt, or none of its kind: V its upload's view (NULL: no texture, a target's, or gk), e: where it goes, with key K (NULL: nowhere) */
static __attribute__((noinline)) void state_make(tgt_t *const T, const view_t *const V, const int gk, const int si, const unsigned tex_lv, kst_t *const e, const uint32_t *const K) {
    const uint32_t pa = (uint32_t)(gs.prmodecont ? gs.prim : gs.prmode);
    const int c = cur.ctx, tme = (pa >> 4) & 1, fge = (pa >> 5) & 1, abe = (pa >> 6) & 1, fst = (pa >> 8) & 1;
    const uint64_t fr = gs.c[c].frame, t0 = gs.c[c].tex0;
    const uint32_t te = (uint32_t)gs.c[c].test, al = (uint32_t)gs.c[c].alpha, ah = (uint32_t)(gs.c[c].alpha >> 32), cl = (uint32_t)gs.c[c].clamp, bil = (uint32_t)gs.c[c].tex1 & 0x20;
    const unsigned atst = (te >> 1) & 7, ate = te & 1, ztst = (te >> 17) & 3, zte = (te >> 16) & 1, tfx = (t0 >> 35) & 3, tcc = (t0 >> 34) & 1;
    const int rgb_masked = ((uint32_t)(fr >> 32) & 0xFFFFFF) == 0xFFFFFF;
    const uint32_t zmsk = (uint32_t)(gs.c[c].zbuf >> 32) & 1;
    hdr_in_t H; int tex_alpha = 0;
    cur_new();
    DC_STAT(const unsigned o0 = S.pt_op, k0 = S.pt_keep);
    cur.ztest = zte && ztst >= 2;
    const uint32_t ord = (uint32_t)(cur.ztest ^ 1) | zmsk;
    cur.textured = 0; cur.stq = 0; cur.decal = 0; fk.ua = fk.va = tme ? 1.0f : 0.0f; fk.ub = fk.vb = 0.0f;
    if (tme) {
        if (!V) {
            uint32_t ox = 0, oy = 0;
            if (gk != GK_BLOB) tgt_lookup_tex((uint32_t)t0 & 0x3FFF, &ox, &oy);
            if (!tex_target(T, gk, si, t0, ox, oy, &H)) { cur.ok = 0; return; }
            tex_alpha = gk == GK_BLOB;
        } else {
            H.ptr = (uint8_t *)V->vram + V->toff; H.w = V->w >> (V->ns & 3); H.h = V->h >> (V->ns >> 2); tex_alpha = V->alpha;
            H.fmt = V->dt ? (PVR_TXRFMT_RGB565 | PVR_TXRFMT_TWIDDLED) : V->pal ? V->fmt : (V->fmt | PVR_TXRFMT_TWIDDLED);
            fk.uf = 1.0f / (16.0f * V->w); fk.vf = 1.0f / (16.0f * V->h);
            if (V->dt && V->dus > 0.0f) {   /* UV-mapped DT binding: TEX0-normalized coordinates -> DC texture */
                fk.uf = 1.0f / (16.0f * (1u << (t0 >> 26 & 15))); fk.vf = 1.0f / (16.0f * (1u << (t0 >> 30 & 15)));
                fk.ua = V->dus; fk.va = V->dvs;
            }
        }
        cur.textured = 1; cur.stq = !fst; cur.decal = (tfx == 1);
        if (tfx >= 2) warn_once(16, "TFX HIGHLIGHT approximated as MODULATE");
    }
    /* blend / list */
    int src = PVR_BLEND_ONE, dst = PVR_BLEND_ZERO, fix = 0, list = TA_OP;
    int pt = 0;
    uint32_t pt_need = 0;
    const int trs = ord && tr_before(T), pts = ord && T->open >= 0 && scn[T->open].pt_seen;
    if (ate && !abe && (atst == 5 || atst == 6 || atst == 7)) {
        pt = 1;
        /* an alpha test that cannot fail draws like no test: OP list (no PT sort / test on the PVR; streamable). GS
         * fragment alpha: textured TCC=1: MODULATE (At * Av) >> 7, DECAL / HIGHLIGHT2 At, HIGHLIGHT At + Av (>= At);
         * else Av. need: lowest passing alpha (GEQUAL aref, GREATER aref + 1, NOTEQUAL: aref + 1 suffices). Texel
         * bound from the record's level / the bound CLUT; vertex bound checked per vertex (vertex_kick, packed_fast,
         * gs_pvr_vu_begin): a vertex below avmin locks the state to PT (pt_lock). */
        uint32_t aref = (te >> 4) & 0xFF, need = atst == 5 ? aref : aref + 1, vmin = 256;
        uint32_t tmin = tex_lv == 2 ? 0x80 : tex_lv;
        if (!need) vmin = 0;
        else if (cur.rtt) vmin = 256;                              /* render target: alpha unknown */
        else if (cur.textured && tcc) {
            if (tfx == 0) { if (tmin) vmin = ta_udiv(need * 128 + tmin - 1, tmin); }
            else if (tmin >= need) vmin = 0;
        } else vmin = need;
        if (vmin <= 255 && !pt_lock) { pt = 0; cur.avmin = vmin; DC_STAT(S.pt_op++); } else { DC_STAT(S.pt_keep++); pt_need = need; }
    }
    else if (ate && atst >= 2 && atst <= 4) warn_once(17, "alpha test LESS/LEQUAL/EQUAL ignored");
    if (rgb_masked) { list = TA_TR; src = PVR_BLEND_ZERO; dst = PVR_BLEND_ONE; }
    else if (abe) {
        const uint32_t b = blend_of(blend_sel(gs.c[c].alpha, fr));
        src = b & 7; dst = b >> 3 & 7; fix = b >> 6 & 1;
        list = TA_TR;
        if (src == PVR_BLEND_ONE && dst == PVR_BLEND_ZERO) {
            /* FIX 0x80 is a two-layer material's first layer.  If the second one (context 2, its registers are written before both) blends by Ad: in its
             * place in the translucent list and with its own alpha, which stays in the tile buffer, whatever was drawn there before */
            if ((al >> 4 & 3) != 2 || c || gs.prmodecont || ((uint32_t)gs.c[1].alpha >> 4 & 3) != 1) list = pt ? TA_PT : TA_OP;
        }
    }
    else if (pt) list = TA_PT;
    if (gk == GK_BLOB) { list = TA_TR; src = PVR_BLEND_SRCALPHA; dst = PVR_BLEND_INVSRCALPHA; fix = 1; }
    /* order preservation for primitives that cannot occlude through depth (2D layering; depth-tested UI / overlays
     * without depth write): after a TR primitive of the scene the GS draws them over it, the PVR's OP / PT lists
     * would draw them under it (TR renders last) */
    cur.force_a = 0;
    if (list != TA_TR) {
        if (trs) {
            if (list == TA_PT) { src = PVR_BLEND_SRCALPHA; dst = PVR_BLEND_INVSRCALPHA; }
            else { src = PVR_BLEND_ONE; dst = PVR_BLEND_ZERO; }
            cur.promoted = list == TA_OP ? 2 : 1; list = TA_TR;
        } else if (list == TA_OP && pts) { list = TA_PT; cur.force_a = 1; cur.promoted = 1; }
    }
    /* PT: always SRCALPHA / INVSRCALPHA (KOS's pair for this list, reported as the only valid one). With ONE / ZERO, as here
     * before, a console showed the failing texels black (photos of 2026-12-22: trees in black boxes; inferred, console check
     * pending). Flycast discards those texels whatever the pair, so its picture is the same either way. */
    if (list == TA_PT) { src = PVR_BLEND_SRCALPHA; dst = PVR_BLEND_INVSRCALPHA; }
    cur.list = list; cur.use_fix = fix && list == TA_TR;
    cur.pt_need = list == TA_PT && !cur.force_a ? pt_need : 0; cur.fixalpha = gk == GK_BLOB ? DC_GFX_BLOB_ALPHA : ah & 0xFF;
    if (gk == GK_BLOB) cur.decal = 0;   /* black texels x vertex colour; alpha = blob x blob_alpha */
    cur.fge = fge;
    /* header */
    H.list = (uint32_t)list; H.src = (uint32_t)src; H.dst = (uint32_t)dst; H.fge = (uint32_t)fge; H.clip = (uint32_t)cur.clip_en; H.tex = (uint32_t)cur.textured;
    H.zcmp = !zte || ztst == 1 ? PVR_DEPTHCMP_ALWAYS : ztst == 2 ? PVR_DEPTHCMP_GEQUAL : ztst == 3 ? PVR_DEPTHCMP_GREATER : PVR_DEPTHCMP_NEVER;
    H.znowr = zmsk | (uint32_t)!zte;                                   /* GS: no Z write with ZTE 0 */
    if (cur.textured) {
        const uint32_t wu = cl & 3, wv = cl >> 2 & 3;
        H.bilinear = bil >> 5;
        H.noalpha = !tcc || !tex_alpha || cur.use_fix || list == TA_OP || cur.force_a;
        H.uvclamp = (uint32_t)(wu == 1 || wu == 2) << 1 | (uint32_t)(wv == 1 || wv == 2);   /* PVR_UVCLAMP_U 2, _V 1 */
        if (cur.reads && H.w == SCR_NARROW) H.uvclamp |= 2;            /* a narrow capture ends at u = 1: the filter must not reach column 0 */
    }
    if (gk == GK_BLOB) { H.noalpha = 0; H.uvclamp = PVR_UVCLAMP_UV; H.znowr = 1; }
    hdr_words((uint32_t *)&cur.hdr, &H);
    if (cur.textured && V && V->dt) fDtSetTAParameters(&cur.hdr, (const fDtHeader *)V->dt->hdr_copy, V->vram);
    DC_STAT(if (cur.promoted) S.promoted++);
    fk_build();
    if (e) {
        const uint32_t *const h = (const uint32_t *)&cur.hdr;
        lh[0].e = lh[1].e = lh[2].e = NULL;
        e->k = K[0]; e->te = K[1]; e->al = K[2]; e->ah = K[3]; e->h0 = h[0]; e->h1 = h[1]; e->h2 = h[2] & ~63u;
        e->l = (uint32_t)cur.list | (uint32_t)((cur.pt_need | (uint32_t)cur.use_fix | (uint32_t)cur.force_a | (uint32_t)cur.decal) != 0) << 8;
        memcpy(e->s, &cur.stq, sizeof e->s);
        DC_STAT(e->l |= (uint32_t)(S.pt_op != o0) << 24 | (uint32_t)(S.pt_keep != k0) << 25);
        gs_pvr_hot.kl = e;
    }
}
/* what of a header and of the texture coordinates' scale is the texture's; the state's words from e */
static inline __attribute__((always_inline)) void state_words(const kst_t *const e, const view_t *const V) {
    uint32_t *const h = (uint32_t *)&cur.hdr;
    union { uint32_t u; float f; } w, v;
    h[1] = e->h1;
    h[2] = e->h2 | V->sz;
    h[3] = V->fmt | (V->pal ? 0 : PVR_TXRFMT_TWIDDLED) | ((uint32_t)(uintptr_t)((uint8_t *)V->vram + V->toff) & 0x7FFFFF) >> 3;
    w.u = 0x3D800000u - ((uint32_t)V->tw << 23); v.u = 0x3D800000u - ((uint32_t)V->th << 23); fk.uf = w.f; fk.vf = v.f;      /* 1 / (16 << TW), 1 / (16 << TH) */
    DC_STAT(rc_s.kt++; S.pt_op += e->l >> 24 & 1; S.pt_keep += e->l >> 25 & 1; S.promoted += cur.promoted != 0);
}
/* the palette of t0 bound: view_t.kb of V with it, the level: 0 unknown / some 0, 1 >= 1, 2 >= 0x80.  -1: not drawn */
static __attribute__((noinline)) int view_pal(view_t *const V, const uint64_t t0) {
    const unsigned ncol = V->pal == 8 ? 256 : 16;
    const int unit = pal_bind((t0 >> 37) & 0x3FFF, (t0 >> 56) & 31, (t0 >> 51) & 15, ncol);
    if (unit < 0) { if (unit != -2) S.no_tex++; return -1; }   /* -1: palette RAM full (counted: pal_full) */
    V->alpha = 1;
    V->fmt = (V->pal == 8 ? PVR_TXRFMT_PAL8BPP | PVR_TXRFMT_8BPP_PAL(unit / 16) : PVR_TXRFMT_PAL4BPP | PVR_TXRFMT_4BPP_PAL(unit));
    if (V->pal == 4 && V->amask)   /* bound entries' converted alpha (CT16: bit 15 -> 255 / 0) */
        return !(V->amask & ~pb[unit].ge80) ? 14 : !(V->amask & ~pb[unit].ge1) ? 13 : 12;
    return 12;
}
/* texture t0's view with its palette bound, *kb: its view_t.kb.  NULL: not drawn */
static inline __attribute__((always_inline)) view_t *state_view(const uint64_t t0, uint32_t *const kb, const int any) {
    view_t *const V = tex_view(t0, any);
    if (__builtin_expect(!V, 0)) return NULL;
    int a = V->kb;
    if (__builtin_expect(V->pal != 0, 0)) { a = view_pal(V, t0); if (a < 0) return NULL; }
    *kb = (uint32_t)a;
    return V;
}
/* a state without depth order (no depth test, or ZBUF.ZMSK: no depth write), which cannot occlude through depth: only the GS submission order places it against
 * earlier primitives; what the scene held then, key bits 4-6 */
static __attribute__((noinline)) uint32_t ord_bits(void) { tgt_t *const T = &tg[cur.tgt]; return 1u << 4 | (uint32_t)(tr_before(T) != 0) << 5 | (uint32_t)(T->open >= 0 && scn[T->open].pt_seen) << 6; }
static uint8_t c8lut[256];
/* cur and fk held another kind of state than kt's */
static __attribute__((noinline)) void state_first(void) {
    cur.textured = 1; cur.rtt = 0; cur.reads = 0;
    fk.ua = fk.va = 1.0f; fk.ub = fk.vb = 0.0f; fk.c8 = c8lut;
    fk_z();
}
static __attribute__((noinline)) void fk_alut(void);
static inline __attribute__((always_inline)) void state_again(const kst_t *const e) {   /* the state is that of the last header in its list */
    const __typeof__(lh[0]) *const L = &lh[cur.list];
    const uint32_t *const h = (const uint32_t *)&cur.hdr;
    if (L->e == e && !((L->serial ^ lserial[cur.list]) << 2) /* (TAB_SER, UV_SER: whoever opens asks) */ && !(strm_done | rs_n) && !((L->h[2] ^ h[2]) | (L->h[3] ^ h[3]) | (L->h[0] ^ h[0]) | (L->h[1] ^ h[1]))) { cur.serial = L->serial; DC_STAT(S.again++); }
}
/* The state of an uploaded texture V (kb: its view_t.kb) on a screen target, no alpha lock: from kt, or made.
 * CT16 texels / CLUTs: level of the converted alpha (bit 15 -> 255, else 0; TEXA is not applied by this
 * backend), i.e. what the PVR draws and PT-tests: the promotion keeps the PT output exactly. */
static __attribute__((noinline)) void state_key(const view_t *const V, const uint32_t kb) {
    if (__builtin_expect(cur.late, 0)) late_off();
    const int c = cur.ctx;
    const uint32_t cont = (uint32_t)gs.prmodecont, pa = (uint32_t)(cont ? gs.prim : gs.prmode);      /* PRMODECONT: 0 or 1 (gs_write) */
    const __typeof__(gs.c[0]) *g = &gs.c[c]; HIDE(g);
    const uint32_t t2 = ((uint32_t)g->test & 0x7FFFF) | cur.gk, ah = (uint32_t)(g->alpha >> 32);
    uint32_t a0 = 0, a1 = 0, k = kb | (((uint32_t)g->clamp & 15) | ((uint32_t)g->tex1 & 0x20) | ((uint32_t)(g->tex0 >> 32) & 0x1C) << 4) << 7 | ((pa & 0x7F8) | cont) << 18;
    if (pa & 0x40) { k |= ((uint32_t)gs.c[1].alpha & 0x30) << 12; a0 = (uint32_t)g->alpha; a1 = ah; }
    if (__builtin_expect((t2 & (5u << 16 | 1u << 20)) != 5u << 16, 0)) k |= ord_bits();      /* no depth test (ZTE, ZTST 2, 3), or no depth write */
    kst_t *e = &kt[((k ^ t2 << 3 ^ a0 << 11 ^ a1) * 0x9E3779B1u) >> (32 - KT_LG)];
#define KT_NOT(e) (((e)->k ^ k) | ((e)->te ^ t2) | ((e)->al ^ a0) | ((e)->ah ^ a1))
    HIDE(e);
    if (__builtin_expect(KT_NOT(e), 0) && (e = (kst_t *)((uintptr_t)e ^ sizeof *e), KT_NOT(e))) {
        if (e == gs_pvr_hot.kl) e = (kst_t *)((uintptr_t)e ^ sizeof *e);        /* the state before stays: most go back to it */
        const uint32_t K[4] = { k, t2, a0, a1 };
        state_make(&tg[cur.tgt], V, GK_KEEP, -1, kb & 3, e, K);
        return;
    }
    cur.fixalpha = ah & 0xFF;
    const kst_t *const was = gs_pvr_hot.kl;
    if (e != was) {
        if (__builtin_expect(!was, 0)) state_first();
        gs_pvr_hot.kl = e;
        const uint32_t *f = e->s; uint32_t *d = (uint32_t *)&cur.stq; int n = KST_S;
        do { *d++ = *f++; __asm__ volatile(""); } while (--n);     /* (no memcpy call) */
        const uint32_t fge = pa >> 5 & 1;
        cur.fge = (int)fge; cur.list = (int)(e->l & 3);
        *(uint32_t *)&cur.hdr = e->h0;
        fk.fogmask = (0u - fge) << 24; fk.rgbor = (0u - (uint32_t)cur.decal) >> 8; fk.mode = (uint32_t)cur.stq << cur.ztest; fk.alut = c8lut;
        if (__builtin_expect(e->l >> 8 & 1, 0)) fk_alut();
    }
    state_words(e, V);
    state_again(e);
}
/* another material on the same target (D_LOOK): the same context, textured; neither test NEVER; colour is written (else ZTE decides whether anything is) */
static __attribute__((noinline)) int look_ok(const int c) {
    const uint32_t pa = (uint32_t)((uint32_t)gs.prmodecont ? gs.prim : gs.prmode), te = (uint32_t)gs.c[c].test;
    return !((((pa >> 4) & 0x21) != (1u | (uint32_t)c << 5)) | ((te & 15) == 1) | ((te & 0x70000) == 0x10000) | (cur.gk >> 19 & 1));
}
/* ZBUF of the current target is zb, all of the target's else as it was.  Another ZMSK alone (materials without depth write, every other mesh in places) is a bit of
 * the table's key (gk), nothing of the target nor of what the kept meshes have in common; 0: another depth buffer or format (geo_build) */
static inline __attribute__((always_inline)) int geo_zmsk(const uint64_t zb) {
    const uint32_t x = (uint32_t)(geo.zb >> 32) ^ (uint32_t)(zb >> 32);
    if (((uint32_t)geo.zb ^ (uint32_t)zb) | (x & ~1u)) return 0;
    geo.zb = zb; cur.gk ^= x << 20;
    return 1;
}
/* everything looked at; ch: dirty */
static __attribute__((noinline)) void state_full(const uint32_t ch) {
    if (__builtin_expect(cur.late, 0)) late_off();
    const uint32_t pa = (uint32_t)(gs.prmodecont ? gs.prim : gs.prmode);
    /* with PRMODECONT 0 the attributes are PRMODE's, CTXT among them: a two-layer material's second layer (NN 0x800) has registers of its own */
    const int c = cur.ctx = (pa >> 9) & 1, tme = (pa >> 4) & 1;
    const uint64_t fr = gs.c[c].frame, zb = gs.c[c].zbuf, t0 = gs.c[c].tex0;
    const uint32_t te = (uint32_t)gs.c[c].test;
    geo.chg |= ch & D_GEO;
    lh[0].e = lh[1].e = lh[2].e = NULL;
    cur.ok = 1; cur.late = 0;
    unsigned atst = (te >> 1) & 7, ate = te & 1, ztst = (te >> 17) & 3, zte = (te >> 16) & 1;
    if (ate && atst == 0) {                      /* alpha test NEVER: with AFAIL KEEP nothing is written; the others still write colour or depth */
        if ((te >> 12) & 3) never_state(te, fr, zb, pa);
        state_off(); return;
    }
    if (__builtin_expect(!geo.ok | (geo.chg != 0) | (c ^ geo.c), 0)) {
        if ((!geo.ok || (geo.fr ^ fr) | (geo.sc ^ gs.c[c].scissor) | (geo.xy ^ gs.c[c].xyoff) || !geo_zmsk(zb)) && !geo_build(fr, zb, gs.c[c].scissor, gs.c[c].xyoff)) { state_off(); return; }
        if (geo.chg & ~D_ZB) geo.same = 0;
        geo.same |= 1u << c; geo.chg = 0; geo.c = c;
    }
    const int ti = cur.tgt;
    tgt_t *const T = &tg[ti];
    /* a texture outside every target's pages on a screen target: an upload, whatever the policy (tgt_lookup_tex_any's first test) */
    const int plain = T->screen && (!tme || (!tgr_chg && ((uint32_t)t0 & 0x3FFF) - tgr_lo >= tgr_hi - tgr_lo));
    int gk = GK_KEEP;
    if (!plain) gk = gfx_class(T, tme, t0, (unsigned)(gs.prim & 7));
    if (gk == GK_DROP_SHADOW || gk == GK_DROP_POSTFX) {   /* graphics policy: not drawn (dc_gfx_policy.h) */
        if (!T->screen) T->gpend = 1;
        if (gk == GK_DROP_SHADOW) dc_gfx_stats.shadow_drop++; else dc_gfx_stats.postfx_drop++;
        state_off(); return;
    }
    const int rgb_masked = ((uint32_t)(fr >> 32) & 0xFFFFFF) == 0xFFFFFF;
    const uint32_t zmsk = (uint32_t)(zb >> 32) & 1;
    /* no pixel can be written: depth test NEVER, colour and depth both masked, empty scissor.  Not drawn, as alpha test NEVER above: the VU1 paths ask before they compute
     * a packet (gs_pvr_vu_off, gs_pvr_vu_state), and no scene, header, texture or list order comes from it */
    if (__builtin_expect((gk == GK_KEEP) & ((int)(zte & (ztst == 0)) | (rgb_masked & (int)(zmsk | !zte)) | geo.none), 0)) { state_off(); return; }
    DC_STAT(T->dstates++);
    /* texture */
    view_t *V = NULL; uint32_t kb = 0, ox, oy;
    const int si = plain || !tme || gk == GK_BLOB ? -1 : tgt_lookup_tex((uint32_t)t0 & 0x3FFF, &ox, &oy), rt = si >= 0 || gk == GK_BLOB;
    if (tme && __builtin_expect(!rt, 1)) {
        V = state_view(t0, &kb, 1);
        if (!V) { state_off(); return; }
        if (__builtin_expect(plain && !pt_lock && !V->dt, 1)) { state_key(V, kb); return; }
    }
    state_make(T, V, gk, si, kb & 3, NULL, NULL);
}
/* Every second build has another texture and nothing else (dirty): the state cur holds, entry kl, stays if the new one's alpha, its TFX and TCC, wrap modes and filter
 * (the LOD words of TEX1 and the clamp rectangles differ from one material to the next, nobody asks for them) and the order bits are the same.  kl stands for a drawn state of an uploaded texture on a screen target, not locked (one that late_tr moved to another list comes back first: late_off).
 * Another material (D_LOOK) on the same target goes to the table at once: of state_full's tests only those on these registers are left (look_ok).  The other context too
 * (the second layer of a two-layer material, NN 0x800), if its FRAME, SCISSOR and XYOFFSET were found to be the target's since one of them was written (geo.same).
 * A state that late_tr has moved to the translucent list stays there while only the texture changes (every draw behind the list's end asked for both moves); state_off, state_key and
 * state_full put it back first. */
static void build_state(void) {
    const uint32_t ch = dirty;
    const kst_t *const e = gs_pvr_hot.kl;
    if (e && !cur.late) {                                   /* (serial 0 is no state's: gs_pvr_vu_run_open's culling) */
        __typeof__(lh[0]) *const L = &lh[cur.list];
        const uint32_t *const h = (const uint32_t *)&cur.hdr, h0 = h[0], h1 = h[1], h2 = h[2], h3 = h[3];
        L->e = e; L->serial = cur.serial; L->h[0] = h0; L->h[1] = h1; L->h[2] = h2; L->h[3] = h3;
    }
    dirty = 0; cur.serial = ++serial_ctr;
    if (__builtin_expect(cur.late, 0) && (ch & (D_LOOK | D_ZB))) late_off();
    if (__builtin_expect(!e, 0) || __builtin_expect((ch & ~(D_TEX | D_WRAP | D_LOOK | D_ZB)) | gs_pvr_hot.odd, 0)) goto full;
    int c = cur.ctx;
    uint32_t zb = ch & D_ZB;
    if (ch & D_LOOK) {
        const int o = (int)((uint32_t)(gs.prmodecont ? gs.prim : gs.prmode) >> 9 & 1);
        if (o != c) {
            if (!((geo.ok != 0) & ((geo.chg & ~D_ZB) == 0) & (geo.same >> o))) goto full;
            lh[0].e = lh[1].e = lh[2].e = NULL;                   /* (as state_full: each layer writes its header again) */
            cur.ctx = c = o; zb |= 1;                             /* (geo.c: behind its ZBUF; state_full compares until then) */
        }
    }
    const uint64_t t0 = gs.c[c].tex0;
    if (__builtin_expect(((uint32_t)t0 & 0x3FFF) - tgr_lo < tgr_hi - tgr_lo, 0)) goto full;           /* (plain) */
    if (ch & (D_LOOK | D_ZB)) {
        if (!look_ok(c)) goto full;
        if (zb) { geo.chg |= ch & D_ZB; if (!geo_zmsk(gs.c[c].zbuf)) goto full; geo.c = c; }
    }
    uint32_t kb;
    view_t *const V = state_view(t0, &kb, 0);                     /* (no DT view: odd) */
    DC_STAT(tg[cur.tgt].dstates++);
    if (__builtin_expect(!V, 0)) { state_off(); return; }
    if (ch & (D_LOOK | D_ZB)) { state_key(V, kb); return; }
    const uint32_t k = e->k;
    if (__builtin_expect((k ^ (kb | (((uint32_t)gs.c[c].clamp & 15) | ((uint32_t)gs.c[c].tex1 & 0x20) | ((uint32_t)(t0 >> 32) & 0x1C) << 4) << 7)) & (0xF | 0x1EFu << 7), 0) || (__builtin_expect(k & 1u << 4, 0) && (k ^ ord_bits()) & 0x70)) { state_key(V, kb); return; }
    state_words(e, V);
    state_again(e);
    return;
full:
    state_full(ch);
}

/* ---------------- vertex conversion / strip emission ---------------- */
static inline uint32_t c8(uint32_t v) { v <<= 1; return v > 255 ? 255 : v; }
static inline float recip_q(float q);
static void conv_vertex(pv_t *o, uint32_t X, uint32_t Y, uint32_t Z, uint32_t F) {
    o->x = ((float)(int32_t)X - fk.ofx) * fk.kx;
    o->y = ((float)(int32_t)Y - fk.ofy) * fk.ky;
    o->u = o->v = 0;
    uint32_t r = c8(gs.r), g = c8(gs.g), b = c8(gs.b), a = fk.alut[gs.a & 255];   /* fk_build's alpha table (PT: alut_p) */
    if (cur.use_fix) a = c8(cur.fixalpha);
    if (cur.force_a) a = 255;
    /* zf: the vertex Z (fit samples), zd: the Z the GS stores and tests (clamped to the Z format); same as the fast
     * path (no unsigned convert on SH-4) */
    const uint32_t Zd = Z > fk.zmax ? fk.zmax : Z;
    float zf = (float)(int32_t)(Z >> 1) * 2.0f, zd = (float)(int32_t)(Zd >> 1) * 2.0f;
    if (cur.textured && cur.stq) {
        float q = gs.q, rq = recip_q(q);
        o->u = fk.ua * (gs.s * rq) + fk.ub; o->v = fk.va * (gs.t * rq) + fk.vb;
        float z = q;
        if (q == 1.0f && zc.ok) { const float zq = (zd - zc.a) * zc.inv_b; if (!(zq > 0.99f && zq < 1.01f)) z = zq; }   /* 2D */
        if (cur.ztest) zfit_sample(q, zf);
        o->z = z > ZMIN ? z : ZMIN;
    } else {
        if (cur.textured) { o->u = fk.ua * ((float)gs.u * fk.uf) + fk.ub; o->v = fk.va * ((float)gs.v * fk.vf) + fk.vb; }
        float z = zc.ok ? (zd - zc.a) * zc.inv_b : 1e-6f + zd * fk.zscale;
        o->z = z > ZMIN ? z : ZMIN;
    }
    if (cur.textured && cur.decal) { r = g = b = 255; if (((gs.c[cur.ctx].tex0 >> 34) & 1)) a = 255; }
    o->argb = (a << 24) | (r << 16) | (g << 8) | b;
    o->oargb = cur.fge ? ((255u - (F & 255)) << 24) : 0;
}

/* Vertices go straight into the arena; the last vertex of a strip gets its end-of-strip flag patched in strip_end()
 * (the line is still in the operand cache). strip_begin() reserves room for a complete small primitive so an arena
 * overflow can never leave a strip with fewer than 3 vertices. */
/* strip_last, strip_open: gs_pvr_hot */
static inline uint32_t *put_vertex(int l, const pv_t *v) {
    uint32_t *d = ta_alloc(l);
    if (!d) return NULL;
    ta_movca(d, PVR_CMD_VERTEX);
    ((float *)d)[1] = v->x; ((float *)d)[2] = v->y; ((float *)d)[3] = v->z * rs_z; ((float *)d)[4] = v->u; ((float *)d)[5] = v->v;
    d[6] = v->argb; d[7] = v->oargb;
    S.verts++;
    return d;
}
#define LIST_ROOM (CLIP_ROOM + 15u)   /* the clip, the header and a small primitive */
/* the scene, the segment and the room, whatever is missing; the list may be another one after it */
static __attribute__((noinline)) int list_front(int clear) {
    if (__builtin_expect(strm_done, 0)) late_tr();     /* opaque, but its list has ended: the translucent list */
    const int nw = tg[cur.tgt].open < 0;               /* a new scene: a chunk for its background, one for the state's list */
    if ((nw ? ta_free_chunks() < 2 : !ta_avail(cur.list, LIST_ROOM)) && nscn) pool_short(nw ? 2 * TA_CHUNK : LIST_ROOM, nw);   /* pool short: stream a list / submit the batch, go on */
    if (__builtin_expect(strm_done >> cur.list & 1, 0) && tg[cur.tgt].open == strm && !pass_next()) strm_flush();   /* list ended: new lists, else a new scene */
    if (!seg_ensure(cur.tgt, clear)) return 0;
    if (!ta_avail(cur.list, LIST_ROOM - 3)) { ta_ovf++; return 0; }   /* the list is read last: each of these may cut the scene (seg_ensure: table full), and late_end changes the list and its header then */
    return 1;
}
/* the state's header, first in its list since the state was built (or since a new segment) */
static __attribute__((noinline)) int list_ready(int clear) {   /* scene segment, room for a small primitive, header of the current state */
    int l = cur.list;
    if (__builtin_expect((cur_sgt != cur.tgt) | (strm_done >> l & 1), 0) || __builtin_expect(ta_we[l] - ta_wp[l] < 8 * LIST_ROOM, 0)) {   /* else all is there, in the current chunk */
        if (!list_front(clear)) return 0;
        l = cur.list;
    }
    DC_STAT(ta_guard_type(l, cur.hdr.cmd));
    if (__builtin_expect(strm_done | rs_n, 0)) strm_order();
    scn_t *s = &scn[cur_scn]; HIDE(s);
    if (l != TA_OP) { if (l == TA_TR) s->tr_seen = 1; else s->pt_seen = 1; }
    if (__builtin_expect(lserial[l] != cur.serial, 1)) {
        lserial[l] = cur.serial;
        if (__builtin_expect(cur.clip_en ? (s->cm[l] ^ 2) | (cur.cr ^ s->cr[l]) : s->cm[l] ^ 1, 0)) clip_to(s, l, cur.clip, cur.clip_en);
        uint32_t *d = ta_wp[l];
        if (__builtin_expect(d == ta_we[l], 0)) d = ta_grow(l);          /* (list_front: the room is in the next chunk) */
        if (__builtin_expect(d != NULL, 1)) {
            const uint32_t *h = (const uint32_t *)&cur.hdr;
            ta_movca(d, h[0]);
            for (int i = 7; i; i--) { const uint32_t x = *++h; *++d = x; }
            ta_wp[l] = d + 1; ta_cnt[l]++;
        } else ta_ovf++;
        ta_less[l] += TA_ENTRY_VRAM;
        if (__builtin_expect(cur.reads, 0)) { s->reads |= (uint16_t)cur.reads; s->self |= s->src >= 0 && (cur.reads >> s->src & 1); }
    }
    return 1;
}
static int strip_begin(int clear) {
    if (!list_ready(clear)) return 0;
    strip_last = NULL; strip_open = 1;
    return 1;
}
static inline void strip_push(const pv_t *v) {
    uint32_t *d = put_vertex(cur.list, v);
    if (d) strip_last = d;
}
/* (nearly always none is open: that test in place, 250 calls an update less in 0x43 by day) */
static __attribute__((noinline)) void strip_end1(void) {
    if (strip_last) strip_last[0] = PVR_CMD_VERTEX_EOL;
    strip_last = NULL; strip_open = 0;
}
static inline __attribute__((always_inline)) void strip_end(void) { if (strip_open) strip_end1(); }

static void emit_tri(const pv_t *a, const pv_t *b, const pv_t *c) {
    if (!strip_begin(0)) return;
    strip_push(a); strip_push(b); strip_push(c); strip_end(); S.prims++; frame_prims++;
}
static void emit_sprite(const pv_t *a, const pv_t *b) {
    pv_t p0 = *b, p1 = *b, p2 = *b, p3 = *b;
    p0.x = a->x; p0.y = a->y; p0.u = a->u; p0.v = a->v;
    p1.x = b->x; p1.y = a->y; p1.u = b->u; p1.v = a->v;
    p2.x = a->x; p2.y = b->y; p2.u = a->u; p2.v = b->v;
    /* clear: opaque sprite without depth test covering the whole target */
    tgt_t *T = &tg[cur.tgt];
    float xl = a->x < b->x ? a->x : b->x, xh = a->x < b->x ? b->x : a->x, yl = a->y < b->y ? a->y : b->y, yh = a->y < b->y ? b->y : a->y;
    /* clear piece: opaque, untextured, no depth test, full target height inside the scissor (a clear is often drawn as
     * columns, e.g. 20 sprites of 32 pixels); clear: one piece covering the target's whole extent */
    if (xl < cur.scx0) xl = cur.scx0;
    if (xh > cur.scx1) xh = cur.scx1;
    if (yl < cur.scy0) yl = cur.scy0;
    if (yh > cur.scy1) yh = cur.scy1;
    const float wext = tgt_wext(T);
    int piece = !cur.ztest && !cur.textured && !cur.fge && yl <= 0.5f && yh >= T->ph - 0.5f && xh > xl;
    int clear = piece && xl <= 0.5f && xh >= wext - 0.5f;
    /* a clear that writes Z (ZTST ALWAYS) as the first draw after a flush: the masks carried over hide nothing any more;
     * without them it goes to the OP list, a clear as any other (no background copy, later opaque geometry shows). The same for a clear
     * in columns, by its first one, once the picture has been read: the game's present copies it to the display and clears it for the
     * next picture before the DISPFB write. (In a picture that had been cut the masks made that clear a scene of its own, rendered into a
     * second 600 KiB capture: late 0x18, raw pages, zframes and code slots left VRAM for it, updates of 757 and 1,133 ms.) */
    const int c = cur.ctx;
    if ((clear || (piece && xl <= 0.5f && T->sampled)) && cur.promoted == 2 && T->open < 0 && (gs.c[c].test >> 16 & 7) == 3 && !(gs.c[c].zbuf >> 32 & 1)) {
        if (T->latest >= 0) ta_zdrop(*tgt_bufp(T, T->latest));
        DC_STAT(S.promoted--); dirty = 1; build_state();
    }
    if (cur.list != TA_OP) piece = clear = 0;
    int si0 = T->open; uint32_t c0 = ta_cnt[TA_OP], f0 = S.flush_scn + S.flush_pool + S.flush_done;
    if (!strip_begin(clear)) return;
    strip_push(&p0); strip_push(&p1); strip_push(&p2); strip_push(&p3); strip_end(); S.prims++; frame_prims++;
    if (T->open < 0) return;
    scn_t *s = &scn[T->open];
    if (!piece || f0 != S.flush_scn + S.flush_pool + S.flush_done || (s->clr_n && b->argb != s->clr_col) || xl > s->cov_x + 0.5f) { s->cov_bad = 1; return; }
    if (s->cov_bad) return;
    s->clr_n += ta_cnt[TA_OP] - c0 - (T->open != si0 ? s->bg_n : 0);
    s->clr_col = b->argb;
    if (xh > s->cov_x) s->cov_x = xh;
}
static void emit_line(const pv_t *a, const pv_t *b) {
    float dx = b->x - a->x, dy = b->y - a->y, l = sqrtf(dx * dx + dy * dy), nx = 0.5f, ny = 0;
    if (l > 1e-4f) { nx = -dy * 0.5f / l; ny = dx * 0.5f / l; }
    pv_t p0 = *a, p1 = *a, p2 = *b, p3 = *b;
    p0.x += nx; p0.y += ny; p1.x -= nx; p1.y -= ny; p2.x += nx; p2.y += ny; p3.x -= nx; p3.y -= ny;
    if (!strip_begin(0)) return;
    strip_push(&p0); strip_push(&p1); strip_push(&p2); strip_push(&p3); strip_end(); S.prims++; frame_prims++;
}
static void emit_point(const pv_t *a) {
    pv_t p0 = *a, p1 = *a, p2 = *a, p3 = *a;
    p0.x -= .5f; p0.y -= .5f; p1.x += .5f; p1.y -= .5f; p2.x -= .5f; p2.y += .5f; p3.x += .5f; p3.y += .5f;
    if (!strip_begin(0)) return;
    strip_push(&p0); strip_push(&p1); strip_push(&p2); strip_push(&p3); strip_end(); S.prims++; frame_prims++;
}

static pv_t vq[3];
/* After the fast path the GS strip history is the last three vertices of the open strip in its list (entries
 * vq_end-3 .. vq_end-1 of list vq_list, possibly in two pool chunks): copied into vq only when the generic path needs
 * it, without the depth steps. 0 = none. */
/* vq_end, vq_list: gs_pvr_hot */
static inline void vq_sync(void) {
    if (!vq_end) return;
    for (int k = 0; k < 3; k++) memcpy(&vq[k], ta_entry(vq_list, vq_end - 3 + k) + 1, sizeof(pv_t));
    if (__builtin_expect(rs_z != 1.0f, 0)) for (int k = 0; k < 3; k++) vq[k].z /= rs_z;
    vq_end = 0;
}
static inline __attribute__((always_inline)) void prim_reset(void) { strip_end(); vn = 0; vq_end = 0; }
/* vertex_kick for k off-target vertices (cur.ok 0, cur.avmin 0: nothing drawn, nv all zero): the GS history only */
static const pv_t pv_zero;
static __attribute__((noinline)) void off_run(uint32_t type, uint32_t k) {
    vq_sync();
    S.off_target += k;
    for (; k; k--)
        switch (type) {
        case 1: case 6: vq[vn++] = pv_zero; if (vn == 2) vn = 0; break;
        case 2: if (vn < 2) vq[vn++] = pv_zero; else { vq[0] = vq[1]; vq[1] = pv_zero; } break;
        case 3: vq[vn++] = pv_zero; if (vn == 3) vn = 0; break;
        case 4: if (vn < 3) vq[vn++] = pv_zero; else { vq[0] = vq[1]; vq[1] = vq[2]; vq[2] = pv_zero; } if (vn == 3) strip_end(); break;
        case 5: if (vn < 3) vq[vn++] = pv_zero; else { vq[1] = vq[2]; vq[2] = pv_zero; } break;
        default: break;
        }
}

static void vertex_kick(uint32_t X, uint32_t Y, uint32_t Z, uint32_t F, int draw) {
    vq_sync();
    if (dirty) { strip_end(); build_state(); }
    if (__builtin_expect((gs.a & 255) < cur.avmin, 0)) {   /* the OP-moved alpha test could fail from this vertex on: PT
                                                            * (strips restart from the last two vertices, as on a state change) */
        pt_lock = 1; dirty = D_ALL; S.pt_lock++; strip_end(); build_state();
    }
    int type = gs.prim & 7;
    pv_t nv;
    if (cur.ok) conv_vertex(&nv, X, Y, Z, F); else memset(&nv, 0, sizeof nv);
    int ok = cur.ok;
    if (!ok) S.off_target++;
    switch (type) {
    case 0: if (draw && ok) emit_point(&nv); break;
    case 1: vq[vn++] = nv; if (vn == 2) { if (draw && ok) emit_line(&vq[0], &vq[1]); vn = 0; } break;
    case 2: if (vn < 2) vq[vn++] = nv; else { vq[0] = vq[1]; vq[1] = nv; } if (vn == 2 && draw && ok) emit_line(&vq[0], &vq[1]); break;
    case 3: vq[vn++] = nv; if (vn == 3) { if (draw && ok) emit_tri(&vq[0], &vq[1], &vq[2]); vn = 0; } break;
    case 4:
        if (vn < 3) vq[vn++] = nv; else { vq[0] = vq[1]; vq[1] = vq[2]; vq[2] = nv; }
        if (vn == 3) {
            if (!draw || !ok) { strip_end(); break; }
            if (strip_open) {
                if (!ta_avail(cur.list, 1) && nscn) {   /* pool full inside a strip: stream / flush, go on as a new strip
                                                         * from the last two vertices (same triangle; culling is off) */
                    pool_short(LIST_ROOM, 0); S.flush_split++;
                    if (strip_begin(0)) { strip_push(&vq[0]); strip_push(&vq[1]); strip_push(&vq[2]); }
                } else strip_push(&nv);
                S.prims++; frame_prims++;
            }
            else if (strip_begin(0)) { strip_push(&vq[0]); strip_push(&vq[1]); strip_push(&vq[2]); S.prims++; frame_prims++; }
        }
        break;
    case 5:
        if (vn < 3) vq[vn++] = nv; else { vq[1] = vq[2]; vq[2] = nv; }
        if (vn == 3 && draw && ok) emit_tri(&vq[0], &vq[1], &vq[2]);
        break;
    case 6: vq[vn++] = nv; if (vn == 2) { if (draw && ok) emit_sprite(&vq[0], &vq[1]); vn = 0; } break;
    default: break;
    }
}

/* ---------------- register writes ---------------- */
/* Draw-state register write. Rewriting a register with its current value (games re-send PRIM/TEX0/ALPHA per strip)
 * does not rebuild the state: the TA header already in the list stays valid. Anything that changes what build_state()
 * would see without a register change (uploads, flips, texture binds, scene switches) sets dirty / resets lserial. */
#define SETR(R, V) do { const uint64_t v_ = (V); if ((uint64_t)(R) != v_) gw_set(&(R), v_); } while (0)
/* A new value for a draw-state word of gs.  Back to the value of the last build before anything was drawn (the game sets TEST, ZBUF and PRMODECONT to their defaults
 * behind a mesh, and for the next one as before): its bit goes again, and with no other the state, its header and an open strip stay as they are.
 * gw_was: a word's value at the last build, kept with its bit */
static uint64_t gw_was[32];
static __attribute__((noinline)) void gw_set(uint64_t *const w, const uint64_t v) {
    const uint32_t i = (uint32_t)(w - (uint64_t *)&gs), b = 2u << i;
    uint32_t d = dirty;
    if (!(d & b)) { gw_was[i] = *w; d |= b; } else if (gw_was[i] == v) d &= ~b;
    *w = v;
    if (__builtin_expect(pt_lock, 0)) { pt_lock = 0; d |= D_ALL; }     /* (the state is built again without it, whatever comes) */
    dirty = d;
}
static void gs_trxdir(uint64_t v) {   /* TRXDIR write */
    rl_sync();
    gs.trxdir = v;
    if ((v & 3) == 0) xfer_begin(); else { xfer.u = -1; if ((v & 3) == 2) { S.l2l++; l2l_last = gs.bitbltbuf; } }
}
/* PRIM (nearly every mesh, and every tag with PRE): a function of its own, gs_write's frame and its 2 KiB are not needed for it */
static __attribute__((noinline)) void gs_prim(uint32_t v) {
    v &= 0x7FF;
    prim_reset();
    SETR(gs.prim, v);                   /* same PRIM again: restart only, keep state / header */
}
static void gs_write(unsigned reg, uint64_t v) {   /* from gs_write_ad only: the registers that are one word of gs are stored there (gw_reg) */
    int c;
    switch (reg) {
    case 0x00: gs_prim(v); break;
    case 0x01: gs.r = v & 255; gs.g = (v >> 8) & 255; gs.b = (v >> 16) & 255; gs.a = (v >> 24) & 255;
               { uint32_t qb = (uint32_t)(v >> 32); memcpy(&gs.q, &qb, 4); } break;
    case 0x02: { uint32_t sb = (uint32_t)v, tb = (uint32_t)(v >> 32); memcpy(&gs.s, &sb, 4); memcpy(&gs.t, &tb, 4); } break;
    case 0x03: gs.u = v & 0x3FFF; gs.v = (v >> 16) & 0x3FFF; break;
    case 0x04: gs.fog = v >> 56; vertex_kick(v & 0xFFFF, (v >> 16) & 0xFFFF, (v >> 32) & 0xFFFFFF, gs.fog, 1); break;
    case 0x05: vertex_kick(v & 0xFFFF, (v >> 16) & 0xFFFF, v >> 32, gs.fog, 1); break;
    case 0x0C: gs.fog = v >> 56; vertex_kick(v & 0xFFFF, (v >> 16) & 0xFFFF, (v >> 32) & 0xFFFFFF, gs.fog, 0); break;
    case 0x0D: vertex_kick(v & 0xFFFF, (v >> 16) & 0xFFFF, v >> 32, gs.fog, 0); break;
    case 0x0A: gs.fog = v >> 56; break;
    case 0x16: case 0x17: { c = reg - 0x16; uint64_t m = (0x3Full << 20) | (~0ull << 37); SETR(gs.c[c].tex0, (gs.c[c].tex0 & ~m) | (v & m)); } break;
    case 0x1A: SETR(gs.prmodecont, v & 1); break;
    case 0x1B: SETR(gs.prmode, v & 0x7FF); break;
    case 0x3D: gs.fogcol = v; ta_fogcol = 0xFF000000u | (uint32_t)(v & 0xFFFFFF); break;   /* (the register: when the render starts) */
    case 0x50: rl_sync(); gs.bitbltbuf = v; break;
    case 0x51: rl_sync(); gs.trxpos = v; break;
    case 0x52: rl_sync(); gs.trxreg = v; break;
    case 0x53: gs_trxdir(v); break;
    case 0x54: xfer_feed(&v, 8); break;
    default: break;   /* TEXFLUSH, TEXA/DTHE/COLCLAMP/PABE/FBA, SIGNAL/FINISH/LABEL, MIPTBP: no PVR equivalent */
    }
}
/* A+D writes straight into the register block: the registers whose gs_write case is one 64-bit store of the value.
 * gw_reg[r]: 1 + index of the 64-bit gs word of r, for a draw-state register (SETR: a new value sets dirty and clears
 * pt_lock, gw_set; the same value changes nothing); the same | GW_PLAIN for a register gs_write only stores (TEXA: no
 * dirty); GW_NOP: no case in gs_write; | GW_CALL: gs_write, but the value it has already changes nothing (PRMODE*, FOGCOL: sent again with every
 * material); 0: gs_write (PRIM, vertex registers, TEX2, the transfer registers,
 * HWREG: masks, kicks, transfers). */
#define GW_NOP 0xFF
#define GW_PLAIN 0x80
#define GW_CALL 0x40
#define GW(r, f) [r] = offsetof(__typeof__(gs), f) / 8 + 1
#define GWP(r, f) [r] = (offsetof(__typeof__(gs), f) / 8 + 1) | GW_PLAIN
#define GWC(r, f) [r] = (offsetof(__typeof__(gs), f) / 8 + 1) | GW_CALL
static const uint8_t gw_reg[256] = {
    GW(0x06, c[0].tex0), GW(0x07, c[1].tex0), GW(0x08, c[0].clamp), GW(0x09, c[1].clamp), GW(0x14, c[0].tex1), GW(0x15, c[1].tex1),
    GW(0x18, c[0].xyoff), GW(0x19, c[1].xyoff), GW(0x40, c[0].scissor), GW(0x41, c[1].scissor), GW(0x42, c[0].alpha), GW(0x43, c[1].alpha),
    GW(0x47, c[0].test), GW(0x48, c[1].test), GW(0x4C, c[0].frame), GW(0x4D, c[1].frame), GW(0x4E, c[0].zbuf), GW(0x4F, c[1].zbuf),
    GWP(0x3B, texa), GWC(0x1A, prmodecont), GWC(0x1B, prmode), GWC(0x3D, fogcol),
    [0x0B] = GW_NOP, [0x0E] = GW_NOP, [0x0F] = GW_NOP, [0x10 ... 0x13] = GW_NOP, [0x1C ... 0x3A] = GW_NOP, [0x3C] = GW_NOP,
    [0x3E ... 0x3F] = GW_NOP, [0x44 ... 0x46] = GW_NOP, [0x49 ... 0x4B] = GW_NOP, [0x55 ... 0xFF] = GW_NOP,
};
#undef GW
#undef GWP
#undef GWC
_Static_assert(offsetof(__typeof__(gs), trxreg) / 8 + 1 < 31, "gw_reg index (dirty)");
static inline void gs_write_ad(unsigned reg, uint64_t v) {   /* = gs_write(reg, v) */
    const unsigned g = gw_reg[reg];
    if (g == GW_NOP) return;
    if (!g) { DC_TP_SYNC(); if (reg) gs_write(reg, v); else gs_prim((uint32_t)v); return; }   /* (vertex registers, history, transfers) */
    uint64_t *const w = &((uint64_t *)&gs)[(g & (GW_CALL - 1)) - 1];
    if (*w == v) return;
    if (__builtin_expect(g & GW_CALL, 0)) { gs_write(reg, v); return; }
    if (g & GW_PLAIN) *w = v; else gw_set(w, v);
}

/* ---------------- GIF parser ---------------- */
static struct { uint32_t words; uint8_t flg, nreg, ri, fast; uint32_t key; uint64_t regs; uint8_t rid[16]; } gif; static uint32_t gif_left PVR_HOT = 0;   /* rid: register id per slot (no 64-bit shifts per quadword) */

/* PACKED vertex fast path. Used for tags whose register groups are {RGBAQ, ST, UV, FOG}* + XYZ2/XYZF2 while the
 * draw state is clean and the current strip / triangle list is already open (header in the list): each GS vertex
 * is converted straight into the TA arena with no intermediate copies. Produces exactly the same parameters as the
 * generic path (vertex_kick). ADC vertices in strips are handled here the way vertex_kick does (no-op on a strip's
 * first two vertices; else end the strip at the previous vertex and restart from the last two GS vertices); anything
 * else (ADC in triangle lists, partial triangles, state changes) leaves the fast path. */
#pragma GCC push_options
#pragma GCC optimize("O2")
static uint8_t c8lut[256];
/* 1/q via FSRRA(q*q) (SH-4 reciprocal square root, rel. error < 2^-21) instead of FDIV; sign restored. */
static inline float recip_q(float q) {
#if defined(__sh__)
    float x = q * q;
    if (!(x > 0.0f)) return 0.0f;
    __asm__("fsrra %0" : "+f"(x));
    return q < 0.0f ? -x : x;
#else
    return q != 0.0f ? 1.0f / q : 0.0f;
#endif
}
/* Fast path entry: clean state and either an open strip (GS history complete) or the start of a new strip / triangle
 * list. A new strip is only started here when the tag holds at least three vertices without ADC, so the fast path
 * emits >= 3 vertices and the generic invariants hold afterwards (open strip <=> arena holds the GS history). */
/* A dirty state at a fast-layout group: vertex_kick's first steps for the group's vertex (vq_sync, strip_end,
 * build_state) are done here, so the group can still take the fast path (its other registers are RGBAQ / ST / UV / FOG,
 * which the state build does not read). A new primitive's list_ready (segment, header) then runs before its vertices;
 * the generic path runs it at the first DRAWN primitive, so only when the run's first primitive is drawn: no vertex
 * history, its closing vertex (strip / list: the third, sprite: the second) without ADC, no alpha lock (avmin).
 * fast_pre: the checks that need no build (a refusal leaves the build to vertex_kick, as before); fast_build: the build
 * and the rest; 1 = go on with fast_ready's checks. */
static inline int fast_pre(const uint64_t *p, uint32_t avail) {
    const unsigned type = gs.prim & 7, nreg = gif.nreg, g = type == 6 ? 1 : 2;
    return !(vn || (type != 3 && type != 4 && type != 6) || avail <= g
             || ((((const uint32_t *)p)[4 * (g * nreg + nreg - 1) + 3] >> 15) & 1));
}
static __attribute__((noinline)) int fast_build(void) {
    vq_sync(); strip_end(); build_state();
    return !cur.ok || !cur.avmin;
}
/* 1: fast path; 0: generic; -1: an off-target state (policy drop, no target...) with no alpha lock: vertex_kick would
 * only shift zero vertices through the GS history and count them (off_run) */
static int fast_ready(const uint64_t *p, uint32_t avail) {
    if (__builtin_expect(dirty, 0) && !(fast_pre(p, avail) && fast_build())) return 0;
    if (__builtin_expect(!cur.ok, 0)) return avail >= 2 && !cur.avmin ? -1 : 0;
    const int type = gs.prim & 7, l = cur.list;
    /* header of the current state already in the current segment of list l (list_ready() ran for it: the scene's
     * TR/PT flags are set) */
    const int hdr = cur_sgt == cur.tgt && lserial[l] == cur.serial;
    if (type == 4) {
        if (vn == 3 && strip_open && strip_last) return hdr;
        if (vn != 0 || strip_open || avail < 3) return 0;
        /* ADC among the first three vertices: no-op on the first two (no triangle ends there), a prefix shift on the
         * third; packed_fast handles both (pre < 2 / pre == 2), and takes at least three vertices (one chunk) */
        if (hdr && ta_avail(l, 8)) { strip_last = NULL; strip_open = 1; return 1; }
        return strip_begin(0);
    }
    if (type == 3) return vn == 0 && (hdr || list_ready(0));
    /* sprites in pairs; emit_sprite's clear / coverage bookkeeping is the cov_bad mark of a sprite that cannot be a clear
     * piece (only an OP, untextured, depth-test-off, fog-off sprite can be one, or such a one promoted as the scene's first
     * draw: those stay on the generic path) */
    if (type == 6) return vn == 0 && avail >= 2 && !((l == TA_OP || (cur.promoted == 2 && tg[cur.tgt].open < 0)) && !cur.ztest && !cur.textured && !cur.fge) && (hdr || list_ready(0));
    return 0;
}
/* One specialised function per (register layout, conversion mode). R0..R2 = PACKED register ids before the XYZ
 * register (0 = none, -1 = decode at run time), MODE 0 = UV / untextured, 1 = STQ, 2 = STQ + depth-fit sampling.
 * The PACKED quadword is read as four little-endian 32-bit words (no 64-bit arithmetic on the SH-4). Colour, fog and
 * non-STQ depth are branch-free: alpha overrides go through alut, DECAL through rgbor, FGE through fogmask, the two
 * depth mappings through (zf - zsub) * zmul + zadd. Constants come from fk (rebuilt with the draw state), the
 * running GS vertex state is passed in pf_io_t; capacity is checked once per call by the caller. */
#define PF_REG(R, W) do {                                                                                          \
        if ((R) == 1) { cw = (W); col = ((uint32_t)alut[(W)[3] & 255] << 24) | rgbor | ((uint32_t)c8lut[(W)[0] & 255] << 16) \
                                        | ((uint32_t)c8lut[(W)[1] & 255] << 8) | c8lut[(W)[2] & 255]; }           \
        else if ((R) == 2) { s = u2f((W)[0]); t = u2f((W)[1]); q = u2f((W)[2]); }                                 \
        else if ((R) == 3) { u = (W)[0] & 0x3FFF; v = (W)[1] & 0x3FFF; }                                         \
        else if ((R) == 0xA) { fog = ((W)[3] >> 4) & 255; }                                                       \
    } while (0)
#define PF_PUT(O, CMD, X, Y, Z, U, V, C, F) do {                                                                   \
        uint32_t *o_ = (O); ta_movca(o_, (CMD));                                                                   \
        ((float *)o_)[1] = (X); ((float *)o_)[2] = (Y); ((float *)o_)[3] = (Z); ((float *)o_)[4] = (U); ((float *)o_)[5] = (V); \
        o_[6] = (C); o_[7] = (F);                                                                                  \
    } while (0)
#define PF_BODY(NREG, R0, R1, R2, XYZF, TYPE, MODE)                                                                \
    for (; done < ngroups; done++, w += 4 * (NREG)) {                                                              \
        if ((TYPE) == 3 && k3 == 0 && ((w[4 * (3 * (NREG) - 1) + 3] >> 15) & 1)) break;                           \
        const uint32_t *xw = w + 4 * ((NREG) - 1);                                                                 \
        const int adc = (TYPE) == 4 && pre >= 2 && ((xw[3] >> 15) & 1);                                           \
        if ((TYPE) == 4 && d + (adc ? (pre == 3 ? 16 : 0) : 8) > dend) break;   /* room: append 1, restart 2 */  \
        if ((R0) < 0) { for (unsigned k = 0; k + 1 < (unsigned)(NREG); k++) { unsigned R = gif.rid[k]; PF_REG(R, w + 4 * k); } } \
        else { PF_REG(R0, w); PF_REG(R1, w + 4); PF_REG(R2, w + 8); }                                              \
        if (XYZF) fog = (xw[3] >> 4) & 255;                                                                        \
        float fx = ((float)(int32_t)(xw[0] & 0xFFFF) - ofx) * kx, fy = ((float)(int32_t)(xw[1] & 0xFFFF) - ofy) * ky; \
        float fu, fv, z;                                                                                           \
        if ((MODE) != 0) {                                                                                         \
            float rq = recip_q(q);                                                                                 \
            fu = ua * (s * rq) + ub; fv = va * (t * rq) + vb;                                                      \
            z = q;                                                                                                 \
            if (q == 1.0f && zok) {   /* 2D (conv_vertex): the non-STQ depth, no fit sample */                     \
                const uint32_t zr = (XYZF) ? (xw[2] >> 4) & 0xFFFFFF : xw[2];                                      \
                const float zq = ((float)(int32_t)((zr > zmax ? zmax : zr) >> 1) * 2.0f - zsub) * zmul;            \
                if (!(zq > 0.99f && zq < 1.01f)) z = zq;                                                           \
            }                                                                                                      \
            if ((MODE) == 2 && q > 0.0f && z == q) {                                                               \
                float zf = (float)(int32_t)((((XYZF) ? (xw[2] >> 4) & 0xFFFFFF : xw[2])) >> 1) * 2.0f;             \
                if (q < qlo) { qlo = q; zlo = zf; }                                                                \
                if (q > qhi) { qhi = q; zhi = zf; }                                                                \
            }                                                                                                      \
            if (!(z > ZMIN)) z = ZMIN;                                                                             \
        } else {                                                                                                   \
            const uint32_t zr = (XYZF) ? (xw[2] >> 4) & 0xFFFFFF : xw[2];                                          \
            float zf = (float)(int32_t)((zr > zmax ? zmax : zr) >> 1) * 2.0f;   /* the GS stores Z clamped */     \
            fu = ua * ((float)(int32_t)u * uf) + ub; fv = va * ((float)(int32_t)v * vf) + vb;                      \
            z = (zf - zsub) * zmul + zadd;                                                                         \
            if (!(z > ZMIN)) z = ZMIN;                                                                             \
        }                                                                                                          \
        z *= rsz;                                                                                                  \
        if ((TYPE) == 6) {   /* sprite (a, b) = emit_sprite's strip a, (b.x a.y), (a.x b.y), b; z, colour, fog of b */ \
            if (!k3) { ax = fx; ay = fy; au = fu; av = fv; k3 = 1; continue; }                                   \
            k3 = 0;                                                                                                \
            if ((xw[3] >> 15) & 1) continue;   /* ADC on b: not drawn (vertex_kick draw = 0) */                    \
            const uint32_t of = ((255u - fog) << 24) & fogmask;                                                    \
            PF_PUT(d, PVR_CMD_VERTEX, ax, ay, z, au, av, col, of);                                                 \
            PF_PUT(d + 8, PVR_CMD_VERTEX, fx, ay, z, fu, av, col, of);                                             \
            PF_PUT(d + 16, PVR_CMD_VERTEX, ax, fy, z, au, fv, col, of);                                            \
            PF_PUT(d + 24, PVR_CMD_VERTEX_EOL, fx, fy, z, fu, fv, col, of);                                        \
            d += 32; ntri++; continue;                                                                             \
        }                                                                                                          \
        uint32_t *o = d;                                                                                           \
        if ((TYPE) == 4 && adc) {   /* ADC: the triangle ending here is not drawn (vertex_kick draw = 0) */        \
            if (pre == 3) {         /* end the strip at the previous vertex; new strip prefix (previous, this) */  \
                last[0] = PVR_CMD_VERTEX_EOL;                                                                      \
                ta_movca(d, PVR_CMD_VERTEX);                                                                       \
                d[1] = last[1]; d[2] = last[2]; d[3] = last[3]; d[4] = last[4]; d[5] = last[5]; d[6] = last[6]; d[7] = last[7]; \
                o = d + 8; d += 16; pre = 2;                                                                       \
            } else {                /* prefix (a, b) -> (b, this): nothing drawn yet */                            \
                o = d - 8; o[-7] = o[1]; o[-6] = o[2]; o[-5] = o[3]; o[-4] = o[4]; o[-3] = o[5]; o[-2] = o[6]; o[-1] = o[7]; \
            }                                                                                                      \
        } else {                                                                                                   \
            d += 8;                                                                                                \
            if ((TYPE) == 4) { if (pre >= 2) ntri++; if (pre < 3) pre++; }                                         \
        }                                                                                                          \
        ta_movca(o, ((TYPE) == 3 && k3 == 2) ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX);                               \
        ((float *)o)[1] = fx; ((float *)o)[2] = fy; ((float *)o)[3] = z; ((float *)o)[4] = fu; ((float *)o)[5] = fv; \
        o[6] = col;                                                                                                \
        o[7] = ((255u - fog) << 24) & fogmask;                                                                     \
        last = o;                                                                                                  \
        if ((TYPE) == 3 && ++k3 == 3) k3 = 0;                                                                      \
    }

static inline __attribute__((always_inline)) float u2f(uint32_t x) { union { uint32_t u; float f; } c; c.u = x; return c.f; }

static uint32_t fix_a(uint32_t a) {   /* vertex alpha with FIX / forced-opaque / DECAL+TCC overrides */
    uint32_t ca = c8lut[a & 255];
    if (cur.use_fix) ca = c8lut[cur.fixalpha & 255];
    if (cur.force_a) ca = 255;
    if (cur.textured && cur.decal && ((gs.c[cur.ctx].tex0 >> 34) & 1)) ca = 255;
    return ca;
}
static uint8_t alut_k[2][256]; static uint32_t alut_kl PVR_HOT = 0;   /* constant alpha tables for the override cases of fix_a: the last two values (a draw in two passes has one each), the last one's index */
/* PT alpha table: the PVR keeps a punch-through fragment when its alpha >= PT_ALPHA_REF (0x80, one value per render),
 * the GS when its alpha >= need (TEST AREF: GEQUAL aref, GREATER / NOTEQUAL aref + 1).  Vertex alpha a -> a + 128 - need
 * (clamped): a vertex-alpha ramp over opaque texels is cut where the GS cuts it (the map is affine between the clamps,
 * so the interpolated contour stays put; was c8lut, 2a: cut at a = 64 whatever AREF), texels of alpha 0 still fail,
 * and with a = 0x80 the texel threshold is the GS's (At >= need) up to the 8-bit products */
static uint8_t alut_p[256]; static int alut_pv = -1;

/* pre: vertices of the open TA strip so far, capped at 3 (3 = drawing; 2 = an unsent two-vertex prefix after an ADC
 * restart); last: its last vertex (end-of-strip patch, restart copy); ntri: triangles drawn; dend: end of the room. */
typedef struct { uint32_t col, u, v, fog; float s, t, q, qlo, zlo, qhi, zhi; const uint32_t *cw; uint32_t *d;
                 uint32_t pre, ntri; uint32_t *last, *dend; } pf_io_t;

static void fk_z(void) {   /* non-STQ depth mapping: fitted (Z - a) / b, else Z * zscale + 1e-6 */
    fk.zsub = zc.ok ? zc.a : 0.0f; fk.zmul = zc.ok ? zc.inv_b : fk.zscale; fk.zadd = zc.ok ? 0.0f : 1e-6f; fk.zok = zc.ok;
}
#pragma GCC pop_options
static __attribute__((noinline)) void fk_alut(void) {   /* another alpha table than c8lut */
    if (cur.pt_need && cur.list == TA_PT && !(strm_done >> TA_PT & 1 && tg[cur.tgt].open == strm && ta_pass + 1 >= TA_GAME_PASSES)) {   /* (else blended: late_tr) */
        if (alut_pv != (int)cur.pt_need) {
            DC_TP_SYNC();                          /* (a kept mesh reads the table) */
            for (int a = 0; a < 256; a++) { const int v = a + 128 - (int)cur.pt_need; alut_p[a] = (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v); }
            alut_pv = (int)cur.pt_need;
        }
        fk.alut = alut_p;
    }
    if (cur.use_fix || cur.force_a || (cur.textured && cur.decal)) {
        uint32_t k0 = fix_a(0), k1 = fix_a(255);
        if (k0 == k1) {   /* override active: alpha independent of the vertex */
            if (alut_k[alut_kl][0] != k0) {
                alut_kl ^= 1;
                if (alut_k[alut_kl][0] != k0) { DC_TP_SYNC(); memset(alut_k[alut_kl], (int)k0, sizeof alut_k[0]); }   /* (.bss: both are 0's) */
            }
            fk.alut = alut_k[alut_kl];
        }
    }
}
static void fk_build(void) {
    const uint32_t de = cur.textured && cur.decal;
    fk_z();
    fk.fogmask = cur.fge ? 0xFF000000u : 0; fk.rgbor = de ? 0xFFFFFFu : 0;
    fk.alut = fk.c8 = c8lut;
    if (cur.pt_need | (uint32_t)cur.use_fix | (uint32_t)cur.force_a | de) fk_alut();
    fk.mode = cur.textured && cur.stq ? (cur.ztest ? 2 : 1) : 0;
}
#pragma GCC push_options
#pragma GCC optimize("O2")

#define PFU __attribute__((unused))
#define PF_LOCALS                                                                                                  \
    PFU const float kx = fk.kx, ky = fk.ky, ofx = fk.ofx, ofy = fk.ofy, ua = fk.ua, ub = fk.ub, va = fk.va, vb = fk.vb; \
    PFU const float uf = fk.uf, vf = fk.vf, zsub = fk.zsub, zmul = fk.zmul, zadd = fk.zadd; PFU const int zok = fk.zok; \
    PFU const uint32_t zmax = fk.zmax; const float rsz = rs_z;                                                    \
    PFU const uint32_t fogmask = fk.fogmask, rgbor = fk.rgbor; PFU const uint8_t *alut = fk.alut;                 \
    uint32_t col = io->col, u = io->u, v = io->v, fog = io->fog; float s = io->s, t = io->t, q = io->q;           \
    PFU float qlo = io->qlo, zlo = io->zlo, qhi = io->qhi, zhi = io->zhi;                                         \
    const uint32_t *cw = io->cw; uint32_t *d = io->d; uint32_t done = 0, k3 = 0;                                  \
    PFU uint32_t pre = io->pre, ntri = 0; uint32_t *last = io->last; PFU uint32_t *const dend = io->dend;       \
    PFU float ax = 0, ay = 0, au = 0, av = 0;   /* sprite: its first vertex */
#define PF_STORE                                                                                                   \
    io->col = col; io->u = u; io->v = v; io->fog = fog; io->s = s; io->t = t; io->q = q;                          \
    io->qlo = qlo; io->zlo = zlo; io->qhi = qhi; io->zhi = zhi; io->cw = cw; io->d = d;                           \
    io->pre = pre; io->ntri = ntri; io->last = last;
#define PF_NAME(NREG, R0, R1, R2, XYZF, TYPE, MODE) pf_##NREG##_##R0##_##R1##_##R2##_##XYZF##_##TYPE##_##MODE
#define PF_KEY(NREG, R0, R1, R2, XYZF, TYPE, MODE) \
    ((unsigned)(R0) | (R1) << 4 | (R2) << 8 | (NREG) << 12 | (XYZF) << 16 | (TYPE) << 20 | (MODE) << 24)
#define PF_FN(NREG, R0, R1, R2, XYZF, TYPE, MODE)                                                                  \
    static uint32_t PF_NAME(NREG, R0, R1, R2, XYZF, TYPE, MODE)(const uint32_t *w, uint32_t ngroups, pf_io_t *io) { \
        PF_LOCALS PF_BODY(NREG, R0, R1, R2, XYZF, TYPE, MODE) PF_STORE return done;                                \
    }
/* specialised layouts: those that ran in a trace. RGBAQ XYZF2 and ST RGBAQ XYZF2 strips (all of 106 traces of c21b to c25, stages and bosses), ST RGBAQ
 * XYZ2 / XYZF2 lists (none of those, but in gametext/text_order.txt from an earlier one). Every other one takes pf_generic, the same body with the
 * layout read at run time (tests/pvr/pf_host.sh): 33 further ones were 32 KB of resident code, half a page frame of the game's memory */
#define PF_LIST(X) X(2, 1, 0, 0, 1, 4, 0) X(3, 2, 1, 0, 1, 4, 0) X(3, 2, 1, 0, 1, 4, 1) X(3, 2, 1, 0, 1, 4, 2) X(3, 2, 1, 0, 0, 3, 1) X(3, 2, 1, 0, 1, 3, 1)
PF_LIST(PF_FN)
static uint32_t pf_generic(const uint32_t *w, uint32_t ngroups, pf_io_t *io) {   /* any other layout / mode */
    const unsigned nreg = gif.nreg, xyzf = (gif.key >> 16) & 1, type = gs.prim & 7, mode = fk.mode;
    PF_LOCALS PF_BODY(nreg, -1, 0, 0, xyzf, type, mode) PF_STORE return done;
}
typedef uint32_t (*pf_fn_t)(const uint32_t *, uint32_t, pf_io_t *);
static pf_fn_t pf_select(unsigned key) {
    switch (key) {
#define PF_SEL(NREG, R0, R1, R2, XYZF, TYPE, MODE) case PF_KEY(NREG, R0, R1, R2, XYZF, TYPE, MODE): return PF_NAME(NREG, R0, R1, R2, XYZF, TYPE, MODE);
    PF_LIST(PF_SEL)
#undef PF_SEL
    default: return pf_generic;
    }
}

/* Depth-fit samples of a fast-path run (fk.mode 2), from its merged extremes: zfit_batch gives the per-vertex fit
 * (conv_vertex's zfit_sample) except when it would solve from them and fail on b, where a per-vertex solve on the way
 * may have succeeded (vu_zmerge's hazard). Then zfit_replay: the run's samples again, in order, through zfit_sample
 * (q0: Q before the run; Q from the group's last ST, Z from its XYZ quadword, as the templates read them). */
static __attribute__((noinline)) void zfit_replay(const uint32_t *w, uint32_t n, float q) {
    const unsigned nreg = gif.nreg, xyzf = (gif.key >> 16) & 1;
    int si = -1;
    for (unsigned k = 0; k + 1 < nreg; k++) if (gif.rid[k] == 2) si = (int)k;
    for (; n; n--, w += 4 * nreg) {
        const uint32_t *xw = w + 4 * (nreg - 1);
        if (si >= 0) q = u2f(w[4 * si + 2]);
        zfit_sample(q, (float)(int32_t)((xyzf ? (xw[2] >> 4) & 0xFFFFFF : xw[2]) >> 1) * 2.0f);
    }
}
static inline void zfit_run(const uint32_t *w, uint32_t n, float q0, float qlo, float zlo, float qhi, float zhi) {
    if (qlo <= qhi && (zc.n ? (qlo < zc.qlo || qhi > zc.qhi) : qlo < qhi)
        && !(qhi - qlo < 0.05f * qhi) && !((zhi - zlo) / (qhi - qlo) > 0.0f)) zfit_replay(w, n, q0);
    else zfit_batch(qlo, zlo, qhi, zhi);
}
static uint32_t packed_fast(const uint64_t *p, uint32_t ngroups) {
    static unsigned last_key = ~0u; static pf_fn_t last_fn;
    const int type = gs.prim & 7, l = cur.list;
    uint32_t room = ta_room(l);                     /* contiguous: the rest of the list's current pool chunk */
    if (!room && ta_grow(l)) room = TA_CHUNK;
    if (ngroups > room) ngroups = room;
    if (cur.avmin) {   /* OP-moved alpha test: stop before the first vertex below avmin (vertex_kick locks the state to PT) */
        int ri = -1;
        for (unsigned k = 0; k + 1 < gif.nreg; k++) if (gif.rid[k] == 1) { ri = (int)k; break; }
        if (ri < 0) { if ((gs.a & 255) < cur.avmin) ngroups = 0; }
        else {
            const uint32_t *aw = (const uint32_t *)p + 4 * ri + 3;
            for (uint32_t g = 0; g < ngroups; g++, aw += 4 * gif.nreg) if ((*aw & 255) < cur.avmin) { ngroups = g; break; }
        }
    }
    if (type == 3) ngroups -= ngroups % 3;
    else if (type == 6) {   /* whole sprites, 4 entries each, in the chunk; with no spare chunk the generic path streams /
                             * flushes before a sprite once fewer than 16 entries are left (list_ready): stop there */
        uint32_t ns = room / 4;
        if (!ta_free_chunks()) ns = room >= 16 ? (room - 16) / 4 + 1 : 0;
        if (ngroups > 2 * ns) ngroups = 2 * ns;
        ngroups &= ~1u;
    }
    else if (vn == 0 && ngroups < 3) ngroups = 0;   /* a new strip's first three vertices in one chunk, else generic path */
    const uint8_t *alut = fk.alut;
    pf_io_t io;
    io.col = ((uint32_t)alut[gs.a & 255] << 24) | fk.rgbor | ((uint32_t)c8lut[gs.r & 255] << 16) | ((uint32_t)c8lut[gs.g & 255] << 8) | c8lut[gs.b & 255];
    io.u = gs.u; io.v = gs.v; io.fog = gs.fog & 255; io.s = gs.s; io.t = gs.t; io.q = gs.q; io.cw = NULL;
    io.qlo = zc.n ? zc.qlo : 3.0e38f; io.zlo = zc.zlo; io.qhi = zc.n ? zc.qhi : -3.0e38f; io.zhi = zc.zhi;
    uint32_t *d0 = ta_wp[l];
    io.d = d0; io.dend = ta_we[l]; io.last = strip_last; io.pre = vn == 3 ? 3 : 0; io.ntri = 0;
    unsigned key = gif.key | ((unsigned)type << 20) | ((unsigned)fk.mode << 24);
    if (key != last_key) { last_key = key; last_fn = pf_select(key); }
    uint32_t done = last_fn((const uint32_t *)p, ngroups, &io);
    if (done) {
        const uint32_t *cw = io.cw;
        /* strip ending in an ADC restart prefix: its two vertices stay unsent past the list end; the generic path takes
         * over (GS history = those two, read by vq_sync) and starts the next strip from them */
        uint32_t pend = type == 4 && io.pre < 3 ? io.pre : 0, nput = (uint32_t)(io.d - d0) / 8 - pend;
        ta_commit(l, nput);
        if (cw) { gs.r = cw[0] & 255; gs.g = cw[1] & 255; gs.b = cw[2] & 255; gs.a = cw[3] & 255; }
        if (fk.mode == 2) zfit_run((const uint32_t *)p, done, gs.q, io.qlo, io.zlo, io.qhi, io.zhi);
        gs.u = io.u; gs.v = io.v; gs.fog = io.fog; gs.s = io.s; gs.t = io.t; gs.q = io.q;
        uint32_t np = type == 3 ? done / 3 : io.ntri;
        S.verts += nput; S.fastv += done; S.prims += np; frame_prims += np;
        if (type == 4) {   /* GS strip history = the last three list vertices (with an unsent prefix: its two) */
            vn = 3; vq_end = ta_cnt[l] + pend; vq_list = l;
            if (pend) { strip_open = 0; strip_last = NULL; } else strip_last = io.last;
        }
        if (type == 6 && io.ntri) scn[tg[cur.tgt].open].cov_bad = 1;   /* emit_sprite: not a clear piece */
    } else if (type == 4 && vn == 0) { strip_open = 0; strip_last = NULL; }   /* new strip not started after all (header stays, harmless) */
    return done;
}

/* 2D quads (HUD, menus, subtitles: func_00525A30 sends each under a tag of its own: NLOOP 4, PRE, strip, ST RGBAQ XYZF2;
 * Q = 1, one depth): the quad at w and those that follow it in the packet under the same tag, each with what the tag
 * (gs_prim, same PRIM: the strip ends, a new one starts), fast_ready and packed_fast do for it.  tag: the one before w;
 * called after fast_ready said 1 for the first.  Stops before a quad that is not the plain case, which goes the general
 * way: ADC, Q other than 1, a depth that would move the depth fit, fewer than 8 entries left in the chunk
 * (a new strip's checks in fast_ready).  Returns the number of quads: 13 n - 1 qwords. */
#define QUAD_KEY (0x12u | 3u << 12 | 1u << 16)
static __attribute__((noinline)) uint32_t quad_run(const uint32_t *w, uint32_t qwc) {
    const uint32_t t0 = w[-4], t1 = w[-3], t2 = w[-2], t3 = w[-1];
    if ((t0 & 0x7FFF) != 4 || !(t1 >> 14 & 1) || cur.avmin || !fk.mode || !fk.zok) return 0;
    const int l = cur.list;
    const float kx = fk.kx, ky = fk.ky, ofx = fk.ofx, ofy = fk.ofy, ua = fk.ua, ub = fk.ub, va = fk.va, vb_ = fk.vb;
    const float rq = recip_q(1.0f);
    const uint32_t fogmask = fk.fogmask, rgbor = fk.rgbor, nmax = ta_room(l) >= 8 ? (ta_room(l) - 4) / 4 : 0;
    const uint8_t *const alut = fk.alut;
    uint32_t *d = ta_wp[l], n = 0, col = 0, c0 = ~0u, c1 = 0, c2 = 0, c3 = 0, zw = ~0u, fog = 0;
    float z = 0.0f;
    while (n < nmax && !((w[11] | w[23] | w[35] | w[47]) >> 15 & 1)
           && !((w[2] ^ 0x3F800000u) | (w[14] ^ 0x3F800000u) | (w[26] ^ 0x3F800000u) | (w[38] ^ 0x3F800000u)
                | (w[10] ^ w[22]) | (w[10] ^ w[34]) | (w[10] ^ w[46]))) {
        if (w[10] != zw) {
            const uint32_t zr = (w[10] >> 4) & 0xFFFFFF;
            const float zq = ((float)(int32_t)((zr > fk.zmax ? fk.zmax : zr) >> 1) * 2.0f - fk.zsub) * fk.zmul;
            if (zq > 0.99f && zq < 1.01f) {     /* Q is its depth, and a sample of the fit: one inside the range known changes nothing there */
                if (fk.mode == 2 && !(zc.n && zc.qlo <= 1.0f && zc.qhi >= 1.0f)) break;
                z = rs_z;
            } else z = (zq > ZMIN ? zq : ZMIN) * rs_z;
            zw = w[10];
        }
        for (const uint32_t *e = w + 48; w != e; w += 12, d += 8) {
            __builtin_prefetch(w + 24);
            if ((w[4] ^ c0) | (w[5] ^ c1) | (w[6] ^ c2) | (w[7] ^ c3)) {
                c0 = w[4]; c1 = w[5]; c2 = w[6]; c3 = w[7];
                col = ((uint32_t)alut[c3 & 255] << 24) | rgbor | ((uint32_t)c8lut[c0 & 255] << 16) | ((uint32_t)c8lut[c1 & 255] << 8) | c8lut[c2 & 255];
            }
            const float fx = ((float)(int32_t)(w[8] & 0xFFFF) - ofx) * kx, fy = ((float)(int32_t)(w[9] & 0xFFFF) - ofy) * ky;
            const float fu = ua * (u2f(w[0]) * rq) + ub, fv = va * (u2f(w[1]) * rq) + vb_;
            fog = (w[11] >> 4) & 255;
            ta_movca(d, PVR_CMD_VERTEX);
            ((float *)d)[1] = fx; ((float *)d)[2] = fy; ((float *)d)[3] = z; ((float *)d)[4] = fu; ((float *)d)[5] = fv;
            d[6] = col; d[7] = ((255u - fog) << 24) & fogmask;
        }
        n++;
        qwc -= 12;
        if (qwc < 13 || (((w[0] ^ t0) & ~0x8000u) | (w[1] ^ t1) | (w[2] ^ t2) | (w[3] ^ t3))) { w += 4; break; }      /* (EOP, the last quad's, means nothing here) */
        qwc--; w += 4;
        d[-8] = PVR_CMD_VERTEX_EOL;     /* the next tag's PRIM ends this strip; taken back below when that quad is not taken */
    }
    if (!n) return 0;
    const uint32_t *v = w - 16;         /* the last quad's last vertex: the GS registers and the strip's history */
    d[-8] = PVR_CMD_VERTEX;
    gs.s = u2f(v[0]); gs.t = u2f(v[1]); gs.q = 1.0f;
    gs.r = v[4] & 255; gs.g = v[5] & 255; gs.b = v[6] & 255; gs.a = v[7] & 255; gs.fog = fog;
    ta_commit(l, 4 * n);
    S.verts += 4 * n; S.fastv += 4 * n; S.prims += 2 * n; frame_prims += 2 * n;
    vn = 3; vq_end = ta_cnt[l]; vq_list = l; strip_open = 1; strip_last = d - 8;
    return n;
}
#pragma GCC pop_options

/* ---------------- VU1 direct TA path (dc_vu1_ta.h, docs/VU1.md "Direct TA path") ----------------
 * A native VU1 kernel's GIF packet converted by the kernel straight into the TA pool.  begin does what
 * dc_gs_gif_stream does at the tag and before the first vertex; the kernel writes the entries the parser would
 * (fast path or generic path: the same words); end leaves the state the parser leaves.  Exact cases only, else 0
 * before any state change the parser would not redo the same way (the packet then goes to the parser).
 * Depth fit: the parser samples per vertex on its generic path and per run on its fast path; both end with the fit
 * from the final extremes when that solve succeeds, and keep the earlier fit when it fails on the spread (monotonic:
 * no intermediate solve can succeed either).  The one case the sampling order changes the result (an intermediate
 * b > 0, final b <= 0) is left to the parser: the hazard test below, before any state change.
 * Triangle fan (k->fan): the parser's generic path (vertex_kick case 5: one 3-entry strip per drawn
 * triangle v0 v[i-1] v[i], the header at the first one, list_ready per triangle never short: room checked here). */
#ifdef GS_PVR_PROFILE
static uint64_t vu_t0;                              /* begin -> end: S.build_ns as dc_gs_gif_stream */
#endif
/* begin -> (next ->) end: the depth-fit extremes merged so far (zc as the parser would leave it at the open packet's
 * end, zfit_batch deferred to end), the vertex count; batch: the open fan batch's tag words and
 * whether a packet drew (list_ready done). */
static struct { uint32_t t0, t1, t2, t3, nv; int on, fan, drawn, npos; float qlo, zlo, qhi, zhi; } vb;
/* Merges the packet's depth-fit samples (k: its extremes) into a base state (n: has samples, extremes) like
 * packed_fast (strict compares from the base extremes), into k.  0: zfit_batch would solve from the merged
 * extremes and fail on b (the hazard: an intermediate per-vertex solve could succeed). */
static inline __attribute__((always_inline)) int vu_zmerge(dc_vu1_ta_t *k, int bn, float bqlo, float bzlo, float bqhi, float bzhi) {
    float qlo = bn ? bqlo : 3.0e38f, zlo = bzlo, qhi = bn ? bqhi : -3.0e38f, zhi = bzhi;
    if (k->qlo < qlo) { qlo = k->qlo; zlo = k->zlo; }
    if (k->qhi > qhi) { qhi = k->qhi; zhi = k->zhi; }
    k->qlo = qlo; k->zlo = zlo; k->qhi = qhi; k->zhi = zhi;
    return !(qlo <= qhi && (bn ? (qlo < bqlo || qhi > bqhi) : qlo < qhi)   /* zfit_batch would solve */
             && !(qhi - qlo < 0.05f * qhi) && !((zhi - zlo) / (qhi - qlo) > 0.0f));   /* ... and fail on b */
}
/* Orthographic packet: every Q is 1 (w = 1), so Q carries no depth, and with a depth fit the parser takes such a
 * vertex's depth from its Z (conv_vertex / PF_BODY "2D") where a kernel's STQ entries take z = Q. Written as entries
 * all of it landed at z 1, in front of anything drawn by Z beyond near plane 1: the Werehog radar map's streets
 * passed the depth mask the game draws around the radar window. Such packets go to the parser. (npos: k has samples) */
#define VU_ORTHO(k) ((k)->qlo == 1.0f && (k)->qhi == 1.0f && zc.ok)
/* an off-target packet of n >= 3 strip / fan vertices after its PRIM write and state build: what the parser's
 * vertex_kick leaves (each vertex converts nothing and is counted; types 4 / 5 end with three zero history vertices,
 * no open strip) */
static inline void vu_last_regs(const uint32_t *gif, uint32_t n);
static void vu_off_hist(uint32_t n) {
    S.off_target += n;
    memset(vq, 0, sizeof vq); vn = 3; vq_end = 0;
    strip_end();
}
/* dc_vu1_ta.h: before the kernel computes a packet, 1 = its draw state is off-target (the packet consumed) */
int gs_pvr_vu_off(const uint32_t *tag) {
    DC_TP_SYNC();
    const uint32_t n = tag[0] & 0x7FFF, w1 = tag[1], ty = (w1 >> 15) & 7;
    if (gif_left || n < 3 || !((tag[0] >> 15) & 1) || ((w1 >> 26) & 3) || (w1 >> 28) != 3 || (tag[2] & 0xFFF) != 0x412
        || !((w1 >> 14) & 1) || (ty != 4 && ty != 5)) return 0;
    gs_pvr_vu_fgen = 0;
    gs_prim((w1 >> 15) & 0x7FF);             /* the tag's PRIM (PRE) */
    if (dirty) { strip_end(); build_state(); }      /* the first vertex_kick */
    if (cur.ok) return 0;
    VSC(r_off);
    vu_off_hist(n);
    return 1;
}
/* dc_vu1_ta.h: the target area the PVR draws (its pixel clip: pw x ph from the target's origin, KOS PCLIP_X / Y; the
 * pow2 buffer beyond is never written), in the kernel's screen units (XYZF2 X / 16), for a packet with this tag
 * drawn in the current state (clean, same PRIM, on-target, the target's scene open: a packet drawing nothing
 * visible changes nothing else then), and the depth-fit extremes r[4] = Q lo, r[5] = Q hi a packet leaves alone with
 * every Q > 0 strictly between them (lo > hi: none yet, any Q > 0 changes the fit); 0 = not known (nothing changed) */
int gs_pvr_vu_window(const uint32_t *tag, float *r) {
    DC_TP_SYNC();
    if (dirty || gif_left || !cur.ok || (gs.prim & 0x7FF) != ((tag[1] >> 15) & 0x7FF)) return 0;
    const tgt_t *T = &tg[cur.tgt];
    if (!(T->sx > 0.0f) || !(T->sy > 0.0f) || !T->pw || !T->ph) return 0;
    if (!vb.on && T->open < 0) return 0;          /* the packet's first draw would open the scene (a capture, a clear) */
    if (vb.on && vb.npos) { r[4] = vb.qlo; r[5] = vb.qhi; }   /* the open batch's extremes, merged with zc */
    else if (zc.n) { r[4] = zc.qlo; r[5] = zc.qhi; }
    else { r[4] = 3.0e38f; r[5] = -3.0e38f; }
    static float win[4];
    if (__builtin_expect(fk.geo & 4, 0)) {
        const float x0 = fk.ofx * (1.0f / 16.0f), y0 = fk.ofy * (1.0f / 16.0f);   /* PVR (0, 0); drawn: pw x ph */
        win[0] = x0 - 2.0f; win[1] = x0 + (float)T->pw / T->sx + 2.0f;
        win[2] = y0 - 2.0f; win[3] = y0 + (float)T->ph / T->sy + 2.0f;
        fk.geo &= ~4u;
    }
    r[0] = win[0]; r[1] = win[1]; r[2] = win[2]; r[3] = win[3];
    return 1;
}
/* a kernel's packet carries Q = 1 / w: textured by STQ, or no texture (u v then unused).  The depth of both is Q: layers over the same triangles, textured or
 * not, by a kernel or by dc_strip.c, get equal depths.  (No depth fit yet: an untextured vertex keeps the Z rule, fk_z's, as orthographic ones need it) */
#define VU_STQ (fk.mode || !cur.textured)
/* the word for the state as it is now (after begin's / next's own list_ready, which may have flushed the batch); none behind a depth step: vu_commit */
#define VB_GATE_NOW(l) (dirty || gif_left || !cur.ok || rs_z != 1.0f ? 0u : 1u | (cur_sgt == cur.tgt && lserial[l] == cur.serial ? 2u : 0u) \
                                                           | (!vb.fan && VU_STQ ? 4u : 0u))
static inline __attribute__((always_inline)) void fk_copy(dc_vu1_ta_t *const k) {
#if defined(__sh__)
    const uint32_t *s = (const uint32_t *)&fk; uint32_t *d = (uint32_t *)&k->kx, n = offsetof(fk_t, zok) / 8;      /* 9 pairs */
    __asm__ volatile("fschg\n1: fmov @%0+,dr0\n\tdt %2\n\tfmov dr0,@%1\n\tbf.s 1b\n\tadd #8,%1\n\tfschg" : "+r"(s), "+r"(d), "+r"(n) : : "memory", "t", "fr0", "fr1");
#else
    memcpy(&k->kx, &fk, offsetof(fk_t, mode)); k->mode = fk.mode;
#endif
}
_Static_assert(offsetof(dc_vu1_ta_t, mode) - offsetof(dc_vu1_ta_t, kx) == offsetof(fk_t, mode) && offsetof(dc_vu1_ta_t, fogmask) - offsetof(dc_vu1_ta_t, kx) == offsetof(fk_t, fogmask) && offsetof(dc_vu1_ta_t, zsub) - offsetof(dc_vu1_ta_t, kx) == offsetof(fk_t, zsub), "fk_t");
_Static_assert(offsetof(fk_t, zok) == 72 && offsetof(dc_vu1_ta_t, kx) % 8 == 0, "fk_copy: pairs of words");
static __attribute__((noinline)) void vu_consts(dc_vu1_ta_t *k) {   /* the state's conversion constants */
    const uint32_t flat = !cur.textured;
    fk_copy(k);                                     /* (fu0, fv0: 0) */
    if (__builtin_expect(!k->mode, 0)) {            /* u, v of the registers, as PF_BODY mode 0 */
        k->fu0 = k->ua * ((float)(int32_t)gs.u * fk.uf) + k->ub; k->fv0 = k->va * ((float)(int32_t)gs.v * fk.vf) + k->vb;
    }
    k->zf = rs_z; k->flat = flat; k->mode |= flat & (uint32_t)(zc.ok != 0);
    k->less = &ta_less[cur.list]; { const uint32_t c = cur.hdr.cmd; k->vs = 16 + (c >> 3 & 1 ? (c & 1 ? 4 : 8) : 0) + (c & 4); }   /* as ta_pack */
}
/* The batch's entries so far are the list's.  Those of the kernels take the depth steps' factor here, still in the cache (a vertex that a packet writes twice is
 * converted twice: none has it already); dc_strip.c's matrix has it (k->own). */
static __attribute__((noinline)) void vu_steps(uint32_t *d, const uint32_t *const e, const float f) { for (; d != e; d += 8) ((float *)d)[3] *= f; }
static inline __attribute__((always_inline)) void vu_commit(const dc_vu1_ta_t *k, const int l) {
    if (__builtin_expect(k->zf != 1.0f, 0) && !k->own) vu_steps(ta_wp[l], k->d, k->zf);
    ta_commit(l, (uint32_t)((uintptr_t)k->d - (uintptr_t)ta_wp[l]) >> 5);   /* 32-byte entries */
}
void gs_pvr_vu_steps(const dc_vu1_ta_t *k) { vu_commit(k, cur.list); }     /* dc_vu1_ta.h */
int gs_pvr_vu_begin(const uint32_t *tag, dc_vu1_ta_t *k) {
    DC_TP_SYNC();
    const uint32_t n = tag[0] & 0x7FFF, w1 = tag[1];
#ifdef GS_PVR_PROFILE
    vu_t0 = timer_ns_gettime64();
#endif
    /* one tag (EOP), PACKED, NREG 3 = ST RGBAQ XYZF2, PRE, triangle strip (or fan), >= 3 vertices; the parser between tags */
    const int fan = ((w1 >> 15) & 7) == 5;
    gs_pvr_vu_fgen = 0;
    if (gif_left || n < 3 || !((tag[0] >> 15) & 1) || ((w1 >> 26) & 3) || (w1 >> 28) != 3 || (tag[2] & 0xFFF) != 0x412
        || !((w1 >> 14) & 1) || (((w1 >> 15) & 7) != 4 && !fan)) { VSC(r_tag); return 0; }
    const uint32_t room = fan ? 3 * n + 16 : 2 * n + 16;   /* entries: strip <= 1.5 n + 2, fan 3 (n - 2); header */
    if (ta_free_chunks() * TA_CHUNK < room)        /* the unused chunks alone cover every list */
        for (int l = 0; l < TA_NLISTS; l++) if (!ta_avail(l, room)) { VSC(r_room); return 0; }
    if (k->npos && (VU_ORTHO(k) || !vu_zmerge(k, zc.n, zc.qlo, zc.zlo, zc.qhi, zc.zhi))) { VSC(r_zhaz); return 0; }   /* depth-fit samples */
    gs_prim((w1 >> 15) & 0x7FF);             /* the tag's PRIM (PRE) */
    const int ds = dirty;
    if (ds) { strip_end(); build_state(); }         /* the first vertex_kick */
    if (fan) VSA(d_fan, ds != 0); else VSA(d_strip, ds != 0);
    if (!cur.ok) {                                  /* off-target: the parser would draw none of the vertices */
        VSC(r_off);
        vu_last_regs(tag + 4, n);
        vu_off_hist(n);
        return 2;
    }
    /* OP-moved alpha test and a vertex below avmin: the parser (PT lock). The kernel writes the packet's vertices
     * after this call (pass 4), so their alpha comes from the kernel's pre-scan (k->amin). */
    if (cur.avmin && k->amin < cur.avmin) { VSC(r_amin); return 0; }
    /* list_ready would open the scene: its background copy may take one of the chunks counted above */
    if (tg[cur.tgt].open < 0 && ta_free_chunks() * TA_CHUNK < room + TA_CHUNK) { VSC(r_room); return 0; }
    if (fan) VSC(b_fan); else VSC(b_strip);
    int l = cur.list;
    const int hdr = cur_sgt == cur.tgt && lserial[l] == cur.serial;
    /* list_ready where the parser calls it: fast_ready at the first vertex (clean state, no header), else the first
     * drawn vertex's strip_begin (state built at the packet); never fails here (room checked, seg_ensure succeeds) */
    if (ds || fan ? k->ndraw != 0 : !hdr) { list_ready(0); l = cur.list; }   /* fan: the first emit_tri (no fast path) */
    if (!ds && !fan && !ta_room(l)) ta_grow(l);      /* packed_fast at the first vertex */
    k->d = ta_wp[l]; k->dend = ta_we[l];
    vu_consts(k);
    k->nput = 0; k->own = 0;
    k->fan = (uint32_t)fan;
    vb.on = 1; vb.fan = fan; vb.nv = n; vb.npos = k->npos != 0;   /* the batch (strip or fan) opened by this packet */
    if (vb.npos) { vb.qlo = k->qlo; vb.zlo = k->zlo; vb.qhi = k->qhi; vb.zhi = k->zhi; }
    vb.drawn = k->ndraw != 0;
    vb.t0 = tag[0] & ~0x7FFFu; vb.t1 = w1; vb.t2 = tag[2]; vb.t3 = tag[3];
    VU_FGEN(VB_GATE_NOW(l));
    return 1;
}
/* dc_vu1_ta.h: begin in three parts for a run of packets */
int gs_pvr_vu_state(const uint32_t *tag) {
    DC_TP_SYNC();
    if (gif_left) return 0;
    gs_pvr_vu_fgen = 0;
    gs_prim((tag[1] >> 15) & 0x7FF);
    const int ds = dirty;
    if (ds) { strip_end(); build_state(); }
    if (!cur.ok) { VSC(r_off); vu_off_hist(tag[0] & 0x7FFF); return -1; }
    return 1 + (ds != 0);
}
int gs_pvr_vu_depth(void) { const uint64_t te[2] = { gs.c[0].test, gs.c[1].test }, zb[2] = { gs.c[0].zbuf, gs.c[1].zbuf }; return dc_vu1_ta_depth2(te, zb); }    /* dc_vu1_ta.h */
int gs_pvr_vu_open(const uint32_t *tag, dc_vu1_ta_t *k, const int st) {
    int l = cur.list;
#ifdef GS_PVR_PROFILE
    vu_t0 = timer_ns_gettime64();
#endif
    if (ta_free_chunks() * TA_CHUNK < 2 * (tag[0] & 0x7FFF) + 16 + (tg[cur.tgt].open < 0 ? TA_CHUNK : 0)) return 0;   /* as begin: a new scene's background copy */
    VSC(b_strip);
    if (st == 2 || !(cur_sgt == cur.tgt && lserial[l] == cur.serial)) { list_ready(0); l = cur.list; }
    if (!ta_room(l)) ta_grow(l);
    k->d = ta_wp[l]; k->dend = ta_we[l];
    vu_consts(k);
    k->nput = 0; k->fan = 0;
    vb.on = 1; vb.fan = 0; vb.nv = 0; vb.npos = 0; vb.drawn = 1;
    vb.t0 = tag[0] & ~0x7FFFu; vb.t1 = tag[1]; vb.t2 = tag[2]; vb.t3 = tag[3];
    VU_FGEN(VB_GATE_NOW(l));
    return 1;
}
/* dc_vu1_ta.h: an ordinary strip run's state, room, drawn area; then its header and constants, straight into dc_strip.c's.  What is not usual (no list for it, no
 * scene, no room, a depth from Z) is 0: the calls above and below, nothing done but the state, which they find clean */
#pragma GCC push_options
#pragma GCC optimize("Os")
/* The state's list has ended at the TA and the translucent one cannot take its draws (gs_pvr_vu_run_open: late_tr): new lists or a new scene, list_front's */
static __attribute__((noinline)) int run_ended(const tgt_t *const T) { return T->open == strm && !late_ok(); }                /* (asked with strm_done's bit of the list set) */
int gs_pvr_vu_area(void) { return !(fk.geo & 2); }
__attribute__((noinline)) void gs_pvr_vu_unseen(const uint32_t prim) {
    if (dc_vu1_ta_sopen) vu_close();
    gs_pvr_vu_fgen = 0;
    gs_prim(prim);
}
__attribute__((noinline)) int gs_pvr_vu_run(const uint32_t prim, dc_strip_s_t *const s, const int need) {
    if (gif_left) return 0;
    if (dc_vu1_ta_sopen) vu_close();                /* (the mesh before, in the same state: no header again, and this one can be kept) */
    gs_pvr_vu_fgen = 0;
    const uint32_t kept = dc_tp_n;
    gs_prim(prim);
    if (dirty) build_state();                       /* (gs_prim has ended the strip) */
    if (__builtin_expect(kept != dc_tp_n, 0)) prim_reset();   /* the build ran the kept meshes, behind gs_prim */
    const tgt_t *const T = &tg[cur.tgt];
    const int fr = (int)(ta_lim - ta_used + ta_nfree) * (int)TA_CHUNK;
    if (__builtin_expect(strm_done >> cur.list & 1, 0) && run_ended(T)) return 0;
    const int g = (ta_room(cur.list) < 7) | (strm_done != 0) ? (int)TA_CHUNK : 0;   /* what run_open may take: 5 entries of a clip, the header, one of the first strip, all in the list's chunk or all in the next (a list has ended: perhaps another list's) */
    if ((cur.ok == 0) | ((fk.mode | !cur.textured) == 0) | (fr - g < need + 16) | (cur_sgt != cur.tgt)) return 0;
    if (fk.geo & 2) {
        const float x = fk.ofx * (1.0f / 16.0f), y = fk.ofy * (1.0f / 16.0f);
        float *const w = s->nw;
        w[0] = x - 2.0f; w[1] = x + (float)T->pw / T->sx + 2.0f; w[2] = y - 2.0f; w[3] = y + (float)T->ph / T->sy + 2.0f;
        s->wgen++; fk.geo &= ~2u;
    }
    s->qlo = 3.0e38f; s->qhi = -3.0e38f;
    if (zc.n) { s->qlo = zc.qlo; s->qhi = zc.qhi; }
    return fr - g;
}
typedef uint32_t __attribute__((may_alias)) u32a;
static __attribute__((noinline)) void run_rare(const dc_vu1_ta_t *const k, dc_strip_s_t *const s) {   /* a turned second layer; orthographic: the depth from Z */
    s->yu = s->r->xu * k->ua; s->yv = s->r->xv * k->va;
    if (s->r->orth) { s->zs = k->zsub; s->zm = k->zmul; s->za = k->zadd; s->oq = (k->mode != 0) & (k->flat ^ 1); s->od = (s->oq ^ 1) | (uint32_t)(k->zadd == 0.0f); }
}
/* May the fog of a mesh with these rows come from the PVR's table (ta_fog.h), no fog word in its vertices?  Its depths are 1 / w, and its line is the scene's: that of the first
 * mesh that asks; another one that differs by half a step of 255 at most, anywhere, draws the same.  Else its vertices carry their fog.  (Blending, punch-through and the
 * colour make no difference: both kinds of fog are one unit, before the blend, with the colour as the scene ends.) */
static __attribute__((noinline)) uint32_t fog_other(scn_t *const s, const float fa, const float fb) {
    if (s->fl[1] == 0.0f) {
        if (!TA_FOG_OK(fa, fb)) return 0;
        s->fl[0] = fa; s->fl[1] = fb;
        return 1;
    }
    const float a = fa - s->fl[0], b = (fa + 2147483648.0f) - fb * ((s->fl[0] + 2147483648.0f) / s->fl[1]), m = 8388608.0f;   /* at 1 / w = 0, and where the scene's line is 0 */
    return (a <= m) & (a >= -m) & (b <= m) & (b >= -m);
}
/* a header: c0, h's other words (the second one: the caller) */
static inline __attribute__((always_inline)) void hdr_put(uint32_t *const d, const uint32_t c0, const uint32_t *const h) {
    ta_movca(d, c0);
#if defined(__sh__)
    const uint32_t *s = h + 2; uint32_t *e = d + 8;
    __asm__ volatile("fschg\n\tfmov @%0+,dr0\n\tfmov @%0+,dr2\n\tfmov @%0+,dr4\n\tfmov dr4,@-%1\n\tfmov dr2,@-%1\n\tfmov dr0,@-%1\n\tfschg"
                     : "+r"(s), "+r"(e) : : "memory", "fr0", "fr1", "fr2", "fr3", "fr4", "fr5");
#else
    for (int i = 2; i < 8; i++) d[i] = h[i];
#endif
}
/* c's ua .. vb (= u v x y), fb and fa from the rows' uv and the state's ua .. vb */
static inline __attribute__((always_inline)) void run_uv(dc_strip_k_t *const c, const float *t, const float *f, float *const u, float *const v, float *const x, float *const y) {
#if defined(__sh__)
    float *o = &c->fa + 6;
    register float u_ __asm__("fr1"), v_ __asm__("fr5"), x_ __asm__("fr2"), y_ __asm__("fr7");
    __asm__ volatile("fmov.s @%2+,fr4\n\tfmov.s @%1+,fr1\n\tfmov.s @%2+,fr5\n\tfmov.s @%1+,fr0\n\tfmul fr4,fr1\n\tfmov.s @%2+,fr6\n\tfmac fr0,fr4,fr5\n\tfmov.s @%1+,fr2\n\t"
                     "fmov.s @%2+,fr7\n\tfmov.s @%1+,fr0\n\tfmul fr6,fr2\n\tfmov.s @%1+,fr3\n\tfmac fr0,fr6,fr7\n\tfmov.s @%1+,fr0\n\tfmov.s fr7,@-%0\n\tfmov.s fr2,@-%0\n\tfmov.s fr5,@-%0\n\t"
                     "fmov.s fr1,@-%0\n\tfmov.s fr3,@-%0\n\tfmov.s fr0,@-%0"
                     : "+r"(o), "+r"(t), "+r"(f), "=f"(u_), "=f"(v_), "=f"(x_), "=f"(y_) : : "memory", "fr0", "fr3", "fr4", "fr6");
    *u = u_; *v = v_; *x = x_; *y = y_;
#else
    c->ua = *u = t[0] * f[0]; c->ub = *v = t[1] * f[0] + f[1]; c->va = *x = t[2] * f[2]; c->vb = *y = t[3] * f[2] + f[3]; c->fb = t[4]; c->fa = t[5];
#endif
}
_Static_assert(offsetof(dc_strip_k_t, fb) - offsetof(dc_strip_k_t, fa) == 4 && offsetof(dc_strip_k_t, ua) - offsetof(dc_strip_k_t, fa) == 8 && offsetof(dc_strip_k_t, vb) - offsetof(dc_strip_k_t, fa) == 20, "run_uv");
/* list l's words of ta_hot from one address */
enum { H_WP = offsetof(ta_hot_t, wp) / 4, H_CNT = offsetof(ta_hot_t, cnt) / 4, H_WE = offsetof(ta_hot_t, we) / 4, H_LESS = offsetof(ta_hot_t, less) / 4 };
#define UV_SER 0x40000000u                           /* lserial: with 16-bit texture coordinates */
#define TAB_SER 0x80000000u                          /* lserial: the state's header with the table's fog in place of the vertices' */
uint32_t gs_pvr_vu_fgen PVR_HOT = 0;                 /* (here for its place in memory: GCC puts what is defined last first) */
static const dc_tp_t *tp_go PVR_HOT = NULL;          /* the kept mesh whose strips are being made (gs_pvr_tp_flush) */
/* the rows' matrix for the vertex loops, column by column: x kx + w ox, y ky + w oy, z, w */
static inline __attribute__((always_inline)) void mat_cols(float *m, const float *a, const float kx, const float ox, const float ky, const float oy) {
#if defined(__sh__)
    const float *b = a + 4, *c = a + 8, *w = a + 12; uint32_t n = 4;
    m += 4;
    __asm__ volatile("1: fmov.s @%4+,fr4\n\tfmov.s @%1+,fr0\n\tfmov %7,fr5\n\tfmul fr4,fr5\n\tfmov %9,fr6\n\tfmov.s @%3+,fr7\n\tfmul fr4,fr6\n\tfmov.s fr4,@-%0\n\tfmac fr0,%6,fr5\n\t"
            "fmov.s @%2+,fr0\n\tfmov.s fr7,@-%0\n\tfmac fr0,%8,fr6\n\tdt %5\n\tfmov.s fr6,@-%0\n\tfmov.s fr5,@-%0\n\tbf.s 1b\n\tadd #32,%0"
            : "+r"(m), "+r"(a), "+r"(b), "+r"(c), "+r"(w), "+r"(n) : "f"(kx), "f"(ox), "f"(ky), "f"(oy) : "memory", "t", "fr0", "fr4", "fr5", "fr6", "fr7");
#else
    for (int j = 4; j; j--, a++) { const float w = a[12]; *m++ = a[0] * kx + ox * w; *m++ = a[4] * ky + oy * w; *m++ = a[8]; *m++ = w; }
#endif
}
/* a run's matrix: the rows r in TA pixels, by the depth step rz */
static inline __attribute__((always_inline)) void run_mat(dc_strip_s_t *const s, const dc_rows_t *const r, const float rz) {
    const float *g = &fk.kx;
    const float fx = *g++, fy = *g++, ox = -(*g++ + 0.5f) * fx, oy = -(*g + 0.5f) * fy;
    float zi = 1.0f;
    mat_cols(s->M, r->R[0], 16.0f * fx, ox, 16.0f * fy, oy);
    if (__builtin_expect(rz != 1.0f, 0)) { zi = 1.0f / rz; for (int j = 0; j < 16; j++) s->M[j] *= zi; }
    s->mr = r; s->zf = rz; s->zi = zi;
}
void gs_pvr_vu_run_mat(dc_strip_s_t *const s) { run_mat(s, s->r, s->zf); }
__attribute__((noinline)) void gs_pvr_vu_run_open(dc_vu1_ta_t *const k, dc_strip_s_t *const s) {
    if (__builtin_expect(strm_done >> cur.list & 1, 0)) late_tr();              /* (list_front's; a kept mesh's state has gone already: gs_pvr_tp_new, and no list ends while they wait) */
    const int l = cur.list;
    const dc_rows_t *const r = s->r;
    u32a *const H = (u32a *)&ta_hot + l;
    uint32_t *d = (uint32_t *)H[H_WP];
    const dc_tp_t *const q = tp_go;                  /* a kept mesh's: read where it lies */
    const uint32_t *h = q ? q->hdr : (const uint32_t *)&cur.hdr;
    uint32_t c0 = h[0];
    const uint32_t cu = r->cull << PVR_TA_PM1_CULLING_SHIFT;       /* (culling: a batch and a header of its own) */
    scn_t *const sn = &scn[cur_scn];
    uint32_t tab = 0, ser = cur.serial;
    if ((c0 & (PVR_TA_CMD_TXRENABLE | 4)) == (PVR_TA_CMD_TXRENABLE | 4) && !r->orth) {
        tab = (*(const u32a *)&r->fa ^ *(const u32a *)&sn->fl[0]) | (*(const u32a *)&r->fb ^ *(const u32a *)&sn->fl[1]) ? fog_other(sn, r->fa, r->fb) : 1;
        if (tab) { c0 &= ~4u; ser |= TAB_SER; }
        DC_STAT(S.fog_t += tab); DC_STAT(S.fog_v += tab ^ 1);
    }
    dc_strip_k_t *const c = &s->k;
    float u, v, x, y;
    const float *const f = q ? &q->ua : &fk.ua;       /* (into c and k at once: nothing called from here on reads or writes them, and no float has to outlive a call) */
    run_uv(c, r->uv, f, &u, &v, &x, &y);
    if (q) { const u32a *const i = (const u32a *)f; u32a *const o = (u32a *)&k->ua; const uint32_t i0 = i[0], i1 = i[1], i2 = i[2], i3 = i[3]; o[0] = i0; o[1] = i1; o[2] = i2; o[3] = i3; }
    uint32_t uv = 0;                                 /* 16-bit texture coordinates (dc_strip.c post): uv16's rule (ta_pack), from the mesh's bounds */
    if (__builtin_expect(gs_pvr_uv_next != 0, 0) && s->um < 1.0e30f && (c0 & 8) && !((h[3] >> 27 & 7) < 5 && h[3] >> 26 & 1) && !((*(const u32a *)&r->xu | *(const u32a *)&r->xv) << 1)) {
        uv = (uint32_t)(s->um * __builtin_fabsf(u) + __builtin_fabsf(v) <= u2f((130u - (h[2] >> 3 & 7)) << 23)) & (uint32_t)(s->vm * __builtin_fabsf(x) + __builtin_fabsf(y) <= u2f((130u - (h[2] & 7)) << 23));
        if (uv) { c0 |= 1; ser |= UV_SER; DC_STAT(S.uv16++); }
    }
    s->u16 = uv;
    if (lserial[l] != ser || r->cull != PVR_CULLING_SMALL) {
        if (__builtin_expect((strm_done | rs_n) != 0 && !q, 0)) strm_order();      /* (kept: gs_pvr_tp_new.  Twice for one state, the table's fog and the vertices', is as once) */
        lserial[l] = r->cull != PVR_CULLING_SMALL ? 0 : ser;
        if (cur.clip_en ? (sn->cm[l] ^ 2) | (cur.cr ^ sn->cr[l]) : sn->cm[l] ^ 1) { clip_to(sn, l, cur.clip, cur.clip_en); d = (uint32_t *)H[H_WP]; }
        if (d == (uint32_t *)H[H_WE]) d = ta_grow(l);
        hdr_put(d, c0, h);
        d[1] = (h[1] & ~(uint32_t)PVR_TA_PM1_CULLING_MASK) | cu;
        if (tab) d[2] = (d[2] & ~(3u << 22)) | PVR_FOG_TABLE << 22;
        d += 8; H[H_WP] = (uint32_t)(uintptr_t)d; H[H_CNT]++; H[H_LESS] += TA_ENTRY_VRAM;
        if (l == TA_TR) sn->tr_seen = 1; else if (l == TA_PT) sn->pt_seen = 1;
        if (cur.reads) { sn->reads |= (uint16_t)cur.reads; sn->self |= sn->src >= 0 && (cur.reads >> sn->src & 1); }
    }
    if (d == (uint32_t *)H[H_WE]) d = ta_grow(l);
    k->d = d; k->dend = (uint32_t *)H[H_WE]; k->less = &ta_less[l];
    k->vs = 16 + (c0 >> 3 & 1 ? (c0 & 1 ? 4 : 8) : 0) + (c0 & 4);     /* as vu_consts */
    if (q) { k->fogmask = q->fogmask; k->rgbor = q->rgbor; k->alut = q->alut; k->mode = q->mode; }   /* (ua .. vb above, the rest of k: gs_pvr_tp_flush) */
    else fk_copy(k);
    if (tab) k->fogmask = 0;
    const uint32_t flat = !cur.textured, fog = k->fogmask, tl = k->rgbor;
    k->flat = flat; if (zc.ok) k->mode |= flat;
    k->nput = k->fan = k->ntri = k->pre = 0; k->last = NULL;
    const float rz = rs_z;                           /* a depth step (strm_order): as consts, the matrix by 1 / rs_z; zf, zi are the last run's yet */
    if ((s->mr != r) | (fk.geo & 1) | (uint32_t)(s->zf != rz)) {  /* (a third to half of the meshes have the rows of the one before) */
        run_mat(s, r, rz);
        fk.geo &= ~1u;
    }
    const uint8_t *const at = k->alut;
    c->cm = ~0u; c->co = tl; c->fogmask = fog; s->fn = s->fns[fog != 0]; s->at = NULL;
    if (at != c8lut) { if (at == alut_p) s->at = at; else { c->cm = 0x00FFFFFFu; c->co = tl | (uint32_t)*at << 24; } }   /* (fk_alut: alut_p rises from under 128 to over 127, alut_k's are one value) */
    if (uv && !(fog | (c0 & 4)) && !s->at) s->u16 = 2;
    s->od = 0; s->av = cur.avmin | (cur.avmin == 0);       /* (1: alpha 0 is told by a batch, dc_strip.c far_to) */
    k->zf = rz; s->ln = r->lo * s->zi; c->fb *= s->zi;
    if (__builtin_expect(r->orth | (*(const u32a *)&r->xu | *(const u32a *)&r->xv), 0)) run_rare(k, s);
    vb.on = 1 + (tab | uv); vb.drawn = 1; vb.fan = vb.nv = vb.npos = 0;
    vb.t0 = 0x8000u; vb.t1 = 0x300E4000u; vb.t2 = 0x412u; vb.t3 = 0;    /* dc_strip.c rt */
    VU_FGEN(tab | uv ? 4u : rz != 1.0f ? 0u : 7u);                       /* (vb.on 2: the fog is the table's or u v are 16 bits, no packet joins: its line may be another; the next run asks again, dc_strip_run) */
    s->tgen = ++dc_vu1n_fb_gen;
    dc_vu1_ta_sopen = 1;
}
/* the kept meshes: dc_strip_s.h */
static dc_tp_t tpq[DC_TP_MAX];
uint32_t dc_tp_n PVR_HOT = 0;
static uint32_t tp_need, tp_cut, tp_lists;           /* entries they may take; DC_TP_CUT: one of them is cut; the lists they are in */
extern __typeof__(dc_strip_go) dc_strip_go __attribute__((weak)); extern __typeof__(dc_strip_regs) dc_strip_regs __attribute__((weak));   /* (harnesses without dc_strip.c keep nothing) */
static void tp_get(dc_tp_t *const q) {
#ifdef __sh__
    const uint32_t *h = (const uint32_t *)&cur.hdr; const float *f = &fk.ua; uint32_t *d = (uint32_t *)q + 12;
    _Static_assert(!(offsetof(fk_t, ua) & 7) && offsetof(dc_tp_t, ua) == 32, "tp_get: fmov pairs");
    __asm__ __volatile__(                                         /* the header, and ua .. vb behind it */
        "fschg\n\tfmov @%0+,dr0\n\tfmov @%0+,dr2\n\tfmov @%0+,dr4\n\tfmov @%0+,dr6\n\tfmov @%1+,dr8\n\tfmov @%1+,dr10\n\t"
        "fmov dr10,@-%2\n\tfmov dr8,@-%2\n\tfmov dr6,@-%2\n\tfmov dr4,@-%2\n\tfmov dr2,@-%2\n\tfmov dr0,@-%2\n\tfschg"
        : "+r"(h), "+r"(f), "+r"(d) : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "memory");
#else
    memcpy(q->hdr, &cur.hdr, 32); memcpy(&q->ua, &fk.ua, 16);
#endif
    q->fogmask = fk.fogmask; q->rgbor = fk.rgbor; q->alut = fk.alut; q->mode = fk.mode;
    q->rz = rs_z; q->list = (uint32_t)cur.list; q->serial = cur.serial; q->textured = (uint32_t)cur.textured; q->avmin = cur.avmin;
}
/* what the strips' calls ask of cur and fk; the header, uv, fog, colour and alpha table are gs_pvr_vu_run_open's alone and stay in the record (tp_go) */
static inline void tp_set(const uint32_t list, const uint32_t serial, const uint32_t textured, const uint32_t avmin, const uint32_t mode) {
    cur.list = (int)list; cur.serial = serial; cur.textured = (int)textured; cur.avmin = avmin; fk.mode = mode;
}
/* Kept: only a state whose own list needs nothing of the scene that an earlier kept mesh would still change.  ord_bits asks whether the scene has translucent or punch-through
 * entries, so the first mesh of such a list, and one that reads the screen, are drawn at once.  Room: the unused chunks, less what the kept ones may take and TP_LEFT chunks;
 * with a mesh among them that is cut at the near plane or the window (DC_TP_CUT) TP_LEFT_CUT, for what rounding's triangles take beyond their count.  The next run asks for its
 * own room and has the lists sent for it (gs_pvr_vu_run: 0), behind the kept ones.  With the larger number for all of them no mesh was kept between 9 unused chunks and
 * the 4 at which the pool is sent: 40 to 80 % of those that could be */
#define TP_LEFT 2u
#define TP_LEFT_CUT 6u
/* zl: the mesh has depths beyond zc's range: its GS Z line at zc.qlo and zc.qhi.  Its samples are merged when it is drawn, and vu_zmerge must not refuse one then: the far
 * extreme is zc's own or lies on a kept mesh's line below its value at zc.qlo, the near one zc's or above a line's at zc.qhi, so every pair of them rises if these do */
static float tp_za, tp_zb;                           /* over the kept ones: the largest at qlo, the smallest at qhi */
__attribute__((noinline)) dc_tp_t *gs_pvr_tp_new(const uint32_t need_, const uint32_t a, const float *const zl) {
    const scn_t *const sn = &scn[cur_scn];
    if (__builtin_expect(strm_done, 0)) {            /* as gs_pvr_vu_run_open; a punch-through state's alpha table would run the kept ones */
        if ((strm_done >> cur.list & 1) && cur.pt_need) { TP_NO(5); return NULL; }
        late_tr();
    }
    const uint32_t n = dc_tp_n, ls = n ? tp_lists : 0, lb = 1u << cur.list, fr = ta_free_chunks();
    const uint32_t cut = (need_ | (n ? tp_cut : 0)) & DC_TP_CUT, left = cut ? TP_LEFT_CUT : TP_LEFT;
    const uint32_t all = (need_ & ~DC_TP_CUT) + (n ? tp_need : 0) + (ls & lb ? 0 : TA_CHUNK);   /* (each list ends in a chunk of its own) */
    if ((n == DC_TP_MAX) | (cur.reads != 0) | (a < cur.avmin)) { TP_NO(cur.reads ? 9 : 8); return NULL; }
    if (fr < left || all > (fr - left) * TA_CHUNK) { TP_NO(4); return n ? DC_TP_FULL : NULL; }
    if ((cur.list == TA_TR && !sn->tr_seen) || (cur.list == TA_PT && !sn->pt_seen)) { TP_NO(5); return NULL; }
    if (!n) { tp_za = -3.0e38f; tp_zb = 3.0e38f; }
    if (zl) {
        const float za = zl[0] > tp_za ? zl[0] : tp_za, zb = zl[1] < tp_zb ? zl[1] : tp_zb, m = 1024.0f;   /* (m: the lines' rounding) */
        if ((fk.mode != 2) | (zc.ok == 0) || !(zb > za + m && zc.zhi > za + m && zb > zc.zlo + m)) { TP_NO(6); return NULL; }
        tp_za = za; tp_zb = zb;
    }
    if (__builtin_expect(strm_done | rs_n, 0)) strm_order();   /* in the order of the draws, as with the header */
    dc_tp_t *const q = &tpq[n];
    tp_need = all; tp_cut = cut; tp_lists = ls | lb;
    tp_get(q);
    return q;
}
/* an open batch's end in parts: may it end here; its entries are the list's; the GS vertex registers behind its last vertex */
static inline __attribute__((always_inline)) uint32_t vu_plain(const dc_vu1_ta_t *const k) { return !((dc_vu1n_fb_g != dc_vu1n_fb_last) | (k->pre != 3) | (vb.npos != 0) | ((k->zf != 1.0f) & (k->d != ta_wp[cur.list])) | (dc_vu1n_fb_pfx != 0)); }
static inline __attribute__((always_inline)) void vu_take(const dc_vu1_ta_t *const k, const uint32_t l) {
    uint32_t *const d = k->d;
    ta_cnt[l] += (uint32_t)((uintptr_t)d - (uintptr_t)ta_wp[l]) >> 5; ta_wp[l] = d;
    dc_vu1_ta_sopen = 0; vb.on = 0; gs_pvr_vu_fgen = 0;
    const uint32_t nt = k->ntri;
    DC_STAT(S.verts += k->nput; S.fastv += vb.nv; S.prims += nt); frame_prims += nt;
}
static __attribute__((noinline)) void vu_regs(void) {
    const uint32_t *const f = dc_vu1n_fb_last;
    gs.s = u2f(f[0]); gs.t = u2f(f[1]); gs.q = u2f(f[2]);
    gs.r = f[4] & 255; gs.g = f[5] & 255; gs.b = f[6] & 255; gs.a = f[7] & 255; gs.fog = f[11] >> 4 & 255;
}
__attribute__((noinline)) void gs_pvr_tp_flush(void) {
    const dc_tp_t *q = tpq, *const e = q + dc_tp_n;
    const uint32_t list = (uint32_t)cur.list, serial = cur.serial, textured = (uint32_t)cur.textured, avmin = cur.avmin, mode = fk.mode, reads = cur.reads; const float rz = rs_z;                /* (a build under way may have set it: the kept ones read nothing) */
#ifndef DC_NOSTATS
    {
        dc_tp_stats_t *const t = &dc_tp_stats;
        const uint32_t pc = (uint32_t)(uintptr_t)__builtin_return_address(0);
        int i = 0;
        while (i < 15 && t->by[i].n && t->by[i].pc != pc) i++;       /* (the last place: all others) */
        t->len[dc_tp_n]++; t->by[i].pc = pc; t->by[i].n++; t->by[i].m += dc_tp_n;
    }
#endif
    dc_tp_n = 0; gs_pvr_vu_fgen = 0;
    cur.reads = 0;
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    fk_copy(k);                                      /* what all of them have */
    uint32_t *lp = NULL, regs = 0, l = 0;            /* lp: the last mesh's open strip; regs: the vertex registers are still to be written.  Nothing reads either between two meshes */
    prim_reset();                                    /* the first one's tag's PRIM */
    do {
        if (lp) { lp[0] = PVR_CMD_VERTEX_EOL; lp = NULL; }       /* the next one's */
        tp_go = q;
        tp_set(q->list, q->serial, q->textured, q->avmin, q->mode); rs_z = q->rz;
        dc_strip_go(q);
        while (q->in & DC_TP_MORE) q++;              /* (drawn with it) */
        if (++q != e) { __builtin_prefetch(q->h); __builtin_prefetch(q->K); __builtin_prefetch((const char *)q->K + 32); }     /* (while this one's end is written) */
        if (!dc_vu1_ta_sopen) { if (q != e && vn) prim_reset(); continue; }      /* (vn: a batch with a culling of its own, closed by gs_pvr_vu_cull_end) */
        if (vu_plain(k)) { l = (uint32_t)cur.list; vu_take(k, l); lp = k->last; regs = 1; }
        else {
            dc_strip_regs();
            if (regs) { vu_regs(); regs = 0; }
            dc_vu1_ta_close();
            fk_copy(k);                              /* (the close may have moved the depth fit) */
            if (q != e) prim_reset();
        }
    } while (q != e);
    tp_go = NULL;
    if (regs) { dc_strip_regs(); vu_regs(); }
    if (lp) { vn = 3; vq_list = (int)l; strip_open = 1; strip_last = lp; vq_end = ta_cnt[l]; }
    tp_set(list, serial, textured, avmin, mode); cur.reads = reads; rs_z = rz;
}
/* The batch such a run left open ends (dc_vu1_ta.h gs_pvr_vu_end), no new depth sample in it; else dc_vu1_ta_close */
__attribute__((noinline)) static void vu_close(void) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    if (!vu_plain(k)) { dc_vu1_ta_close(); return; }
    const uint32_t l = (uint32_t)cur.list;
    vu_take(k, l);
    vu_regs();
    vn = 3; vq_list = (int)l; strip_open = 1; strip_last = k->last; vq_end = ta_cnt[l];
}
void gs_pvr_vu_shut(void) __attribute__((alias("vu_close")));      /* dc_strip_s.h */
#pragma GCC pop_options
void gs_pvr_vu_cancel(void) { gs_pvr_vu_fgen = 0; vb.on = 0; }
int gs_pvr_vu_low(const uint32_t n) { return ta_free_chunks() * TA_CHUNK < n; }
int gs_pvr_vu_room(const uint32_t n) {   /* dc_vu1_ta.h; the state is built: as list_ready, which opens the header again */
    const uint32_t need = n + 16 + (tg[cur.tgt].open < 0 ? TA_CHUNK : 0);        /* gs_pvr_vu_open's */
    if (ta_free_chunks() * TA_CHUNK >= need) return 0;
    if (nscn) { gs_pvr_vu_fgen = 0; pool_short(need, 1); }
    return 1;
}
void gs_pvr_vu_cull(const uint32_t mode) {   /* dc_vu1_ta.h; a header with other culling bits is another state for list_ready */
    uint32_t *const w = (uint32_t *)&cur.hdr + 1, m = (*w & ~(uint32_t)PVR_TA_PM1_CULLING_MASK) | mode << PVR_TA_PM1_CULLING_SHIFT;
    if (*w == m) return;
    strip_end();
    *w = m; cur.serial = ++serial_ctr; gs_pvr_vu_fgen = 0;
}
/* dc_vu1_ta.h.  The rule is uv16's (ta_pack), from bounds instead of the vertices */
uint32_t gs_pvr_uv_next;
uint32_t gs_pvr_vu_uv16(const float s, const float t) {
    uint32_t *const h = (uint32_t *)&cur.hdr, c = h[0], on = 0;
    if (gs_pvr_uv_next && s < 1.0e30f && (c & 8) && !((h[3] >> 27 & 7) < 5 && h[3] >> 26 & 1))
        on = (uint32_t)(s * __builtin_fabsf(fk.ua) + __builtin_fabsf(fk.ub) <= u2f((130u - (h[2] >> 3 & 7)) << 23))
           & (uint32_t)(t * __builtin_fabsf(fk.va) + __builtin_fabsf(fk.vb) <= u2f((130u - (h[2] & 7)) << 23));
    if ((c & 1) != on) { strip_end(); h[0] = c ^ 1; cur.serial = ++serial_ctr; gs_pvr_vu_fgen = 0; }
    DC_STAT(S.uv16 += on);
    return on;
}
void gs_pvr_vu_cull_end(void) { if (dc_vu1_ta_sopen) vu_close(); if (!lserial[cur.list]) strip_end(); if (!tp_go) gs_pvr_vu_cull(PVR_CULLING_SMALL); }   /* (run_open: a strip under the culling's header is not gone on with) */
/* dc_vu1_ta.h: two states at once */
int gs_pvr_vu_mark(dc_vu1_mark_t *const m, const uint32_t a) {
    const int l = cur.list;
    m->serial = cur.serial; m->cnt = ta_cnt[l]; m->clip = cur.cr; m->l = l; m->draw = draw_ctr;
    return a >= cur.avmin && lserial[l] == cur.serial;
}
int gs_pvr_vu_two(dc_vu1_out_t *const o, const dc_vu1_mark_t *const m, dc_vu1_ta_t *const k, const uint32_t a, const uint32_t n) {
    const int l = cur.list, f = m->l;
    if (a < cur.avmin || lserial[l] != cur.serial || m->draw != draw_ctr) return 0;   /* (draw_ctr: a segment opened or resumed) */
    {   /* the new chunks that both take at most, and one: with skin_two's room (2 n + 3 chunks before the headers came) always there */
        const uint32_t q = ta_room(l), p = ta_room(f), x = f == l ? 2 * n + 1 : n, y = f == l ? 0 : n;
        if (ta_free_chunks() < (x > q ? (x - q + TA_CHUNK - 1) / TA_CHUNK : 0) + (y > p ? (y - p + TA_CHUNK - 1) / TA_CHUNK : 0) + 1) return 0;
    }
    o->l = f; o->s = m->cnt; o->n = 0;
    if (f != l) {
        if (lserial[f] != m->serial || ta_cnt[f] != m->cnt) return 0;
        o->d = ta_wp[f]; o->dend = ta_we[f]; o->i = m->cnt + ta_room(f);
        return 1;
    }
    if (m->clip != cur.cr || ta_cnt[l] != m->cnt + 1) return 0;   /* (just the second one's header came; it moves behind the first one's entries) */
    const uint32_t e = m->cnt + n + 1;
    o->n = n; o->i = (m->cnt & ~(TA_CHUNK - 1)) + TA_CHUNK;
    o->d = ta_entry(l, m->cnt); o->dend = o->d + 8 * (o->i - m->cnt);
    while (ta_cnt[l] + ta_room(l) < e) { k->d = k->dend; gs_pvr_vu_grow(k); }
    k->d = ta_wp[l] + 8 * (e - ta_cnt[l]);
    { uint32_t *const h = ta_entry(l, e - 1); const uint32_t *const w = (const uint32_t *)&cur.hdr; ta_movca(h, w[0]); for (int i = 1; i < 8; i++) h[i] = w[i]; }
    return 1;
}
void gs_pvr_vu_two_grow(dc_vu1_out_t *const o) {
    if (o->n) o->d = ta_entry(o->l, o->i);
    else { ta_commit(o->l, ta_room(o->l)); o->d = ta_grow(o->l); }   /* not NULL: gs_pvr_vu_two checked the room */
    o->dend = o->d + 8 * TA_CHUNK; o->i += TA_CHUNK;
}
void gs_pvr_vu_two_end(dc_vu1_out_t *const o, dc_vu1_ta_t *const k, const int far) {
    const int l = o->l;
    const uint32_t e = o->i - ((uint32_t)(o->dend - o->d) >> 3), c = e - o->s;
    if (!o->n) ta_commit(l, (uint32_t)(o->d - ta_wp[l]) >> 3);
    else if (c < o->n) {                              /* the run ended early: the second header and its entries move up */
        const uint32_t up = o->n - c, t = ta_cnt[l] + ((uint32_t)(k->d - ta_wp[l]) >> 3);
        ta_up(l, e, up, t);
        ta_cut(l, t - up);
        k->d = ta_wp[l]; k->dend = ta_we[l];
        VU_FGEN(vb_gate);
    }
    if ((far & (l == TA_TR ? 2 : 1)) && c) ta_far_add((uint32_t)l, o->s, e);
}
/* The next packet of a VU1 batch (fans, or strips with the same tag), after begin (or next) returned 1 and before end:
 * the kernel has overwritten k's per-packet scan fields (npos, qlo, zlo, qhi, zhi, amin, ndraw) with this packet's;
 * ntri / nput keep summing; for strips pre / last are still the previous packet's (its open strip is closed here).
 * Strips: the parser at the tag does prim_reset (strip_end: EOL on the open strip's last entry; history dropped) and
 * the same-PRIM write changes nothing; the first vertex then goes through fast_ready with a clean state (list_ready
 * unless the header is in the segment, packed_fast grows a full chunk): next does those, after every check, so a
 * refusal leaves the previous packet open for end (and the PRIM write of the following begin closes it as before).
 * The depth fit and the rest as for fans below.
 * What the parser does at this packet when nothing came between: the same tag's PRIM write is prim_reset only (no
 * state change: the fan's triangles are closed strips, its history is restarted), each drawn vertex an emit_tri
 * under the same state and header.  So: the same tag, a clean state, the alpha pre-check and room as begin, the
 * depth hazard against the batch's merged extremes (zc as the parser leaves it after the earlier packets: the
 * deferred zfit_batch at end then gives the same fit, see above; fk_z changes only non-STQ depth, and a non-STQ
 * fan has no samples), list_ready at the batch's first drawn triangle.  0: nothing changed (the entries so far are
 * committed); the caller ends the batch (end with the last joined packet) and starts this packet with begin.
 * An NLOOP 0 packet (the clipper's empty polygon) joins as a no-op (1): dc_gs_gif_stream skips an NLOOP 0 tag without
 * writing PRIM (as the GS: PRE applies only with NLOOP > 0; its gif.* scratch is rewritten at the next tag), so it
 * changes nothing the parser keeps.  end's gif / n stay those of the last joined packet WITH vertices (registers and
 * history come from it; the kernel may as well skip the call for n = 0).  n = 1, 2 (not produced by the clipper): 0.
 * Fans: what follows. */
static __attribute__((noinline)) int vu_next_full(const uint32_t *tag, dc_vu1_ta_t *k);
/* With vb_gate set the tests on dirty / gif_left / cur.ok / vb.on (and, strips, the header-in-segment test) are known:
 * the join in the full function's order (commit, depth-fit merge, the previous strip's EOL) when neither list_ready
 * nor ta_grow would run and the unused chunks cover the room; anything else, from the same state, the full function. */
static uint32_t fd_scr[4];   /* scratch for the conditional stores of gs_pvr_vu_next / gs_pvr_vu_fuse_done */
/* next's depth-fit merge when the packet's samples leave the batch's extremes (the fast path's rare case, out of
 * line): 1 merged (k and vb hold the merged extremes), 0 refused (k as it came) */
static __attribute__((noinline)) int vu_next_zm(dc_vu1_ta_t *k) {
    const float q0 = k->qlo, z0 = k->zlo, q1 = k->qhi, z1 = k->zhi;
    int ok = vb.npos ? vu_zmerge(k, 1, vb.qlo, vb.zlo, vb.qhi, vb.zhi) : vu_zmerge(k, zc.n, zc.qlo, zc.zlo, zc.qhi, zc.zhi);
    if (!ok) { k->qlo = q0; k->zlo = z0; k->qhi = q1; k->zhi = z1; VSC(n_ref); return 0; }
    vb.npos = 1; vb.qlo = k->qlo; vb.zlo = k->zlo; vb.qhi = k->qhi; vb.zhi = k->zhi;
    return 1;
}
/* The tests as values and one branch (per joined packet; the empty asm keeps GCC from splitting them again): the gate,
 * the tag, the alpha minimum, the room (= ta_free_chunks() * TA_CHUNK >= room, fan 3 n + 16, strip 2 n + 16) and, by
 * the batch kind, fan: a drawn triangle already or none in the packet / strip: header in the segment and room in the
 * chunk. Then the commit, the depth fit (inside the extremes: k takes vb's, else vu_next_zm), the previous strip's EOL
 * (strips); the two conditional stores go to a scratch word when not wanted (k's extremes are read only with
 * npos != 0; after a merge vb's equal k's). */
int gs_pvr_vu_next(const uint32_t *tag, dc_vu1_ta_t *k) {
    typedef uint32_t __attribute__((may_alias)) u32a;
    const uint32_t t0 = tag[0], n = t0 & 0x7FFF, g = vb_gate, fan = vb.fan != 0;
    const int l = cur.list;
    uint32_t *const d = k->d;
    const uint32_t room = 2 * n + 16 + (n & -fan), u = ta_used - ta_nfree, lim = ta_lim;
    const uint32_t cs = ((g & 3) == 3) & (d != ta_we[l]), cf = (vb.drawn != 0) | (k->ndraw == 0);
    uint32_t ok = (g != 0) & (n >= 3) & (((t0 ^ vb.t0) & ~0x7FFFu) == 0) & ((tag[1] ^ vb.t1) == 0) & ((tag[2] ^ vb.t2) == 0)
                  & ((tag[3] ^ vb.t3) == 0) & (k->amin >= cur.avmin) & (u < lim) & ((lim - u) * TA_CHUNK >= room)
                  & (cs ^ ((cs ^ cf) & -fan)) & !(k->qlo == 1.0f);   /* Q 1: VU_ORTHO, in the full form */
    __asm__("" : "+r"(ok));
    if (__builtin_expect(!ok, 0)) return vu_next_full(tag, k);
    ta_cnt[l] += (uint32_t)((uintptr_t)d - (uintptr_t)ta_wp[l]) >> 5;   /* ta_commit: ta_wp[l] = d */
    ta_wp[l] = d;
    uint32_t np = k->npos != 0, in = (vb.npos != 0) & !(k->qlo < vb.qlo) & !(k->qhi > vb.qhi);
    __asm__("" : "+r"(np), "+r"(in));
    if (__builtin_expect(np & !in, 0) && !vu_next_zm(k)) return 0;
    uint32_t el = !fan & (k->pre == 3) & (k->last != NULL);
    __asm__("" : "+r"(el));
    const uintptr_t mq = -(uintptr_t)np, me = -(uintptr_t)el;
    u32a *const kq = (u32a *)(((uintptr_t)&k->qlo & mq) | ((uintptr_t)fd_scr & ~mq));   /* qlo zlo qhi zhi */
    uint32_t *const e = (uint32_t *)(((uintptr_t)k->last & me) | ((uintptr_t)fd_scr & ~me));
    const u32a *const vq = (const u32a *)&vb.qlo;
    kq[0] = vq[0]; kq[1] = vq[1]; kq[2] = vq[2]; kq[3] = vq[3];
    e[0] = PVR_CMD_VERTEX_EOL;
    k->dend = ta_we[l];
    vb.nv += n; VSC(n_ok);
    return 1;
}
static __attribute__((noinline)) int vu_next_full(const uint32_t *tag, dc_vu1_ta_t *k) {
    const uint32_t n = tag[0] & 0x7FFF;
    VU_FGEN(vb_gate);
    if (!n && vb.on) { VSC(n_ok); return 1; }   /* NLOOP 0: the parser skips the tag */
    if (vb.on != 1 || n < 3 || (tag[0] & ~0x7FFFu) != vb.t0 || tag[1] != vb.t1 || tag[2] != vb.t2 || tag[3] != vb.t3
        || dirty || gif_left || !cur.ok || k->amin < cur.avmin || (k->npos && VU_ORTHO(k))) { VSC(n_ref); return 0; }   /* avmin 0: none */
    int l = cur.list;
    vu_commit(k, l);
    const uint32_t room = vb.fan ? 3 * n + 16 : 2 * n + 16;   /* as begin (the unused chunks alone: every list) */
    if (ta_free_chunks() * TA_CHUNK < room)
        for (int i = 0; i < TA_NLISTS; i++) if (!ta_avail(i, room)) { VSC(n_ref); return 0; }
    if (tg[cur.tgt].open < 0 && ta_free_chunks() * TA_CHUNK < room + TA_CHUNK) { VSC(n_ref); return 0; }   /* as begin: nothing drawn so far */
    if (k->npos) {
        if (vb.npos && !(k->qlo < vb.qlo) && !(k->qhi > vb.qhi)) {   /* inside the batch's extremes: vu_zmerge keeps vb */
            k->qlo = vb.qlo; k->zlo = vb.zlo; k->qhi = vb.qhi; k->zhi = vb.zhi;   /* and succeeds (no new solve) */
        } else {
            const float q0 = k->qlo, z0 = k->zlo, q1 = k->qhi, z1 = k->zhi;
            int ok = vb.npos ? vu_zmerge(k, 1, vb.qlo, vb.zlo, vb.qhi, vb.zhi) : vu_zmerge(k, zc.n, zc.qlo, zc.zlo, zc.qhi, zc.zhi);
            if (!ok) { k->qlo = q0; k->zlo = z0; k->qhi = q1; k->zhi = z1; VSC(n_ref); return 0; }
            vb.npos = 1; vb.qlo = k->qlo; vb.zlo = k->zlo; vb.qhi = k->qhi; vb.zhi = k->zhi;
        }
    }
    if (vb.fan) { if (!vb.drawn && k->ndraw) { list_ready(0); l = cur.list; vb.drawn = 1; } }   /* the batch's first emit_tri */
    else {   /* strip: the tag's PRIM write (prim_reset: strip_end closes the previous packet's open strip), then the
              * first vertex as begin with a clean state (fast_ready: list_ready unless the header is in; packed_fast) */
        if (k->pre == 3 && k->last) k->last[0] = PVR_CMD_VERTEX_EOL;
        if (!(cur_sgt == cur.tgt && lserial[l] == cur.serial)) { list_ready(0); l = cur.list; }
        if (!ta_room(l)) ta_grow(l);
    }
    k->d = ta_wp[l]; k->dend = ta_we[l]; k->less = &ta_less[l]; k->zf = rs_z; k->alut = fk.alut;   /* (list_ready may have changed the list: late_tr; or cut the scene) */
    vb.nv += n; VSC(n_ok);
    VU_FGEN(VB_GATE_NOW(l));
    return 1;
}
/* dc_vu1_ta.h "Fused strip packets": next's checks that need no scan, with the header in place and the packet inside
 * the current chunk (so next would neither call list_ready nor ta_grow, and d is where its entries go) */
/* the general form: any gate (the tests the gate stands for made here), the room over every list */
static __attribute__((noinline)) uint32_t *vu_fuse_full(const uint32_t *tag, dc_vu1_ta_t *k, const uint32_t n, const uint32_t need) {
    const uint32_t g = gs_pvr_vu_fgen;
    if (n < 3 || (tag[0] & ~0x7FFFu) != vb.t0 || tag[1] != vb.t1 || tag[2] != vb.t2 || tag[3] != vb.t3) return NULL;
    const int l = cur.list;
    if (__builtin_expect((g & 7) != 7, 0)) {   /* gate 7: a strip batch with VU_STQ, and the four tests below, are known */
        if (vb.fan || !VU_STQ) return NULL;
        if ((g & 3) != 3 && (vb.on != 1 || dirty || gif_left || !cur.ok
                             || !(cur_sgt == cur.tgt && lserial[l] == cur.serial))) return NULL;
    }
    vu_commit(k, l);                                /* as next: the batch's entries so far */
    k->d = ta_wp[l];
    const uint32_t room = dc_vu1_ta_fuse_room(n, need), fr = ta_free_chunks() * TA_CHUNK;
    if (fr < room)
        for (int i = 0; i < TA_NLISTS; i++) if (!ta_avail(i, room)) return NULL;
    if (ta_room(l) < need) return NULL;
    if (__builtin_expect(g < 8, 0)) VU_FGEN(g);   /* no serial (the gate was cleared): one the kernel can keep */
    gs_pvr_vu_froom = fr;
    return ta_wp[l];
}
/* Gate 7 (the usual call: ws-ta's kernels ask per joined packet): the same answer from the gate word, the batch's
 * tag, the list's pool pointers and the free-chunk count alone, in a leaf frame.  The commit is ta_commit's (entries
 * are 32 bytes: the list's write pointer becomes k->d, which is what k->d = ta_wp[l] then stores back); the room
 * over every list holds when the unused chunks alone cover it, else the general form (which commits nothing more). */
static inline __attribute__((always_inline)) uint32_t *vu_fuse_n(const uint32_t *tag, dc_vu1_ta_t *k, const uint32_t n, const uint32_t need) {
    /* (one test for the gate and the four tag words, one for the two room conditions: few branches) */
    const uint32_t x = ((gs_pvr_vu_fgen & 7) ^ 7) | ((tag[0] & ~0x7FFFu) ^ vb.t0) | (tag[1] ^ vb.t1) | (tag[2] ^ vb.t2) | (tag[3] ^ vb.t3);
    if (__builtin_expect(!x & (n >= 3), 1)) {
        const uint32_t room = dc_vu1_ta_fuse_room(n, need), u = ta_used - ta_nfree, lim = ta_lim, fr = (lim - u) * TA_CHUNK;
        if (__builtin_expect((u < lim) & (fr >= room), 1)) {   /* = ta_free_chunks() * TA_CHUNK >= room */
            const int l = cur.list;
            uint32_t *const d = k->d;
            ta_cnt[l] += (uint32_t)((uintptr_t)d - (uintptr_t)ta_wp[l]) >> 5;
            ta_wp[l] = d;
            gs_pvr_vu_froom = fr;                    /* (read only after an entry pointer) */
            return (uint32_t)((uintptr_t)ta_we[l] - (uintptr_t)d) >> 5 >= need ? d : NULL;
        }
    }
    return vu_fuse_full(tag, k, n, need);
}
uint32_t *gs_pvr_vu_fuse(const uint32_t *tag, dc_vu1_ta_t *k) { const uint32_t n = tag[0] & 0x7FFF; return vu_fuse_n(tag, k, n, n); }
/* the same with `need` entries of room in the list's current chunk (a packet whose entries are not one per vertex) */
uint32_t *gs_pvr_vu_fuse2(const uint32_t *tag, dc_vu1_ta_t *k, uint32_t need) { return vu_fuse_n(tag, k, tag[0] & 0x7FFF, need); }
static __attribute__((noinline)) int vu_fuse_done_full(dc_vu1_ta_t *k, uint32_t n);
/* the usual outcome: alpha above the minimum and no Q sample, or every sample inside the batch's extremes (the first
 * branch of the merge below); anything else: the general form, from the start. One branch (kern3, flycast: the
 * three-test form was 8 blocks / 116 cycles per fused packet, DR ~5.3 vertices a packet): the tests as values (the
 * empty asm keeps GCC from turning them back into branches), and the two conditional stores go to a scratch word
 * instead (k's extremes are only read with npos != 0, k->last only with pre == 3). */
int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n) {
    uint32_t np = k->npos != 0, ea = k->amin < cur.avmin, el = (k->pre == 3) & (k->last != NULL);
    __asm__("" : "+r"(np), "+r"(ea), "+r"(el));
    const uint32_t bad = ea | (np & ((uint32_t)!vb.npos | (k->qlo < vb.qlo) | (k->qhi > vb.qhi) | (k->qlo == 1.0f)));   /* Q 1: VU_ORTHO */
    if (__builtin_expect(bad, 0)) return vu_fuse_done_full(k, n);
    const uintptr_t mq = -(uintptr_t)np, me = -(uintptr_t)el;
    float *const kq = (float *)(((uintptr_t)&k->qlo & mq) | ((uintptr_t)fd_scr & ~mq));   /* qlo zlo qhi zhi */
    uint32_t *const e = (uint32_t *)(((uintptr_t)k->last & me) | ((uintptr_t)fd_scr & ~me));
    kq[0] = vb.qlo; kq[1] = vb.zlo; kq[2] = vb.qhi; kq[3] = vb.zhi;
    e[0] = PVR_CMD_VERTEX_EOL;                       /* the tag's prim_reset: the previous packet's strip */
    vb.nv += n; VSC(n_ok); VSC(n_fuse);
    return 1;
}
static __attribute__((noinline)) int vu_fuse_done_full(dc_vu1_ta_t *k, uint32_t n) {
    if (k->amin < cur.avmin || (k->npos && VU_ORTHO(k))) return 0;   /* avmin 0: none */
    if (k->npos) {                                  /* as next */
        if (vb.npos && !(k->qlo < vb.qlo) && !(k->qhi > vb.qhi)) {
            k->qlo = vb.qlo; k->zlo = vb.zlo; k->qhi = vb.qhi; k->zhi = vb.zhi;
        } else {
            int ok = vb.npos ? vu_zmerge(k, 1, vb.qlo, vb.zlo, vb.qhi, vb.zhi) : vu_zmerge(k, zc.n, zc.qlo, zc.zlo, zc.qhi, zc.zhi);
            if (!ok) return 0;
            vb.npos = 1; vb.qlo = k->qlo; vb.zlo = k->zlo; vb.qhi = k->qhi; vb.zhi = k->zhi;
        }
    }
    if (k->pre == 3 && k->last) k->last[0] = PVR_CMD_VERTEX_EOL;   /* the tag's prim_reset: the previous packet's strip */
    vb.nv += n; VSC(n_ok); VSC(n_fuse);
    return 1;
}
uint32_t gs_pvr_vu_more(dc_vu1_ta_t *k) {       /* ta_more for the open batch: k->d stays, k->dend is a chunk further */
    const int l = cur.list;
    if (!ta_more(l)) return 0;
    VU_FGEN(vb_gate);                               /* (as gs_pvr_vu_grow: the pool has changed) */
    k->dend = ta_we[l];
    return 1;
}
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) {
    const int l = cur.list;
    VU_FGEN(vb_gate);
    vu_commit(k, l);
    uint32_t *d = ta_grow(l);                       /* not NULL: begin checked the room */
    k->d = d; k->dend = ta_we[l];
    return d;
}
static inline void vu_last_regs(const uint32_t *gif, uint32_t n) {   /* last vertex: GS registers as the parser leaves them */
    const uint32_t *w = gif + 12 * (n - 1);
    gs.s = u2f(w[0]); gs.t = u2f(w[1]); gs.q = u2f(w[2]);
    gs.r = w[4] & 255; gs.g = w[5] & 255; gs.b = w[6] & 255; gs.a = w[7] & 255; gs.fog = (w[11] >> 4) & 255;
}
/* Fan end, out of line (the strip end keeps a small frame): fan history (vertex_kick case 5) v0, v[n-2], v[n-1],
 * converted as the parser converts them; the batch's depth-fit samples are merged in vb (zfit_batch), so none here. */
static void __attribute__((noinline)) vu_fan_end(dc_vu1_ta_t *k, const uint32_t *gif, uint32_t n, int l) {
    const int zt = cur.ztest; cur.ztest = 0;
    for (int j = 0; j < 3; j++) {
        const uint32_t *v = gif + 12 * (j ? n - 3 + j : 0);
        gs.s = u2f(v[0]); gs.t = u2f(v[1]); gs.q = u2f(v[2]);
        gs.r = v[4] & 255; gs.g = v[5] & 255; gs.b = v[6] & 255; gs.a = v[7] & 255;
        conv_vertex(&vq[j], v[8] & 0xFFFF, v[9] & 0xFFFF, (v[10] >> 4) & 0xFFFFFF, (v[11] >> 4) & 255);
    }
    cur.ztest = zt;
    vu_last_regs(gif, n);
    if (fk.mode == 2 && vb.npos) zfit_batch(vb.qlo, vb.zlo, vb.qhi, vb.zhi);   /* the batch's merged extremes */
    S.verts += k->nput; S.fastv += vb.nv; S.prims += k->ntri; frame_prims += k->ntri;   /* fastv: every vertex */
    vb.on = 0;
    vn = 3; vq_list = l;
    strip_open = 0; strip_last = NULL; vq_end = 0;
}
static inline void vu_last_regs_iv(const uint32_t *rec) {   /* the same from a vertex record (dc_vu1_ta.h: T Q S Z X Y C F) */
    const uint32_t c = rec[6];
    gs.s = u2f(rec[2]); gs.t = u2f(rec[0]); gs.q = u2f(rec[1]);
    gs.r = c & 255; gs.g = (c >> 8) & 255; gs.b = (c >> 16) & 255; gs.a = c >> 24; gs.fog = (rec[7] >> 4) & 255;
}
static inline __attribute__((always_inline)) void vu_strip_end(dc_vu1_ta_t *k, int l) {   /* a strip batch's end after the registers */
    if (fk.mode == 2 && vb.npos) zfit_batch(vb.qlo, vb.zlo, vb.qhi, vb.zhi);   /* the batch's merged extremes */
    S.verts += k->nput; S.fastv += vb.nv; S.prims += k->ntri; frame_prims += k->ntri;   /* fastv: every vertex */
    vb.on = 0;
    vn = 3; vq_list = l;
    if (k->pre == 3) { strip_open = 1; strip_last = k->last; vq_end = ta_cnt[l]; }   /* history: last 3 entries */
    else {   /* unsent prefix = the last two GS vertices (vq[0] is never read by a strip: shifted out first) */
        strip_open = 0; strip_last = NULL; vq_end = 0;
        memcpy(&vq[0], &k->pfx[0][1], sizeof(pv_t)); memcpy(&vq[1], &k->pfx[0][1], sizeof(pv_t)); memcpy(&vq[2], &k->pfx[1][1], sizeof(pv_t));
    }
}
void gs_pvr_vu_end(dc_vu1_ta_t *k, const uint32_t *gif, uint32_t n) {
    const int l = cur.list;
    gs_pvr_vu_fgen = 0;
    vu_commit(k, l);
    if (k->fan) vu_fan_end(k, gif, n, l); else
    {
        vu_last_regs(gif, n);
        vu_strip_end(k, l);
    }
#ifdef GS_PVR_PROFILE
    S.build_ns += timer_ns_gettime64() - vu_t0;
#endif
}
/* dc_vu1_ta.h: gs_pvr_vu_end for a strip batch whose last vertex comes as a record */
void gs_pvr_vu_end_iv(dc_vu1_ta_t *k, const uint32_t *rec) {
    const int l = cur.list;
    gs_pvr_vu_fgen = 0;
    vu_commit(k, l);
    vu_last_regs_iv(rec);
    vu_strip_end(k, l);
#ifdef GS_PVR_PROFILE
    S.build_ns += timer_ns_gettime64() - vu_t0;
#endif
}
/* dc_vu1_ta.h: a strip packet the kernel drops whole (no vertex drawn: every triangle ADC or outside the drawn area,
 * depth fit untouched): what the parser does with it besides drawing nothing.  The tag's PRIM write (an open strip
 * batch is ended first, as at every entry), the state build and, with a clean state, fast_ready's list header and
 * packed_fast's full-chunk grow at the first vertex (begin with ndraw 0), the last vertex in the GS vertex registers,
 * every vertex counted as a fast-path vertex; off-target: as gs_pvr_vu_begin's 2. */
void gs_pvr_vu_skip(const uint32_t *tag, const uint32_t *rec, const uint32_t (*pfx)[8]) {
    const uint32_t n = tag[0] & 0x7FFF, w1 = tag[1];
    VU_SCLOSE();
    if (gif_left || n < 3 || ((w1 >> 15) & 7) != 4 || !((w1 >> 14) & 1)) return;   /* not such a packet: nothing (the caller's contract) */
    gs_prim((w1 >> 15) & 0x7FF);             /* the tag's PRIM (PRE) */
    const int ds = dirty;
    if (ds) { strip_end(); build_state(); }         /* the first vertex_kick */
    if (!cur.ok) { vu_last_regs_iv(rec); vu_off_hist(n); return; }
    int l = cur.list;
    if (!ds) {
        if (!(cur_sgt == cur.tgt && lserial[l] == cur.serial)) { list_ready(0); l = cur.list; }
        if (!ta_room(l)) ta_grow(l);
    }
    vu_last_regs_iv(rec);
    S.fastv += n;               /* every vertex, as begin / end count a packet (a statistic: the parser's own count
                                 * for such a packet depends on where its fast path hands over to vertex_kick) */
    if (pfx) {   /* the unsent prefix (the last two vertices' entries): the strip history, as gs_pvr_vu_end with pre 2 */
        vn = 3; vq_list = l; strip_open = 0; strip_last = NULL; vq_end = 0;
        memcpy(&vq[0], &pfx[0][1], sizeof(pv_t)); memcpy(&vq[1], &pfx[0][1], sizeof(pv_t)); memcpy(&vq[2], &pfx[1][1], sizeof(pv_t));
    }
}

static inline void gif_packed(unsigned reg, uint64_t d0, uint64_t d1) {
    switch (reg) {
    case 0x0: gs_prim(d0 & 0x7FF); break;
    case 0x1: gs.r = d0 & 255; gs.g = (d0 >> 32) & 255; gs.b = d1 & 255; gs.a = (d1 >> 32) & 255; break;
    case 0x2: { uint32_t sb = (uint32_t)d0, tb = (uint32_t)(d0 >> 32), qb = (uint32_t)d1; gs.s = u2f(sb); gs.t = u2f(tb); gs.q = u2f(qb); } break;
    case 0x3: gs.u = d0 & 0x3FFF; gs.v = (d0 >> 32) & 0x3FFF; break;
    case 0x4: case 0xC: gs.fog = (d1 >> 36) & 255; vertex_kick(d0 & 0xFFFF, (d0 >> 32) & 0xFFFF, (d1 >> 4) & 0xFFFFFF, gs.fog, reg == 4 && !((d1 >> 47) & 1)); break;
    case 0x5: case 0xD: vertex_kick(d0 & 0xFFFF, (d0 >> 32) & 0xFFFF, (uint32_t)d1, gs.fog, reg == 5 && !((d1 >> 47) & 1)); break;
    case 0x6: case 0x7: case 0x8: case 0x9: gs_write_ad(reg, d0); break;   /* SETR registers: unchanged value = no-op */
    case 0xA: gs.fog = (d1 >> 36) & 255; break;
    case 0xE: gs_write_ad(d1 & 0xFF, d0); break;
    default: break;
    }
}
static void gif_list(unsigned reg, uint64_t w) {
    if (reg == 0xE || reg == 0xF) return;
    gs_write_ad(reg, w);
}

/* GS_PVR_PROFILE (dev): per-packet time into S.build_ns ("frame: gif N us"); off, two timer reads per packet saved and
 * the field reads 0 (the loading screen sent ~60 packets per frame).
 * The parser position (gif_left, gif.ri) stays in locals for the whole call, written back at the end: no handler reads
 * it (gs_pvr_vu_* read gif_left, only from the VU1 kernels, never from inside a GS write). */
static void gif_layout(uint64_t t1, uint32_t flg, uint32_t nreg) {   /* a tag with another register layout than the last */
    gif.flg = (uint8_t)flg; gif.nreg = (uint8_t)nreg; gif.regs = t1; gif.fast = 0;
    { uint32_t lo = (uint32_t)t1, hi = (uint32_t)(t1 >> 32); for (unsigned k = 0; k < nreg; k++) gif.rid[k] = (k < 8 ? lo >> (4 * k) : hi >> (4 * (k - 8))) & 15; }
    if (flg == 0 && nreg >= 2 && nreg <= 4) {
        unsigned last = gif.rid[nreg - 1], ok = last == 4 || last == 5;
        for (unsigned k = 0; k + 1 < nreg; k++) { unsigned r = gif.rid[k]; if (!(r == 1 || r == 2 || r == 3 || r == 0xA)) ok = 0; }
        gif.fast = ok;   /* fast-path layout key: register ids before XYZ, NREG, XYZF */
        gif.key = (uint32_t)(t1 & ((1u << (4 * (nreg - 1))) - 1)) | (nreg << 12) | ((last == 4) << 16);
    }
}
static __attribute__((noinline)) void gif_stream_full(const uint64_t *p, uint32_t qwc);
/* Front door: the state / upload packets (per material: an A+D tag with its registers, an IMAGE tag, its data in the
 * same or the next packet) without the parser's frame (vertex fast paths: ~20 saved registers per call).  Each step
 * does what the parser does there:
 *  - the rest of an IMAGE tag's data at the start of the packet: the parser's FLG 2 branch (xfer_feed, left);
 *  - an A+D-only tag whole inside the packet: the parser's A+D branch (PRE's PRIM write, the register writes, layout
 *    of the previous tag kept);
 *  - an IMAGE tag: the tag's layout update, then the data in the packet to xfer_feed in one piece (none: no call), the
 *    rest left for the next packet.
 * ri is 0 after a tag (set at the tag, advanced by neither kind) and untouched by IMAGE data.  Anything else (another
 * kind of tag, NLOOP 0, an A+D tag ending beyond the packet, a packet starting inside a PACKED / REGLIST tag) goes to
 * the parser with the rest of the packet, from the state the parser would have there.
 * gif_front_ok: the packet starts with one of the three (a vertex packet pays these few tests, no frame). */
static inline int gif_front_ok(const uint64_t *p, uint32_t qwc) {
    if (gif_left) return gif.flg == 2;
    const uint32_t t0h = ((const uint32_t *)p)[1], nloop = ((const uint32_t *)p)[0] & 0x7FFF, flg = (t0h >> 26) & 3;
    if (!nloop) return 0;
    return flg == 2 || (flg == 0 && (t0h >> 28) == 1 && (((const uint32_t *)p)[2] & 15) == 0xE && nloop < qwc);
}
static __attribute__((noinline)) void gif_front(const uint64_t *p, uint32_t qwc) {
#ifdef GS_PVR_PROFILE
    const uint64_t tp0 = DC_STAT_NS();
#endif
    if (gif_left && gif.flg == 2 && qwc) {
        const uint32_t left = gif_left, n = left < qwc ? left : qwc;
        xfer_feed(p, n * 16);
        p += 2 * n; qwc -= n; gif_left = left - n;
    }
    if (!gif_left && qwc) {
        const uint32_t q0 = qwc;
        do {
            const uint32_t t0l = ((const uint32_t *)p)[0], t0h = ((const uint32_t *)p)[1], nloop = t0l & 0x7FFF;
            const uint32_t flg = (t0h >> 26) & 3;
            if (!nloop) break;
            if (flg == 0 && (t0h >> 28) == 1 && (((const uint32_t *)p)[2] & 15) == 0xE) {
                if (nloop >= qwc) break;
                if ((t0h >> 14) & 1) gs_prim((t0h >> 15) & 0x7FF);
                p += 2;
                for (const uint64_t *e = p + 2 * nloop; p != e; p += 2) gs_write_ad(((const uint32_t *)p)[2] & 0xFF, p[0]);
                qwc -= nloop + 1;
            } else if (flg == 2) {
                const uint64_t t1 = p[1];
                uint32_t nreg = t0h >> 28;
                if (!nreg) nreg = 16;
                if (t1 != gif.regs || flg != gif.flg || nreg != gif.nreg) gif_layout(t1, flg, nreg);
                const uint32_t n = nloop < qwc - 1 ? nloop : qwc - 1;
                if (n) xfer_feed(p + 2, n * 16);
                p += 2 * (n + 1); qwc -= n + 1;
                gif_left = nloop - n;                    /* > 0: the packet ends here */
            } else break;
        } while (qwc);
        if (qwc != q0) gif.ri = 0;
    }
#ifdef GS_PVR_PROFILE
    S.build_ns += timer_ns_gettime64() - tp0;
#endif
    if (qwc) gif_stream_full(p, qwc);
}
/* First the commonest packet: an A+D tag without PRE, whole inside the packet and mostly all of it (a material's registers, the fog
 * colour, TEXFLUSH; an upload's header): gif_front's step for it without its frame. The rest of an IMAGE tag's data
 * goes to xfer_feed from here too. Anything else, and whatever follows, goes on as before. */
/* A PRMODE write alone (dc_vu1.c note_init), as a packet of it: the same value again changes nothing, and an open strip batch goes on.  0: inside a GIF tag */
int gs_pvr_prmode(const uint32_t v) {
    if (gif_left) return 0;
    if (gs.prmode == (v & 0x7FF)) return 1;
    VU_SCLOSE1();
    SETR(gs.prmode, v & 0x7FF); gif.ri = 0;
    return 1;
}
/* A register record (dc_gspacket.c gp_rec): value lo | bits 32-39 of it in rec << 32 to register rec & 0xFF, with bit 8 to the next one too: what the
 * packet of these A+D writes does.  Values that are there already change nothing, and an open strip batch goes on (as gs_pvr_prmode): most of them */
static __attribute__((noinline)) void regs_new(const uint32_t lo, const uint32_t hi, const uint32_t r, const uint32_t n) {
    const uint64_t v = (uint64_t)hi << 32 | lo;
    if (gif_left) {                                     /* inside a GIF tag: the packet */
        const uint64_t p[6] = { 0x1000000000008000ull | n, 0xE, v, r, v, r + 1 };
        dc_gs_gif_stream(p, n + 1);
        return;
    }
    VU_SCLOSE1();
    gif.ri = 0;
    gs_write_ad(r, v);
    if (n > 1) gs_write_ad(r + 1, v);
}
typedef uint32_t __attribute__((may_alias)) rec32;
void gs_pvr_regs(const uint32_t lo, const uint32_t rec) {
    const uint32_t hi = rec >> 16 & 0xFF, g = gw_reg[rec & 0xFF];
    if (__builtin_expect(!gif_left, 1)) {
        if (g == GW_NOP && !(rec >> 8 & 1)) return;
        const rec32 *const w = (const rec32 *)&gs + 2 * ((g & (GW_CALL - 1)) - 1);
        if (g - 1 < GW_NOP - 1 && w[0] == lo && w[1] == hi) {
            if (!(rec >> 8 & 1)) return;
            const uint32_t g1 = gw_reg[(rec & 0xFF) + 1];
            const rec32 *const w1 = (const rec32 *)&gs + 2 * ((g1 & (GW_CALL - 1)) - 1);
            if (g1 - 1 < GW_NOP - 1 && w1[0] == lo && w1[1] == hi) return;
        }
    }
    regs_new(lo, hi, rec & 0xFF, 1 + (rec >> 8 & 1));
}
/* the same for one register and all 64 bits (TEX0: the commonest change) */
void gs_pvr_reg(const uint32_t lo, const uint32_t hi, const uint32_t r) { regs_new(lo, hi, r, 1); }
/* Registers that change together (GP_REGS_CODE): what the records of each of them do, with one look at an open batch and `dirty` once */
const uint32_t *gs_pvr_regset(uint32_t p, const uint32_t *w0) {
    static const uint8_t reg[GP_REGS + 1] = { 0x06, 0x08, 0x14, 0x3B, 0x42, 0x47, 0x4E, 0x3D, 0x1A, 0x48, 0x4F, 0x07, 0x09, 0x15, 0x43, 0x18, 0x19, 0x40, 0x41, 0x4C, 0x4D, 0x1B };   /* GP_REG_AT */
    const rec32 *w = (const rec32 *)w0;
    const uint8_t *r = reg;
    uint32_t shut = 0;
    for (; p; p >>= 1, r++) if (p & 1) {
        const uint32_t lo = w[0], hi = w[1], g = gw_reg[*r], i = (g & (GW_CALL - 1)) - 1;
        rec32 *const q = (rec32 *)&gs + 2 * i;
        w += 2;
        if (__builtin_expect(gif_left, 0)) { regs_new(lo, hi, *r, 1); continue; }       /* inside a GIF tag: packets */
        if (!((q[0] ^ lo) | (q[1] ^ hi))) continue;
        if (!shut) { VU_SCLOSE1(); gif.ri = 0; shut = 1; }
        if (__builtin_expect(g & GW_CALL, 0)) { gs_write_ad(*r, (uint64_t)hi << 32 | lo); continue; }
        if (!(g & GW_PLAIN)) {                                                          /* gw_set */
            if (__builtin_expect(pt_lock, 0)) { gw_set((uint64_t *)&gs + i, (uint64_t)hi << 32 | lo); continue; }
            const uint32_t b = 2u << i, d = dirty;
            rec32 *const o = (rec32 *)&gw_was[i];
            if (!(d & b)) { o[0] = q[0]; o[1] = q[1]; dirty = d | b; }
            else if (!((o[0] ^ lo) | (o[1] ^ hi))) dirty = d & ~b;
        }
        q[0] = lo; q[1] = hi;
    }
    return (const uint32_t *)w;
}
#ifndef DC_NOSTATS
/* Test builds: the registers `which` as dc_gspacket.c believes they are, summed; they are what left-out packets counted on */
void gs_pvr_kept(const uint32_t sum, const uint32_t which) {
    static const uint8_t at[0x50] = GP_REG_AT;
    static uint32_t bad;
    uint8_t reg[GP_REGS]; uint32_t x = 0;
    for (uint32_t r = 0; r < 0x50; r++) if (at[r]) reg[at[r] - 1] = (uint8_t)r;
    for (uint32_t i = 0; i < GP_REGS; i++) if (which >> i & 1) {
        const uint64_t v = ((const uint64_t *)&gs)[(gw_reg[reg[i]] & (GW_CALL - 1)) - 1];
        x = GP_SUM(x, (uint32_t)v, (uint32_t)(v >> 32));
    }
    if (x != sum && bad++ < 8) printf("GS-GUARD register left out: kept %06x sum %08x, GS %08x\n", (unsigned)which, (unsigned)sum, (unsigned)x);
}
#endif
const uint32_t *gs_pvr_mesh_regs(const uint32_t *const e) {
    const uint32_t *w = gs_pvr_regset(e[0] & 0x7FFFFFFF, e + 2);
#ifndef DC_NOSTATS
    if (e[0] >> 31) { gs_pvr_kept(w[1], w[0]); w += 2; }
#endif
    return w;
}
/* p: a tag, none open.  A quad's (quad_run) in the last tag's layout: what gif_stream_full does for it, without its frame.  Returns the qwords
 * taken; 0: nothing is written, and the parser may do it all again (the same PRIM only ends the strip, the state is built). */
static __attribute__((noinline)) uint32_t quad_tag(const uint64_t *p, uint32_t qwc) {
    const uint32_t *const w = (const uint32_t *)p;
    if (((w[0] & 0x7FFF) ^ 4) | ((w[1] & 0xFC03C000u) ^ 0x30024000u) | (uint32_t)(qwc < 13) | (gif.key ^ QUAD_KEY) | (uint32_t)gif.flg) return 0;   /* PACKED, NREG 3, PRE, a strip */
    if (p[1] != gif.regs || !gif.fast) return 0;
    gs_prim((w[1] >> 15) & 0x7FF);
    if (fast_ready(p + 2, 4) <= 0) return 0;
    const uint32_t n = 13 * quad_run(w + 4, qwc - 1);
    if (n) gif.ri = 0;
    return n;
}
void dc_gs_gif_stream(const uint64_t *p, uint32_t qwc) {
    VU_SCLOSE1();
    if (!qwc) return;
next:
    if (!gif_left) {
        const uint32_t *w = (const uint32_t *)p;
        uint32_t n = w[0] & 0x7FFF;
        if ((((w[1] & 0xFC004000u) ^ 0x10000000u) | ((w[2] & 15) ^ 0xE)) == 0 && n - 1 < qwc - 1) {   /* 0 < n < qwc */
            qwc -= n + 1;
            do { p += 2; __builtin_prefetch(p + 4); gs_write_ad(((const uint32_t *)p)[2] & 0xFF, p[0]); } while (--n);
            gif.ri = 0;
            if (!qwc) return;
            p += 2;
        }
    } else if (gif.flg == 2) {   /* the rest of an IMAGE tag's data (gif_front's first step); what follows: its tag loop */
        DC_TP_SYNC();
        const uint32_t left = gif_left, n = left < qwc ? left : qwc;
        xfer_feed(p, n * 16);
        gif_left = left - n;
        if (n == qwc) return;
        gif_front(p + 2 * n, qwc - n);
        return;
    }
    DC_TP_SYNC();
    if (gif_front_ok(p, qwc)) { gif_front(p, qwc); return; }
    if (!gif_left) {
        const uint32_t n = quad_tag(p, qwc);
        if (n) { p += 2 * n; qwc -= n; if (qwc) goto next; return; }
    }
    gif_stream_full(p, qwc);
}
#pragma GCC push_options
#pragma GCC optimize("O2")
#include "gs_pvr_run.h"
#pragma GCC pop_options
#ifdef GS_PVR_RUN_CHECK
#include "gs_pvr_runchk.h"
#endif
static __attribute__((noinline)) void gif_stream_full(const uint64_t *p, uint32_t qwc) {
#ifdef GS_PVR_PROFILE
    uint64_t t0 = DC_STAT_NS();
#endif
    uint32_t left = gif_left, ri = gif.ri;
    const uint64_t *vt = NULL;                  /* the data of the last tag read here */
    while (qwc) {
        if (!left) {
            const uint64_t t1 = p[1];
            const uint32_t t0l = ((const uint32_t *)p)[0], t0h = ((const uint32_t *)p)[1];
            const uint32_t nloop = t0l & 0x7FFF, flg = (t0h >> 26) & 3, pre = (t0h >> 14) & 1, prim = (t0h >> 15) & 0x7FF;
            uint32_t nreg = t0h >> 28;
            p += 2; qwc--;
            if (!nreg) nreg = 16;
            ri = 0;
            if (flg == 0 && nreg == 1 && ((uint32_t)t1 & 15) == 0xE && nloop) {
                /* A+D only: its register writes here, the same as the PACKED loop's (gif_packed 0xE per quadword);
                 * the layout of the previous tag stays, so the vertex tag after its A+D state tag decodes none (with
                 * a previous layout of A+D only the PACKED loop would keep it the same) */
                if (pre) gs_prim(prim);
                const uint32_t n = nloop < qwc ? nloop : qwc;
                qwc -= n;
                for (const uint64_t *e = p + 2 * n; p != e; p += 2) gs_write_ad(((const uint32_t *)p)[2] & 0xFF, p[0]);
                if ((left = nloop - n)) {   /* the packet ends inside the tag: the rest through the PACKED loop */
                    gif.flg = 0; gif.nreg = 1; gif.regs = t1; gif.fast = 0; gif.rid[0] = 0xE;
                }
                continue;
            }
            if (t1 != gif.regs || flg != gif.flg || nreg != gif.nreg) gif_layout(t1, flg, nreg);   /* else the previous tag's: kept */
            if (!nloop) continue;
            if (pre && flg < 2) gs_prim(prim);
            if (flg == 0) left = nloop * nreg;
            else if (flg == 1) { gif.words = nloop * nreg; left = (gif.words + 1) / 2; }
            else left = nloop;
            vt = p;
            continue;
        }
        const uint32_t flg = gif.flg;
        if (flg == 0) {
            const uint32_t nreg = gif.nreg, fast = gif.fast;
            while (qwc && left) {
                if (fast && ri == 0) {
                    /* whole groups: x / nreg for the fast layouts' nreg 2..4; x <= NLOOP * NREG < 2^19, and the
                     * multiply by ceil(2^32 / 3) is exact below 2^31 */
                    const uint32_t x = left < qwc ? left : qwc;
                    const uint32_t avail = nreg == 3 ? (uint32_t)(((uint64_t)x * 0x55555556u) >> 32) : x >> (nreg >> 1);
                    int fr;
                    if (avail && (fr = fast_ready(p, avail))) {
                        if (fr > 0) {
                            if (gif.key == QUAD_KEY && p == vt && qwc >= 12 && (gs.prim & 7) == 4) {
                                const uint32_t nq = 13 * quad_run((const uint32_t *)p, qwc);
                                if (nq) { p += 2 * (nq - 1); qwc -= nq - 1; left = 0; continue; }
                            }
#ifdef GS_PVR_PROFILE
                            uint64_t tf0 = timer_ns_gettime64();
#endif
                            uint32_t n = packed_fast(p, avail), nq = n * nreg;
#ifdef GS_PVR_PROFILE
                            S.fast_ns += timer_ns_gettime64() - tf0;
#endif
                            p += 2 * nq; qwc -= nq; left -= nq;
                            if (n == avail || !qwc || !left) continue;
                        } else {
                            /* off-target: the registers of the skipped groups are overwritten by the last one, which
                             * goes through the generic path below */
                            const uint32_t k = avail - 1, nq = k * nreg;
                            off_run(gs.prim & 7, k);
                            p += 2 * nq; qwc -= nq; left -= nq;
                        }
                    }
                }
                const unsigned reg = gif.rid[ri];
                if (++ri == nreg) ri = 0;
                left--;
                gif_packed(reg, p[0], p[1]);
                p += 2; qwc--;
            }
        } else if (flg == 1) {
            const uint32_t nreg = gif.nreg;
            while (qwc && left) {
                for (int k = 0; k < 2 && gif.words; k++) {
                    gif_list(gif.rid[ri], p[k]); gif.words--;
                    if (++ri == nreg) ri = 0;
                }
                p += 2; qwc--; left--;
            }
        } else {
            uint32_t n = left < qwc ? left : qwc;
            if (flg == 2) xfer_feed(p, n * 16);
            p += n * 2; qwc -= n; left -= n;
        }
    }
    gif_left = left; gif.ri = (uint8_t)ri;
#ifdef GS_PVR_PROFILE
    S.build_ns += timer_ns_gettime64() - t0;
#endif
}

/* ---------------- frame / scene ---------------- */
#define U_(x) ((unsigned)(x))
void dc_gs_pvr_report(void) {
    VU_SCLOSE();
#ifndef DC_NOSTATS
    pd_sync();
    dc_texchk_report();
    pvr_stats_t st; pvr_get_stats(&st);
    ta_peak_report();
    printf("GS-PVR: frames %u prims %u verts %u (fast %u, %u us) | entries op %u pt %u tr %u ovf %u | scenes %u (rtt %u, bgcopy %u, flat bg %u, clear-only %u) promoted %u zfit %u | "
           "drop off-target %u no-tex %u | upl %u (%u B) baked %u hits %u pal new %u hit %u | "
           "VRAM tex %u (peak %u) rtt %u (peak %u) deferred %u evict %u (%u B) fail %u (short %u kos %u) free %u | "
           "frame: gif %u us, TA wait %u us submit %u us (%u B, %u xfers, %s), PVR render %u us | "
           "pvrtex xfers %u (%u B, hash %u us) tex %u clut %u miss %u (view %u clut %u) pal steal %u full %u dma %u sq %u (%u B, %u us) | "
           "pvn %u (%u B, %u us) stub %u bad %u vram %u fail %u reuse %u (%u B) park %u drop %u | "
           "TA pool %u KiB (frame %u, peak %u) flush scn %u pool %u (and %u between scenes; split strips %u) | stream: spills %u scenes %u (%u KiB) present %u, scene peak %u B (vbuf %u, used max %u) zq wait %u force %u, flush vram %u opb %u, captures in place (own source) %u, no VRAM: into one it samples / another target's %u, scenes lost %u, largest cut frame %u KiB, pack %u us (%u entries), pointers %u us (looked %u, near chunks alone %u), opaque after its list's end %u states (punch-through behind them %u times), strips before a clip change %u, new lists in the scene %u times, cuts for the vertex buffer %u, other lists into the translucent one from a point on %u (%u punch-through states), headers with 16-bit texture coordinates %u | "
           "alpha test -> OP %u states, PT kept %u, PT lock %u, T4 baked %u | DISPFB writes %u chg %u tick %u, empty flips %u, skipped %u, local->local %u | "
           "tables: upl live %u peak %u (hi %u, max %u) views live %u peak %u (n %u, max %u) rc live %u peak %u (max %u) ovf %u us repl %u fp memo %u\n",
           S.frames, S.prims, S.verts, S.fastv, U_(S.fast_ns / 1000), U_(gs_pvr_stats.entries[0]), U_(gs_pvr_stats.entries[1]), U_(gs_pvr_stats.entries[2]), U_(ta_ovf),
           S.scenes, S.rtt_scenes, S.bgcopy, S.flat_bg, S.clear_only, S.promoted, S.zfit, S.off_target, S.no_tex,
           S.uploads, S.upl_bytes, S.baked, S.hits, S.pal_new, S.pal_hit,
           U_(vram_tex), U_(vram_tex_peak), U_(vram_rtt), U_(vram_rtt_peak), U_(vram_zq), S.evict, S.evict_bytes, S.vram_fail, S.vram_short, S.vram_kos, U_(pvr_mem_available()),
           U_(gs_pvr_stats.gif_ns / 1000), U_(ta_last.wait_ns / 1000), U_(ta_last.submit_ns / 1000),
           U_(ta_last.bytes), U_(ta_last.xfers), ta_mode == TA_SUBMIT_DMA ? "dma" : "sq", U_(st.rnd_last_time / 1000),
           U_(TS.xfers), U_(TS.xfer_bytes), U_(TS.hash_ns / 1000), U_(TS.tex_hit), U_(TS.clut_hit), U_(TS.miss), U_(TS.miss_view), U_(TS.miss_clut),
           U_(TS.pal_steal), U_(TS.pal_full), U_(TS.dma), U_(TS.sq), U_(TS.upload_bytes), U_(TS.upload_ns / 1000),
           U_(TS.inl), U_(TS.inl_bytes), U_(TS.inl_ns / 1000), U_(TS.inl_stub), U_(TS.inl_bad), U_(TS.inl_vram), U_(TS.inl_fail),
           U_(TS.inl_reuse), U_(TS.inl_reuse_bytes), U_(TS.inl_park), U_(TS.inl_drop),
           U_(TA_NCHUNKS * TA_CHUNK * 32 / 1024), U_(ta_last.chunks * TA_CHUNK * 32 / 1024), U_(ta_peak * TA_CHUNK * 32 / 1024),
           S.flush_scn, S.flush_pool, S.flush_done, S.flush_split, S.spills, S.strm_scenes, S.strm_kib, S.present, U_(ta_last.scene_peak), U_(DC_GS_PVR_VBUF), U_(st.vtx_buffer_used_max), S.zq_wait, S.zq_force, S.flush_vram, S.flush_opb, U_(gs_pvr_stats.cap_own), U_(gs_pvr_stats.cap_other), U_(gs_pvr_stats.cap_lost), S.cut_kib, U_(S.pack_ns / 1000), U_(S.pack_n), U_(S.opb_ns / 1000), U_(S.opb_look), U_(S.opb_near), S.late, S.raise, S.clip_n, S.passes, S.flush_vb, S.shut, S.late_pt, S.uv16,
           S.pt_op, S.pt_keep, S.pt_lock, S.t4baked, S.dispfb_w, S.dispfb_chg, S.dispfb_tick, S.flip_empty, S.fskip, S.l2l,
           U_(nus), U_(upl_peak), U_(upl_hi_peak), U_(UPL_MAX), U_(view_live), U_(view_peak), U_(nviews), U_(VIEW_MAX),
           U_(rc_live), U_(rc_peak), U_(RC_MAX), U_(rc_ovf), U_(us_repl), U_(fpm_hit));
    printf("GS-PVR UPL: texture uploads kept in place %u, swapped with a parked copy %u, loaded %u = first %u (%u B) + dropped: table full %u (%u B) "
           "age %u (%u B) vram %u (%u B), %u us | CLUT kept %u, swapped with a kept copy %u, copied %u (%u B) | parked copies given back: full %u age %u vram %u, peak %u of %u (%u B) | %u of the uploads in skipped frames | display scenes %u, mean %u max %u TA entries, copies of an earlier frame's picture %u\n",
           U_(uc.same), U_(uc.swap), U_(uc.load[0] + uc.load[1] + uc.load[2] + uc.load[3]), U_(uc.load[PF_N]), U_(uc.load_b[PF_N]),
           U_(uc.load[PF_FULL]), U_(uc.load_b[PF_FULL]), U_(uc.load[PF_AGE]), U_(uc.load_b[PF_AGE]), U_(uc.load[PF_VRAM]), U_(uc.load_b[PF_VRAM]),
           U_(uc.ld_us), U_(uc.clut), U_(uc.cswap), U_(uc.ccopy), U_(uc.ccopy_b), U_(uc.drop[PF_FULL]), U_(uc.drop[PF_AGE]), U_(uc.drop[PF_VRAM]), U_(uc.npk), U_(PARK_MAX), U_(uc.pkb), U_(uc.skup), U_(uc.dsp),
           U_(uc.dsp ? uc.dsp_n / uc.dsp : 0), U_(uc.dsp_max), U_(uc.dsp_old));
    printf("GS-PVR FOG: runs with the table's %u, with the vertices' %u\n", S.fog_t, S.fog_v);
    printf("GS-PVR SET: upload packets taken whole %u (%u transfers, %u put back), by transfer %u, other form %u, sets made %u ended %u (record wanted elsewhere %u) moved %u, known %u (%u compared, known packets differ %u), views by note %u, packets put off %u, looks %u, uploads asleep %u peak %u, slots %u, CLUT bytes asleep %u\n",
           U_(rc_s.run), U_(rc_s.xfer), U_(rc_s.wake), U_(rc_s.no), U_(rc_s.other), U_(rc_s.made), U_(rc_s.lost), U_(rc_s.steal), U_(rc_s.move), U_(rc_s.known), U_(rc_s.kcmp), U_(rc_s.kbad), U_(rc_s.tv), U_(rc_s.put), U_(rc_s.sync), U_(rc_s.nz), U_(rc_s.nz_peak), U_(upl_hi), U_(rs_clut()));
#ifdef GS_PVR_RUN_CHECK
    printf("GS-PVR SETCHK: %u packets, %u transfers compared, %u uploads' data compared, %u views, %u differences\n", U_(ck.run), U_(ck.xfer), U_(ck.data), U_(ck.view), U_(ck.bad));
#endif
    uc.npk = uc.pkb = uc.dsp = uc.dsp_n = uc.dsp_max = 0;   /* peaks per report window */
    if (dc_pvrmem_report) dc_pvrmem_report();   /* VRAM allocator: use, holes, window peaks, refusals */
    dc_gfx_report();
#ifdef GS_PVR_VUSTATS
    printf("GS-PVR VU: begin refused tag %u room %u zhazard %u off-target %u amin %u | begin strip %u fan %u, dirty at begin "
           "strip %u fan %u | next joined %u (fused %u) refused %u\n",
           VS.r_tag, VS.r_room, VS.r_zhaz, VS.r_off, VS.r_amin, VS.b_strip, VS.b_fan, VS.d_strip, VS.d_fan, VS.n_ok, VS.n_fuse,
           VS.n_ref);
#endif
#endif /* !DC_NOSTATS */
}

/* Textures in VRAM: their address as a TCW has it, the low word of the record hash of their upload (title_cells.h). */
int gs_pvr_tex_keys(uint32_t (*out)[2], int max) {
    int n = 0;
    for (int i = 0; i < npv && n < max; i++) {
        const view_t *const V = &views[i];
        if (V->state != 1 || V->upl < 0 || !V->vram) continue;
        out[n][0] = ((uint32_t)(uintptr_t)((uint8_t *)V->vram + V->toff) & 0x7FFFFF) >> 3; out[n++][1] = (uint32_t)upl[V->upl].id;
    }
    return n;
}
static int scene_cmp_order(const void *a, const void *b) { return scn[*(const int *)a].order - scn[*(const int *)b].order; }
/* Submit the sealed scenes of the batch in seal order. Returns 1 when one went to the framebuffer. */
static int batch_submit(void) {
    int ord[SCN_MAX], n = 0, on_screen = 0;
    PVR_SET(PVR_TEXTURE_MODULO, SCR_STRIDE / 32);   /* captures' stride (every frame: a PVR re-init by another user resets it) */
    ta_fogcol = 0xFF000000u | (uint32_t)(gs.fogcol & 0xFFFFFF);
    for (int si = 0; si < nscn; si++) if (!scn[si].drop && scn[si].order > 0 && !scn[si].sent) ord[n++] = si;
    qsort(ord, n, sizeof ord[0], scene_cmp_order);
    for (int k = 0; k < n; k++) {
        int si = ord[k];
        ta_seg_t sg[SEG_MAX]; int ns = 0;
        for (int j = 0; j < nseg; j++) if (seg_scn[j] == si) sg[ns++] = segs[j];
        tgt_t *T = &tg[scn[si].tgt];
        end_clips(&scn[si]);
        if (scn[si].to_fb) { ta_scene(NULL, 0, 0, 0, sg, ns); on_screen = 1; }
        else { ta_scene(*tgt_bufp(T, scn[si].dst), scn_w(&scn[si]), T->ph, scn_pitch(&scn[si]), sg, ns); S.rtt_scenes++; }
        S.scenes++; S.frame_scenes++;
    }
    return on_screen;
}
static void batch_reset(void) {
    if (strm >= 0) { printf("GS-PVR: internal: streamed scene left open\n"); strm_close(); }
    nscn = 0; nseg = 0; cur_seg = cur_scn = cur_sgt = -1;
    for (int i = 0; i < TGT_MAX; i++) tg[i].open = -1;
    memset(lserial, 0, sizeof lserial);
    late_end();
}
/* Mid-frame flush when the scene / segment tables (pool = 0) or the TA pool (pool = 1) cannot take the next primitive:
 * every open scene is sealed as a capture of its target (render to texture), the batch is submitted and the pool
 * reset; drawing goes on in new scenes that start from those captures (emit_bg), so nothing is dropped and the
 * draw order is kept. The depth buffer does not carry over (the capture is colour only) but for the depth-only masks
 * (ta_zkeep). The flip keeps its rule:
 * the displayed target's capture goes to the framebuffer at the next DISPFB change. Typical cause: a game phase that
 * draws without changing DISPFB (front-buffer drawing during loading, docs/PVR.md); the first flush of each kind
 * prints the DISPFB / flip counters. */
static int flushing;   /* inside batch_flush (scenes being sealed / submitted) */
static void batch_flush(int why) {   /* why: 0 scene / segment table full, 1 TA pool, 2 VRAM (vram_drain) */
    static uint8_t said[4];
    static const char *const what[4] = { "scene table full", "TA pool full", "VRAM full", "TA pool full of finished scenes" };
    if (why == 1) {   /* 3: no scene is open (the next one needs the room of those sealed): they are submitted, none is cut */
        why = 3;
        for (int si = 0; si < nscn; si++) if (scn[si].order == 0) why = 1;
    }
    if (!said[why]) {
        said[why] = 1;
        printf("GS-PVR: %s after %d scenes / %d segments / %u TA KiB since the last flip (DISPFB writes %u, FBP changes %u, "
               "flips %u, empty flips %u): flushing mid-frame\n", what[why], nscn, nseg,
               (unsigned)(ta_used * TA_CHUNK * 32 / 1024), S.dispfb_w, S.dispfb_chg, S.frames, S.flip_empty);
    }
    if (why == 2) S.flush_vram++; else if (why == 3) S.flush_done++; else if (why) S.flush_pool++; else S.flush_scn++;
    flushing = 1;
    strip_end(); vq_sync();
    seg_close();
    /* In the order they were begun: a scene that samples a picture goes before the one that goes on from it, which may
     * then render over it. No buffer for the displayed target's scene (no VRAM): it stays open and gets one after the
     * others are sealed, if there is any. */
    int late = -1;
    for (int si = 0; si < nscn; si++)
        if (scn[si].order == 0 && !scene_seal(si, 0, tg[scn[si].tgt].fbp == gs.disp_fbp)) late = si;
    if (late >= 0) scene_seal(late, 0, 0);
    batch_submit();
    ta_flush();
    batch_reset();
    zcarry = 1;
    flushing = 0;
}
/* A texture does not fit in VRAM and deferred frees would make room, but they wait for frames to retire (frame
 * clock, retired()): the texture-heavy frame itself is what holds them (e.g. textures replaced in GS memory after
 * being drawn this frame). Render everything recorded so far (mid-frame flush: depth lost, counted flush vram), wait
 * until the PVR has drawn it; then no scene left can read a deferred block (later draws bind their textures anew),
 * so all are freed. Not from inside a flush / scene submission. Returns 1 when VRAM was released. */
static int vram_drain(void) {
    if (flushing || (ta_is_open && strm < 0)) return 0;
    if (nscn) batch_flush(2);
    ta_wait_idle();
    if (!nzq) return 0;
    for (int i = 0; i < nzq; i++) pvr_mem_free(zq[i].p);
    nzq = 0; vram_zq = 0;
    return 1;
}
int gs_pvr_vdrain(void) { DC_STAT(vthd()); return vram_drain(); }

/* ---------------- list streaming ----------------
 * TA pool short: instead of a mid-frame flush (capture + background copy, depth lost), the open scene that owns the
 * pool entries of one list gets a TA scene now (render to its capture), that list's entries go to the TA and their
 * chunks back to the pool; the list stays open at the TA, so later spills append to it, and the scene closes when it
 * is sealed (its other lists come from the pool then). One depth buffer covers everything drawn in it. The streamed
 * list is the one with the most pool entries at the first spill (stage geometry: OP, or PT where the alpha test can
 * fail). A streamed screen is presented by one background-copy scene at the flip (dc_gs_pvr_flip). Not applicable
 * (batch_flush instead): entries of that list owned by another open scene, or by a sealed scene not sent while a
 * scene streams; no capture buffer; the scene's TA data reaching the vertex buffer's end.
 * A streamed scene that samples a target whose content is not rendered yet is ended first (build_state).
 * Pool full of the OTHER lists while a list streams (strm_next): the streamed list is ended and another streams from
 * there, the translucent one unless punch-through entries hold half the pool. The TA takes the lists in any order but none twice. Opaque draws after the end of
 * their list go on in the translucent list (late_tr): it is drawn last and in the order sent (no autosort), with every
 * header's own depth test and depth write, so the picture is the same; a punch-through draw after one of them would be drawn
 * before it and lose at equal depth: strm_order. Punch-through draws do not belong there (a translucent polygon
 * writes the depth of the pixels its texture leaves out): where they come after their list's end, or the lists that wait fill the
 * pool, the scene goes on with new lists over the same depth buffer (pass_next). Where it may not (pvr_ta.h TA_GAME_PASSES), they go there all the same: the
 * translucent list, once it streams, is not ended before the scene, and when what waits leaves little of the pool, all lists' draws go into it
 * (strm_shut). A hole of a late leaf hides what comes after it; a cut lost all depth. Cost: late opaque pixels hidden by others
 * are shaded (the PVR defers shading in the opaque list only), and ta_pass.h reads the entries.
 * A frame draws its translucent layers last, so the scene, and its depth, lasts to the frame's end: a flush lost the
 * depth between the Werehog radar's window mask and its map (stage 0x3C: black street outside the window).
 * Budget: the scene's parameter data must fit the vertex buffer (VB_ROOM).  Every entry of a streamed scene leaves the
 * pool through strm_send, which adds what the TA stores for it to strm_vram: by the bound, 5 / 4 of its input bytes, or
 * counted (ta_pack) where the bound is not enough; the pool entries still to come are bounded by 5 / 4.  (17 / 16 without offset colours, but a scene may turn fogged with the pool full:
 * the reserve for that, 3 / 16 of the pool, makes the bound tighter than 5 / 4 of what the pool holds, never looser.)
 * So while a scene streams the pool may hold only (VB_ROOM - strm_vram) x 4 / 5 / 4 KiB chunks (ta_lim, strm_lim); a send
 * moves entries from the bound to the count (headers store nothing, short
 * strips less than their input), and only a scene whose data really reaches the buffer's end is cut (pool_short ->
 * batch_flush: colour carried over, depth not, so geometry drawn after the cut covers nearer geometry drawn before it).
 * Object pointers (console only: pvr_ta.h TA_OPB_CAP, Flycast has no limit): opb_ok, once per spill. */
#define TA_POOL_BYTES (TA_NCHUNKS * TA_CHUNK * 32u)
#define VB_ROOM (DC_GS_PVR_VBUF - 16384u)
#define VB_PASS (VB_ROOM - TA_MULTI_ROOM)       /* of a scene of several passes: their tile matrix lies behind it */
#define VB_NOW (ta_pass ? VB_PASS : VB_ROOM)    /* of the scene that streams, or is being closed */
/* What an entry stores after ta_pack, for the part of a scene still to come (strm_rest): Dragon Road 21 to 25 bytes. */
#define VB_PACKED 27u
_Static_assert(TA_POOL_BYTES / TA_VRAM_DEN * TA_VRAM_NUM <= VB_ROOM, "a scene from the TA pool alone must fit the vertex buffer");
_Static_assert(VB_ROOM / TA_VRAM_NUM * TA_VRAM_DEN >= TA_POOL_BYTES + (160u << 10), "list streaming needs >= 160 KiB of input per scene beyond the pool");
/* Entries of list l about to leave the pool in a streamed scene that needs it (strm_send): strips that draw nothing are
 * taken out, in place, and the parameter bytes the CLX2 TA stores for the rest are returned.
 *  - Nothing drawn: a triangle is drawn where it covers a pixel centre (HALF_OFFSET 7, KOS: centres at + 0.5), so one
 *    whose box holds no centre column or no centre row of the w x h target draws nothing, whatever its state (a far
 *    mesh: 40 % of the triangles of Dragon Road's start).  A strip loses its undrawn triangles at both ends (an even
 *    number at the front: the winding stays); inside it they stay. So with back faces, where the header culls them.
 *  - Stored: per strip unit of <= 6 triangles an ISP/TSP, TSP and TCW word (12 B) and its vertices, a unit after the
 *    first repeating 2 vertices; a vertex is xyz (12), uv (8, or 4 packed), base colour (4), offset colour (4) as its
 *    polygon header says.  Global parameters and tile clips: none. */
static inline uint32_t *ta_at(int l, uint32_t i) {
    return (uint32_t *)(void *)(ta_pool + ((uint32_t)ta_chunk[l][i >> TA_CHUNK_SHIFT] << (TA_CHUNK_SHIFT + 5)) + ((i & (TA_CHUNK - 1)) << 5));
}
/* Where v lies among the pixel centres k + 0.5 of [0, hi >> 16): 2 k between centres k - 1 and k, odd on a centre; past
 * either end as at the end.  Equal for all vertices of a strip = no centre in its closed box.  In 1 / 65536 px, + 0.5;
 * what is less than that above a centre counts as on it. */
#pragma GCC push_options
#pragma GCC optimize("O2")
static inline uint32_t px_cell(float v, int hi) {
    int a = (int)(v * 65536.0f + 32768.0f);                      /* ftrc saturates */
    if (__builtin_expect(a < 1, 0)) a = 1;
    if (__builtin_expect(a > hi, 0)) a = hi;
    return ((uint32_t)(a - 1) >> 16) + ((uint32_t)a >> 16);
}
/* n entries of a chunk to a lower place (whole cache lines, the destination not read) */
static inline void ta_copy(uint32_t *d, const uint32_t *s, uint32_t n) {
#if defined(__sh__)
    __asm__ __volatile__(
        "fschg\n"
        "1: fmov.d @%1+,dr0\n\tfmov.d @%1+,dr2\n\tfmov.d @%1+,dr4\n\tfmov.d @%1+,dr6\n\t"
        "movca.l r0,@%0\n\tadd #32,%0\n\tdt %2\n\t"
        "fmov.d dr6,@-%0\n\tfmov.d dr4,@-%0\n\tfmov.d dr2,@-%0\n\tfmov.d dr0,@-%0\n\t"
        "bf.s 1b\n\tadd #32,%0\n\t"
        "fschg"
        : "+r"(d), "+r"(s), "+r"(n) : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "t", "memory");
#else
    memmove(d, s, 32 * n);
#endif
}
static void ta_shift(int l, uint32_t w, uint32_t i, uint32_t n) {   /* entries [i, i + n) to w < i */
    while (n) {
        uint32_t k = TA_CHUNK - (w & (TA_CHUNK - 1)); const uint32_t m = TA_CHUNK - (i & (TA_CHUNK - 1));
        if (k > m) k = m;
        if (k > n) k = n;
        ta_copy(ta_at(l, w), ta_at(l, i), k);
        w += k; i += k; n -= k;
    }
}
/* The vertices from p on, m of them in this chunk, up to the strip's end: returns their number, 0 = the strip goes on in
 * another chunk.  *drop = 1: nothing drawn; -k: kept, the first k vertices draw nothing by themselves.  Most strips are
 * kept after two or three vertices: the first one inside the target and an extent of a pixel or more both ways; one that
 * starts outside an edge is looked at against that edge alone. */
static inline uint32_t strip_look(const uint32_t *p, uint32_t m, float fw, float fh, int hx, int hy, int *drop) {
    const uint32_t *const p0 = p, *const pe = p + 8 * m;
#define V(q, k) (((const float *)(const void *)(q))[k])
#define EOL(q) ((q)[0] >> 28 & 1)
    const float x0 = V(p, 1), y0 = V(p, 2);
    *drop = 0;
    __builtin_prefetch(p + 16);
    if (m < 3) goto end;
    if ((p[0] | p[8]) >> 28 & 1) goto end;                       /* one or two vertices: ta_pack takes it out */
    if (x0 > 0.0f && x0 < fw && y0 > 0.0f && y0 < fh) {
        __builtin_prefetch(p + 24);
        const float x1 = V(p, 9), y1 = V(p, 10), x2 = V(p, 17), y2 = V(p, 18);
        if ((__builtin_fabsf(x1 - x0) >= 1.0f || __builtin_fabsf(x2 - x0) >= 1.0f)
            && (__builtin_fabsf(y1 - y0) >= 1.0f || __builtin_fabsf(y2 - y0) >= 1.0f)) { p += 16; goto end; }
        const uint32_t o = px_cell(x0, hx) << 16 | px_cell(y0, hy); uint32_t t = 0;
        do {
            if (EOL(p)) { *drop = 1; return (uint32_t)(p + 8 - p0) >> 3; }
            p += 8;
            if (p == pe) return 0;
            __builtin_prefetch(p + 16);
            t |= o ^ (px_cell(V(p, 1), hx) << 16 | px_cell(V(p, 2), hy));
        } while (!(t & 0xFFFFu) || !(t >> 16));
        *drop = -(int)((uint32_t)(p - p0) >> 3);
        goto end;
    }
#define OUT(k, op, lim)                                                                       \
    for (;;) {                                                                                \
        if (EOL(p)) { *drop = 1; return (uint32_t)(p + 8 - p0) >> 3; }                        \
        p += 8;                                                                               \
        if (p == pe) return 0;                                                                \
        __builtin_prefetch(p + 16);                                                           \
        if (!(V(p, k) op (lim))) break;                                                       \
    }
    if (x0 <= 0.0f) { OUT(1, <=, 0.0f) }
    else if (x0 >= fw) { OUT(1, >=, fw) }
    else if (y0 <= 0.0f) { OUT(2, <=, 0.0f) }
    else if (y0 >= fh) { OUT(2, >=, fh) }
#undef OUT
    *drop = -(int)((uint32_t)(p - p0) >> 3);
end:
    for (;;) {
        if (EOL(p)) return (uint32_t)(p + 8 - p0) >> 3;
        p += 8;
        if (p == pe) return 0;
        __builtin_prefetch(p + 16);
    }
#undef EOL
#undef V
}
static uint32_t strip_look2(int l, uint32_t i, uint32_t e, int hx, int hy, int *drop) {   /* the same over chunk ends */
    const uint32_t s = i; uint32_t o = 0, t = 0;
    while (i < e) {
        const uint32_t *p = ta_at(l, i++); const float *v = (const float *)(const void *)p;
        const uint32_t c = px_cell(v[1], hx) << 16 | px_cell(v[2], hy);
        if (i == s + 1) o = c;
        t |= c ^ o;
        if (p[0] >> 28 & 1) break;
    }
    *drop = !(t & 0xFFFFu) || !(t >> 16);
    return i - s;
}
/* Vertices from the last one, p, back that lie all outside one edge or have one cell in common: the triangles of three of them
 * are not drawn.  At most n, the strip's. */
static inline uint32_t strip_tail(const uint32_t *p, uint32_t n, float fw, float fh, int hx, int hy) {
#define V(q, k) (((const float *)(const void *)(q))[k])
    const float x0 = V(p, 1), y0 = V(p, 2);
    uint32_t r = 1;
#define OUT(k, op, lim) while (V(p -= 8, k) op (lim) && ++r < n) ;
    if (x0 <= 0.0f) { OUT(1, <=, 0.0f) }
    else if (x0 >= fw) { OUT(1, >=, fw) }
    else if (y0 <= 0.0f) { OUT(2, <=, 0.0f) }
    else if (y0 >= fh) { OUT(2, >=, fh) }
#undef OUT
    else {
        const float x1 = V(p, -7), y1 = V(p, -6), x2 = V(p, -15), y2 = V(p, -14);
        if ((__builtin_fabsf(x1 - x0) >= 1.0f || __builtin_fabsf(x2 - x0) >= 1.0f)
            && (__builtin_fabsf(y1 - y0) >= 1.0f || __builtin_fabsf(y2 - y0) >= 1.0f)) return r;
        const uint32_t o = px_cell(x0, hx) << 16 | px_cell(y0, hy); uint32_t t = 0;
        for (; r < n; r++) {
            p -= 8;
            t |= o ^ (px_cell(V(p, 1), hx) << 16 | px_cell(V(p, 2), hy));
            if ((t & 0xFFFFu) && t >> 16) break;
        }
    }
#undef V
    return r;
}
/* Triangle i of the strip at p is culled by the PVR: winding modes 2 / 3 (gs_pvr_vu_cull), det < 0 / > 0, mirrored for odd i. */
static inline int strip_back(const uint32_t *p, uint32_t i, uint32_t mode) {
    const float *const v = (const float *)(const void *)(p + 8 * i);
    const float d = (v[9] - v[1]) * (v[18] - v[2]) - (v[17] - v[1]) * (v[10] - v[2]);
    return (mode ^ i) & 1 ? d > 0.0f : d < 0.0f;
}
/* The far entries' ranges (pvr_ta.h ta_far) follow the kept entries [a, t) to w: read at fr, written back at fw. One without kept entries goes; one
 * that would need more room than was read is given up (its entries are read). */
static uint32_t far_r, far_w, far_s, far_e;   /* far_s, far_e: the range being moved (0: none) */
static __attribute__((noinline)) void far_move(int l, uint32_t w, uint32_t a, uint32_t t) {
    uint16_t (*const r)[2] = ta_farr[l];
    for (;; far_e = 0) {
        if (!far_e) {
            if (far_r == ta_farn[l]) return;
            far_s = r[far_r][0]; far_e = r[far_r++][1];
        }
        if (far_s >= t) return;
        const uint32_t s = far_s > a ? far_s : a, e = far_e < t ? far_e : t, d = a - w;
        if (s < e) {
            if (far_w && r[far_w - 1][1] == s - d) r[far_w - 1][1] = (uint16_t)(e - d);
            else if (far_w < far_r) { r[far_w][0] = (uint16_t)(s - d); r[far_w++][1] = (uint16_t)(e - d); }
        }
        if (far_e > t) return;
    }
}
/* The vertices of header h (entry i of list l, up to e) with 16-bit texture coordinates, 24 bytes stored instead of 28 (with fog), where that moves no texel by more
 * than a quarter: the upper halves of the floats hold 8 significant bits, so |u| x width and |v| x height must be 64 at most (then every half texel is exact:
 * pictures drawn 1:1 stay). All of the header's or none. Not for textures of pixels by rows (targets, their copies).
 * It reads the vertices once or twice more, so only in a scene that needs it (uv_want, strm_send): the last ones, whole, came to 7 / 8 of the buffer without it, or
 * were cut, or this one is past 3 / 4. By entries, not by what was stored: that is less with it, and it would go on and off from picture to picture. */
static int uv_want;
static __attribute__((noinline)) uint32_t uv16(int l, uint32_t i, uint32_t e, uint32_t *h) {
    const uint32_t mu = (130u - (h[2] >> 3 & 7)) << 23, mv = (130u - (h[2] & 7)) << 23;    /* 64 / (8 << size), as a float */
    if ((h[3] >> 27 & 7) < 5 && h[3] >> 26 & 1) return h[0];
    for (int put = 0; put < 2; put++) {
        const uint32_t *b = NULL;
        for (uint32_t j = i + 1; j < e; j++) {
            uint32_t *const p = b && (j & (TA_CHUNK - 1)) ? (uint32_t *)(uintptr_t)(b + 8) : ta_at(l, j);
            b = p;
            if (!put) __builtin_prefetch(p + 16);           /* (a line a vertex; the second round finds them in the cache) */
            if (p[0] >> 29 != 7) break;
            if (put) p[4] = ((p[4] + 0x8000u) & 0xFFFF0000u) | (p[5] + 0x8000u) >> 16;
            else if ((p[4] & 0x7FFFFFFFu) > mu || (p[5] & 0x7FFFFFFFu) > mv) return h[0];
        }
    }
    DC_STAT(S.uv16++);
    return h[0] |= 1u;
}
/* What ta_pack takes out leaves a gap. The entries behind it stay where they are and copies of the current header fill it (a polygon header stores nothing, and
 * equal ones change nothing), up to an eighth of a segment; past that, where the list stays in the pool, and in the translucent list (tz_pass has a place for
 * only so many runs of it), they are moved down (MOVE). */
static int pk_fill;                      /* in: 1 = gaps may be filled */
static uint32_t pk_n;                    /* out: entries that are such copies */
static inline void ta_fill(uint32_t *d, const uint32_t *h, uint32_t n) {   /* n entries of one chunk, n > 0 */
#if defined(__sh__)
    __asm__ __volatile__(
        "fschg\n\t"
        "fmov.d @%1+,dr0\n\tfmov.d @%1+,dr2\n\tfmov.d @%1+,dr4\n\tfmov.d @%1+,dr6\n"
        "1: movca.l r0,@%0\n\tadd #32,%0\n\tdt %2\n\t"
        "fmov.d dr6,@-%0\n\tfmov.d dr4,@-%0\n\tfmov.d dr2,@-%0\n\tfmov.d dr0,@-%0\n\t"
        "bf.s 1b\n\tadd #32,%0\n\t"
        "fschg"
        : "+r"(d), "+r"(h), "+r"(n) : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "t", "memory");
#else
    for (; n; n--, d += 8) memcpy(d, h, 32);
#endif
}
static uint32_t ta_pack(int l, ta_seg_t *sg, uint32_t ns, uint32_t pw, uint32_t ph) {
    const float fw = (float)pw, fh = (float)ph;
    const int hx = (int)(pw << 16 | 1), hy = (int)(ph << 16 | 1);
#define MOVE(to) do { const uint32_t t_ = (to); if (t_ > a) { if (w != a) ta_shift(l, w, a, t_ - a); if (ta_farn[l]) far_move(l, w, a, t_); w += t_ - a; } } while (0)
/* entries [i + o, i + o + c) of p's chunk go: 1 = filled (nothing of the segment has been moved yet, w == a) */
#define FILL(o, c) (w == a && hp && (c) <= room && (ta_fill(p + 8 * (o), hp, (c)), room -= (c), pk_n += (c), 1))
    far_r = far_w = far_e = pk_n = 0;
    uint32_t b = 0, vs = 28, un = 0, sv = 0, cu = 0;                     /* units, stored vertices under the header */
    for (uint32_t j = 0; j < ns; j++) {
        const uint32_t e = sg[j].e[l];
        uint32_t i = sg[j].s[l], w = i, hdr = 0, a = i;          /* read / write index; the last entry kept is a header; */
        uint32_t room = pk_fill && l != TA_TR && e > i ? (e - i) >> 3 : 0; const uint32_t *hp = NULL;   /* entries that may still be filled; the current header */
        while (i < e) {                                          /* [a, i): kept, still to move to w */
            uint32_t *p = ta_at(l, i);
            uint32_t m = TA_CHUNK - (i & (TA_CHUNK - 1));
            if (m > e - i) m = e - i;
            while (m) {
                const uint32_t c = p[0];
                uint32_t n = 1; int drop = 0;
                if (c >> 29 == 7) {
                    n = strip_look(p, m, fw, fh, hx, hy, &drop);
                    if (!n) n = strip_look2(l, i, e, hx, hy, &drop);
                    if (drop <= 0) {
                        uint32_t k = n, f = 0;
                        if (n > 3 && n <= m) {                   /* (a strip over a chunk's end stays whole) */
                            const uint32_t t = strip_tail(p + 8 * n - 8, n, fw, fh, hx, hy);
                            if (t > 2) k -= t - 2;
                            if (drop < -2) f = (uint32_t)(-drop - 2) & ~1u;   /* even: the winding of the rest stays */
                        }
                        if (cu > 1 && n <= m) {                  /* back faces at both ends */
                            while (k >= f + 3 && strip_back(p, f, cu)) f++;
                            f &= ~1u;
                            while (k >= f + 3 && strip_back(p, k - 3, cu)) k--;
                        }
                        if (k < f + 3) drop = 1;                 /* one end's vertices and the other's: nothing between */
                        else {
                            if (f && !FILL(0, f)) { MOVE(i); a = i + f; }
                            if (k < n) { p[8 * k - 8] |= 1u << 28; if (!FILL(k, n - k)) { MOVE(i + k); a = i + n; } }
                            k -= f;
                            const uint32_t u = (k + 3) / 6;
                            hdr = 0; un += u; sv += k + 2 * (u - 1);
                        }
                    }
                } else if (c >> 29 == 4) {
                    b += vs * sv; sv = 0;
                    const uint32_t h = uv_want & ((c & 9) == 8) ? uv16(l, i, e, p) : c;
                    vs = 16 + (h >> 3 & 1 ? (h & 1 ? 4 : 8) : 0) + (h & 4); cu = p[1] >> 27 & 3;
                    hp = p;
                    if (hdr && w == a && room) { room--; pk_n++; }   /* (stays, with the copies behind it) */
                    else if (hdr) {                              /* every strip of the header before was undrawn */
                        MOVE(i); a = i;
                        w--;
                    }
                    hdr = 1;
                } else { hdr = 0; hp = NULL; }
                if (drop > 0 && !(n <= m && FILL(0, n))) {
                    MOVE(i); a = i + n;
                }
                i += n; p += 8 * n;
                if (n >= m) break;
                m -= n;
            }
        }
        MOVE(i);
        sg[j].e[l] = w;
    }
#undef MOVE
#undef FILL
    if (pk_n && far_w) {                                         /* a far range ends with a strip's last vertex (tz_pass), not with a copy */
        uint16_t (*const r)[2] = ta_farr[l]; uint32_t q = 0;
        for (uint32_t k = 0; k < far_w; k++) {
            uint32_t t = r[k][1]; const uint32_t f = r[k][0];
            while (t > f && ta_at(l, t - 1)[0] >> 29 != 7) t--;
            if (t > f) { r[q][0] = (uint16_t)f; r[q++][1] = (uint16_t)t; }
        }
        far_w = q;
    }
    ta_farn[l] = far_w;
    return b + vs * sv + 12 * un;
}
#pragma GCC pop_options
/* The translucent list streams and no further pass is possible: it is not ended before the scene is, for it takes the draws of every other list. Those of the
 * others still open wait in the pool, but SHUT_ROOM chunks stay free of them, or it could not stream; when they are near that, they take no more (strm_shut). */
#define SHUT_ROOM (TA_NCHUNKS * 5u / 16u)   /* 10 chunks: the largest fan batch asks for 9 (gs_pvr_vu_room) */
#define LIST_ALL ((1u << TA_NLISTS) - 1u)
static int strm_waits(void) { return strm >= 0 && strm_l == TA_TR && ta_pass + 1 >= TA_GAME_PASSES && (strm_done | 1u << TA_TR) != LIST_ALL; }
#define OPB_LIM_MIN (TA_NCHUNKS / 4u)
static uint32_t opb_lim;   /* chunks that may be filled before the next opb_ok (opb_fits) */
static uint32_t strm_wc, strm_wb;   /* chunks of the waiting lists that have been read (strm_known), and what their entries store */
static void strm_lim(void) {   /* the pool's chunk limit for the streamed scene's budgets (none streaming: the pool) */
    const uint32_t v = strm_vram + strm_wb, c = strm < 0 ? (ta_tight ? TA_NCHUNKS / 2 : TA_NCHUNKS) : v >= VB_NOW ? 0 : strm_wc + (VB_NOW - v) / TA_VRAM_NUM * TA_VRAM_DEN / (32u * TA_CHUNK);
    ta_lim = c < TA_NCHUNKS ? c : TA_NCHUNKS;
    if (strm >= 0 && ta_used - ta_nfree + opb_lim < ta_lim) ta_lim = ta_used - ta_nfree + opb_lim;
    if (strm_waits() && ta_lim > TA_NCHUNKS - SHUT_ROOM) ta_lim = TA_NCHUNKS - SHUT_ROOM;
}
static uint32_t seg_ranges(int si, ta_seg_t *sg) {   /* segments of scene si */
    uint32_t ns = 0;
    for (int j = 0; j < nseg; j++) if (seg_scn[j] == si) sg[ns++] = segs[j];
    return ns;
}
static int spill_owner(int l) {   /* the one open scene owning list l's live pool entries, -1 none / not streamable */
    int si = -1;
    for (int j = 0; j < nseg; j++) {
        if (segs[j].e[l] <= segs[j].s[l]) continue;
        int k = seg_scn[j];
        if (scn[k].sent) continue;                          /* dead entries */
        if (scn[k].order > 0) { if (strm >= 0) return -1; continue; }   /* sealed: sent first (below) */
        if (si >= 0 && si != k) return -1;                  /* two open scenes own entries of the list */
        si = k;
    }
    if (si < 0 || scn[si].drop || (strm >= 0 && si != strm)) return -1;
    return si;
}
/* May the streamed scene (or scene si, about to stream) go on? Overflow words it can reach before the next decision: sent
 * (the TA's register; the estimate where it is not modelled) + the scene's pool entries + twice what the entries up to the
 * next decision take at the scene's mean density or the pool's, the larger, + a block per tile (sampling error, and they
 * may lie elsewhere). The scene's mean alone says little: what it has sent may be undrawn. Twice, because a scene can turn
 * dense inside a pool; where that does not fit, the next decision comes after a half or a
 * quarter of a pool (opb_lim, strm_lim) instead of a cut here.
 * A scene of less than a pool so far (the pool is another scene's) counts as one pool: a few large sprites say nothing
 * about the next 4096 entries, and what it has sent leaves room for a dense pool.
 * Three bounds, each only if the one before is past the cap: from a sample of the pool, every pointer taking B / (B - 1)
 * words (too high by what the tiles' first blocks hold, 11,100 pointers, and one sampled full-screen strip counts for ten);
 * the same sample, the words summed over the tiles (ta_opb_words); all entries of the pool read, and summed that way.
 * Past TA_OPB_CAP the scene ends here (batch_flush): everything is still drawn, only the depth is not carried over;
 * on the console the TA would drop the last objects of the frame (HUD, radar map) from the full tiles instead.
 * Not bounded: one pool that needs more than the cap by itself (its flush is one scene; > 5 tiles an entry). */
static int opb_short;   /* opb_ok refused (pool_short) */
static uint32_t opb_p[TA_NLISTS], strm_ptr;   /* pointers: the scene's pool entries per list (last opb_scan); sent in this pass */
static uint32_t strm_ow, strm_ptrs;   /* overflow words and pointers of the streamed scene's passes that have ended */
static int strm_more;   /* opb_fits: for one pass more */
static int opb_scn = -1;   /* scene and run of what ta_opb_i, ta_opb_pool and opb_p hold */
static uint32_t opb_run;
static int opb_off;   /* the last opb_fits did not look (ta_opb_quiet) */
static uint32_t strm_in;                 /* (below) */
/* reads run entries of each chunk (TA_OPB_RUN: of what came since the last scan) -> pool entries of the scene */
static uint32_t opb_scan(int si, uint32_t run) {
    uint32_t n = 0;
    const int again = si != opb_scn || run > opb_run;
    opb_scn = si; opb_run = run;
    for (int l = 0; l < TA_NLISTS; l++) {
        const uint32_t i = again ? 0 : ta_opb_i[l];
        uint32_t s = i, e = i;
        if (!i) { opb_p[l] = ta_opb_draw[l] = 0; memset(ta_opb_pool[l], 0, sizeof ta_opb_pool[l]); }
        for (int j = 0; j < nseg; j++) {
            if (seg_scn[j] != si || segs[j].e[l] <= segs[j].s[l]) continue;
            n += segs[j].e[l] - segs[j].s[l];
            if (segs[j].e[l] <= i) continue;
            if (segs[j].s[l] > e) { opb_p[l] += ta_opb_est(l, s, e, run); s = segs[j].s[l]; }   /* else adjacent: one range */
            e = segs[j].e[l];
        }
        opb_p[l] += ta_opb_est(l, s, e, run);
        ta_opb_i[l] = e;
    }
    return n;
}
/* More words than ta_opb_quiet allows, the register read: only the chunks with walls close by (ta_whole) are looked at, each once (ta_whole 2, its pointers in
 * opb_wp). They count double, for the pool that follows may hold as many, and so does a whole pool of the scene's mean. Dragoon and Gaia 1 take 35,000 words a
 * picture and had every entry's chunk sampled at every spill. */
static uint16_t opb_wp[TA_NCHUNKS];
static __attribute__((noinline)) int opb_near(void) {
    if (TA_GAME_PASSES > 1) return 0;                                /* (a further pass has less room) */
    const uint32_t w = ta_opb_mid(strm_in);
    const uint32_t lim = TA_OPB_CAP / 4u * 3u, q = w + w / 16u * (32u * TA_POOL_ENTRIES / strm_in);
    if (!w || q > lim) return 0;
    uint32_t p = 0;
    for (int l = 0; l < TA_NLISTS; l++) for (uint32_t s = 0, n = ta_cnt[l]; s < n; s += TA_CHUNK) {
        const uint32_t c = ta_chunk[l][s >> TA_CHUNK_SHIFT];
        if (!ta_whole[c]) continue;
        if (ta_whole[c] == 1) {
            uint16_t t[TA_TILES]; const uint32_t d = ta_opb_draw[l];
            memcpy(t, ta_opb_pool[l], sizeof t);
            const uint32_t v = ta_opb_est(l, s, s + TA_CHUNK < n ? s + TA_CHUNK : n, TA_CHUNK);
            memcpy(ta_opb_pool[l], t, sizeof t); ta_opb_draw[l] = d;
            opb_wp[c] = v < 0xFFFFu ? (uint16_t)v : 0xFFFFu; ta_whole[c] = 2;
        }
        p += opb_wp[c];
    }
    if (q + 2u * (p + p / 7u) > lim) return 0;
    DC_STAT(S.opb_near++);
    return 1;
}
static int opb_fits(int si) {
    if ((opb_off = ta_opb_quiet(strm >= 0 ? strm_in : 0, (ta_used - ta_nfree) * TA_CHUNK) || (strm >= 0 && opb_near())) != 0) { opb_lim = TA_NCHUNKS; if (strm < 0) memset(ta_opb_tile, 0, sizeof ta_opb_tile); return 1; }
    DC_STAT(S.opb_look++);
    if (strm < 0) memset(ta_opb_tile, 0, sizeof ta_opb_tile);
    const uint32_t reg = strm >= 0 ? ta_opb_sent() : 0, ow = strm >= 0 ? strm_ow : 0;
    uint32_t cap = TA_OPB_CAPP(strm >= 0 ? ta_pass + (uint32_t)strm_more : 0) - TA_OPB_OP * TA_TILES;
    if (__builtin_expect(ta_tight != 0, 0)) cap -= cap / 8u * ta_tight;      /* the bound was too low lately, and a picture not drawn for it */
    /* The sampled runs cut strips short, which makes their boxes too small: up to a fifth of the pointers missing. Not in the register's part. */
#define OPB_RES(sent, more) (reg ? reg + (more) + (more) / 5u : (sent) + (more) + ((sent) + (more)) / 5u)
    const uint32_t n = opb_scan(si, TA_OPB_RUN), p = opb_p[0] + opb_p[1] + opb_p[2];
    const uint32_t sp = strm >= 0 ? strm_ptr : 0, all = (strm >= 0 ? strm_draw : 0) + n;
    const uint32_t held = (ta_used - ta_nfree) * TA_CHUNK;                       /* pool entries, whosever */
    const uint32_t ns = all > TA_POOL_ENTRIES ? all : TA_POOL_ENTRIES, np = (n > held ? n : held) + 64u;
    const uint32_t ds = (sp + p) / (ns / 64u), dp = p / (np / 64u), d = ds > dp ? ds : dp;   /* pointers per 64 entries */
    const uint32_t q = p + 2u * d * (TA_POOL_ENTRIES / 64u);
    opb_lim = ta_tight ? TA_NCHUNKS / 2 : TA_NCHUNKS;
    if (OPB_RES(sp + sp / 7u + ow, q + q / 7u) <= cap) return 1;
    for (int all_read = 0; opb_lim >= OPB_LIM_MIN; opb_lim /= 2) {
        const uint32_t e = 512u * opb_lim * TA_CHUNK;
        for (;;) {
            uint32_t sent;
            const uint32_t w = ta_opb_words(256u + e / ns, 256u + e / np, &sent);
            if (OPB_RES(sent + ow, w - sent) <= cap) return 1;
            if (all_read) break;
            opb_scan(si, TA_CHUNK); all_read = 1;
        }
    }
    return 0;
}
static int opb_ok(int si) {
    const uint64_t t0 __attribute__((unused)) = DC_STAT_NS();
    const int r = opb_fits(si);
    DC_STAT(S.opb_ns += DC_STAT_NS() - t0);
    if (!r) opb_short = 1;
    return r;
}
/* The one way of a streamed scene's entries to the TA (list_spill, strm_next, strm_close): count what the TA stores for
 * them, and their object pointers, and send them. They are read (ta_pack) only where the bound (TA_ENTRY_VRAM, less what the
 * writers know: ta_less) is not enough: while the scene goes on, if what is likely to follow (strm_rest) would not fit
 * packed; when it closes, if what is left does not fit by the bound. The pointers are
 * opb_p, the estimate of the last opb_scan, made of the entries as they were before ta_pack: packing only takes undrawn
 * triangles out, so it does not fall below the same estimate of what is sent by more than the sampling error. opb_scan
 * must run after the last entry went into the pool. */
static int strm_ends;                    /* strm_end for a further pass (pass_next): it has raised the lists itself */
static int strm_cut;                     /* the scene ends for want of room in the vertex buffer (pool_short) */
static uint32_t strm_in, strm_last[2];   /* entries of the streamed scene so far, before packing; of the last two of more than a pool (0: none; ~0: cut for want of room) */
static uint32_t strm_bd, strm_bdl[2];    /* what the bound says of those entries, bytes: of the streamed scene so far, of the last two (as strm_last; ~0: not known) */
#define STRM_SMALL 16u
extern uint32_t dc_game_stage(void) __attribute__((weak));   /* src/platform/dc_gamecut.c */
static uint32_t strm_small, strm_stg;    /* small scenes in a row; the last one's stage */
static uint32_t strm_bk;                 /* sixteenths more kept over strm_bdl's than the first: one for each cut it did not prevent */
static uint32_t strm_pk, rd_n, rd_b;     /* bytes an entry is reckoned at over VB_PACKED; entries read in the scene, what they store */
#define POOL_VRAM (TA_POOL_BYTES / TA_VRAM_DEN * TA_VRAM_NUM)   /* a full pool by the bound */
/* Bytes to keep for the entries that follow in the scene: by the larger of the last two scenes of more than a pool, a sixteenth more; a full pool by
 * the bound at least, for that is what strm_lim allows the lists that wait: with less the pool shrinks, and they fill it. A
 * smaller scene (a small target's, a part of a picture) says nothing about the next and does not count: with "all of the buffer" for it every entry of the
 * next ones was read, 1.9 ms an update in Dragon Road, 200 KiB or so into a buffer of 1,027. None known: half the buffer. A scene cut for want of room does
 * not tell the size of the whole either (its parts would pass for small scenes, sent unread, and the next frame is cut again):
 * all of the buffer too (strm_close: ~0), so a frame that fits when all of it is read is not cut twice. Where VB_PACKED is
 * too little for a stage's entries, the next was cut again once two whole scenes had passed, every few pictures (the battle of 0x4E paused:
 * a flicker). So each such cut raises it, to what the scene's entries stored or by one (strm_flush): equal scenes end up cut never or, too
 * large even when read, always. Another stage sets it back, or STRM_SMALL scenes in a row of half the buffer by the bound (not one: a frame may stream a large scene and
 * a small one).  Nor more than the bound says of what is to come, if it is as in those two scenes: with exact counts from the writers (ta_less) and 16-bit texture
 * coordinates that is often less, and the entries need not be read. A cut all the same raises what is added to it (strm_bk), as strm_pk. */
static int strm_rg;                      /* the register has taken the count's place in this scene (strm_reg): the rest of it is read */
/* Does a scene that the register saved teach what a cut one does? Only where a further pass may follow, which takes room of its own (ta_pack.sh: 3 cuts of 42, else 6).
 * In one pass it is whole, and its size tells what the next ones need: with the lesson each later picture of the stage had 6,000 to 12,000 entries more read. */
#define RG_CUT (TA_GAME_PASSES > 1)
static uint32_t strm_rest(void) {
    uint32_t m = strm_last[0] > strm_last[1] ? strm_last[0] : strm_last[1];
    if (m == ~0u) return VB_ROOM;
    if (!m) return VB_ROOM / 2;
    m += m / 16;
    m = m > strm_in ? (m - strm_in) * (VB_PACKED + strm_pk) : 0;
    uint32_t bd = strm_bdl[0] > strm_bdl[1] ? strm_bdl[0] : strm_bdl[1];
    if (bd != ~0u) { bd += bd / 16 * (1 + strm_bk); bd = bd > strm_bd ? bd - strm_bd : 0; if (bd < m) m = bd; }
    return m > POOL_VRAM ? m : POOL_VRAM;
}
/* A punch-through draw after a late opaque one (late_tr) comes before it on the PVR (lists OP, PT, TR), and where both have the same
 * depth (a decal on its ground) the opaque one, GEQUAL, would cover it. So all that is drawn from there on, in both lists, is
 * moved nearer by one step as it is written (rs_z): the punch-through draw then lies in front of what the GS drew before
 * it, and what follows on it at its own depth (a translucent layer, the next opaque draw) is moved as far and still passes. Only
 * the punch-through draw moved: such a layer would be lost. A step is 2^-15 of the depth: more than the PVR's plane error
 * (2^-20 to 2^-17, ta_pass.h), less than what separates surfaces; a factor keeps planes plane. A run tested with GREATER fails
 * at equal depth on the GS: it stays. Seen in play: one step a frame at most, stage 0x24. */
#define RS_MAX 8                         /* steps in a scene; what follows the last one stays at it, also in its further passes */
static int rs_late;                      /* a late opaque draw since the last step */
static __attribute__((noinline)) void strm_order(void) {           /* list_ready, before the state's header, once a list has ended (each state built has one: a new serial) */
    const int in = strm >= 0 && seg_scn[cur_seg] == strm;
    if (in && strm_done) {
        if (cur.late) rs_late = 1;                          /* (a punch-through one too: once those are late, none comes in its own list any more) */
        else if (cur.list == TA_PT && rs_late) { rs_late = 0; DC_STAT(S.raise++); rs_n += rs_n < RS_MAX; }
    }
    rs_z = in && ((const uint32_t *)&cur.hdr)[1] >> 29 != PVR_DEPTHCMP_GREATER ? 1.0f + (float)(int32_t)rs_n * (1.0f / 32768.0f) : 1.0f;
}
#pragma GCC push_options
#pragma GCC optimize("O2")
static void strm_send(int si, int l, ta_seg_t *sg, uint32_t ns, int keep_open) {
    const tgt_t *T = &tg[scn[si].tgt];
    const uint64_t t0 __attribute__((unused)) = DC_STAT_NS();
    uint32_t n = 0, b = 0, a = 0;                           /* entries of the list; bytes at most: it, the scene (closing: all to come) */
    for (uint32_t j = 0; j < ns; j++) {
        n += sg[j].e[l] - sg[j].s[l];
        b += (sg[j].e[l] - sg[j].s[l]) * TA_ENTRY_VRAM - (sg[j].le[l] - sg[j].ls[l]);
        for (int c = 0; c < TA_NLISTS; c++)
            if (strm < 0 && !(strm_ended >> c & 1)) a += (sg[j].e[c] - sg[j].s[c]) * TA_ENTRY_VRAM - (sg[j].le[c] - sg[j].ls[c]);
    }
    if (strm < 0) strm_ended |= 1u << l;
    strm_in += n; strm_bd += b;
    if (strm_vram + (strm < 0 ? a : b + (strm_rg ? VB_ROOM : strm_rest())) <= VB_NOW) { strm_vram += b; strm_draw += ta_opb_draw[l] < n ? ta_opb_draw[l] : n; }
    else {
        uv_want = gs_pvr_uv_next || strm_vram > VB_ROOM / 4 * 3;
        pk_fill = 1;
        const uint32_t r = ta_pack(l, sg, ns, T->pw, T->ph);
        pk_fill = 0;
        strm_vram += r; rd_b += r; rd_n += n; DC_STAT(S.pack_n += n);
        for (uint32_t j = 0; j < ns; j++) strm_draw += sg[j].e[l] - sg[j].s[l];
        strm_draw -= pk_n;
    }
    DC_STAT(S.pack_ns += DC_STAT_NS() - t0);
    const uint32_t op = opb_p[l];
    strm_ptr += op; opb_p[l] = ta_opb_draw[l] = 0; ta_opb_i[l] = 0;
    if (strm >= 0 && op) ta_opb_add(l);   /* < 0: closing */
    end_clips(&scn[si]);
    strm_bytes += ta_send_list(l, sg, ns, keep_open);
}
#pragma GCC pop_options
static int strm_room(void) {   /* the vertex buffer holds what was sent and the pool (none streaming: the pool) */
    return (strm >= 0 ? strm_vram + strm_wb : 0) + 32u * TA_CHUNK * (ta_used - ta_nfree - strm_wc) / TA_VRAM_DEN * TA_VRAM_NUM <= (strm >= 0 ? VB_NOW : VB_ROOM);
}
static void sealed_send(void) {   /* the sealed scenes not sent yet, now (their pool entries become dead: sent_free) */
    int ord[SCN_MAX], no = 0;
    for (int k = 0; k < nscn; k++) if (!scn[k].drop && scn[k].order > 0 && !scn[k].sent) ord[no++] = k;
    qsort(ord, no, sizeof ord[0], scene_cmp_order);
    for (int q = 0; q < no; q++) {
        int k = ord[q]; ta_seg_t g2[SEG_MAX]; uint32_t n2 = seg_ranges(k, g2); tgt_t *U = &tg[scn[k].tgt];
        end_clips(&scn[k]);
        if (scn[k].to_fb) ta_scene(NULL, 0, 0, 0, g2, n2);
        else { ta_scene(*tgt_bufp(U, scn[k].dst), scn_w(&scn[k]), U->ph, scn_pitch(&scn[k]), g2, n2); S.rtt_scenes++; }
        scn[k].sent = 1; S.scenes++; S.frame_scenes++;
    }
}
/* The chunks of the scenes sent go back to the pool (their transfers: ta_grow waits). With the pool full of them the next scene, the copy to
 * the display, spilled at once, so it was a streamed scene too: a capture, one more copy, and a wait for the render before (set 0). */
static void sent_free(void) {
    strip_end(); vq_sync(); seg_close();
    for (int l = 0; l < TA_NLISTS; l++) {
        int live = 0;
        for (int j = 0; j < nseg; j++) live |= segs[j].e[l] > segs[j].s[l] && !scn[seg_scn[j]].sent;
        if (live || !ta_cnt[l]) continue;
        ta_release(l); lserial[l] = 0;
        for (int j = 0; j < nseg; j++) segs[j].s[l] = segs[j].e[l] = segs[j].ls[l] = segs[j].le[l] = 0;
    }
}
static int list_spill(int chk) {   /* chk 0: strm_next has asked opb_ok */
    strip_end(); vq_sync(); seg_close();
    int l = strm_l, si = -1;
    if (l >= 0) si = spill_owner(l);
    else {   /* first spill of the frame, or of a pass: the list with the most pool entries that one open scene owns */
        uint32_t best = 0;
        for (int c = 0; c < TA_NLISTS; c++) { int k; if (ta_cnt[c] > best && (k = spill_owner(c)) >= 0) { best = ta_cnt[c]; l = c; si = k; } }
    }
    if (si < 0 || !ta_cnt[l]) return 0;
    ta_seg_t sg[SEG_MAX]; uint32_t ns = seg_ranges(si, sg), n = 0;
    for (uint32_t j = 0; j < ns; j++) n += sg[j].e[l] - sg[j].s[l];
    if (!strm_room()) return 0;                             /* (ta_lim keeps it) */
    if (chk && !opb_ok(si)) return 0;
    if (strm < 0) {
        scn_t *s = &scn[si]; tgt_t *T = &tg[s->tgt];
        if (!scn_dst(si)) return 0;
        sealed_send();                                      /* scenes sealed earlier render first */
#ifndef DC_NOSTATS
        ta_strm_open = 1;
#endif
        if (!ta_open(*tgt_bufp(T, s->dst), scn_w(s), T->ph, scn_pitch(s), 0)) return 0;   /* not kicked: batch_flush instead */
        strm = si; strm_rg = 0; strm_bytes = strm_vram = strm_in = strm_bd = strm_draw = 0; strm_done = strm_ended = strm_wc = strm_wb = 0; strm_ptr = strm_ptrs = strm_ow = 0; rs_n = 0; rs_late = 0; rd_n = rd_b = 0; S.strm_scenes++;
        ta_strm_begin();
    }
    strm_l = l;
    strm_send(si, l, sg, ns, 1);
    ta_release(l);
    strm_lim();
    for (int j = 0; j < nseg; j++) segs[j].s[l] = segs[j].e[l] = segs[j].ls[l] = segs[j].le[l] = 0;
    lserial[l] = 0;
    S.spills++;
    return 1;
}
/* The current state may draw in the translucent list instead of its own (late_tr). A punch-through one with holes only where no further pass can take it. */
static int late_ok(void) { return !(strm_done >> TA_TR & 1) && (cur.list == TA_OP || (cur.list == TA_PT && (cur.force_a || ta_pass + 1 >= TA_GAME_PASSES))); }
/* The state's list has ended at the TA. An opaque state goes on in the translucent list: the PVR draws that one after the
 * other two, in the order sent, with the depth test and depth write of each header, so what the GS draws last is drawn
 * last, over the depth of everything sent before (but: strm_order). Blend ONE / ZERO as compiled (a promoted state's constant alpha: 255).
 * Only the list type changes: colour, texture and depth words are those of the opaque list.
 * A punch-through state (blend SRCALPHA / INVSRCALPHA in its own list too) is blended by its alpha, no longer tested: with the plain alpha table (fk_alut),
 * as a promoted one. It writes the depth of its holes too: what is drawn later, farther away and behind a hole is missing there (what was drawn before shows). */
static void late_tr(void) {
    if (!(strm_done >> cur.list & 1) || tg[cur.tgt].open != strm || !late_ok()) return;
    uint32_t *const h = (uint32_t *)&cur.hdr;
    cur.late = (h[0] >> 24 & 7) + 1; cur.late_l = cur.list;
    h[0] = (h[0] & ~(7u << 24)) | (uint32_t)PVR_LIST_TR_POLY << 24;
    if (cur.pt_need) fk.alut = c8lut, fk_alut();            /* (cur.list: not yet the translucent one, for late_end) */
    cur.list = TA_TR; cur.serial = ++serial_ctr; gs_pvr_vu_fgen = 0;
    DC_STAT(S.late++; S.late_pt += cur.pt_need != 0);
}
/* cur back in its own list (late_tr: list type, list, alpha table), as kl has it.  The next state may be the same but for its texture: without this each one behind a list's end was made anew */
static __attribute__((noinline)) void late_off(void) {
    uint32_t *const h = (uint32_t *)&cur.hdr;
    h[0] = (h[0] & ~(7u << 24)) | (cur.late - 1u) << 24;
    cur.list = cur.late_l; cur.late = 0;
    if (cur.pt_need) fk_alut();
}
/* The batch is submitted (batch_reset): in the next scene the state, if it goes on, belongs in its own list again. */
static void late_end(void) {
    if (!cur.late) return;
    late_off(); cur.serial = ++serial_ctr; gs_pvr_vu_fgen = 0;
}
/* Room while the streamed list alone gives none: end it, stream another. The translucent list, which takes the opaque draws
 * still to come: only punch-through entries have to wait in the pool from then on. Where those already hold more than half of
 * the pool they go first, and the translucent list, not ended, takes the opaque draws in the pool. */
static int strm_next(void) {
    if (strm < 0 || strm_l < 0 || (strm_l == TA_TR && ta_pass + 1 >= TA_GAME_PASSES) || tg[cur.tgt].open != strm || (cur.list == strm_l && !(cur.list != TA_TR && late_ok()))) return 0;
    int b = -1; uint32_t best = 0;
    for (int c = 0; c < TA_NLISTS; c++) if (c != strm_l && !(strm_ended >> c & 1) && ta_cnt[c] > best) { best = ta_cnt[c]; b = c; }
    if (strm_l != TA_TR && !(strm_done >> TA_TR & 1) && ta_cnt[TA_TR] && ta_cnt[TA_PT] <= TA_POOL_ENTRIES / 2 && (strm_l == TA_OP || ta_cnt[TA_OP] <= TA_POOL_ENTRIES / 2)) b = TA_TR;
    if (b < 0 || spill_owner(b) != strm || (ta_cnt[strm_l] && spill_owner(strm_l) != strm)) return 0;
    if (!strm_room()) return 0;                             /* list_spill's budget: it would refuse */
    if (!opb_ok(strm)) return 0;
    ta_seg_t sg[SEG_MAX]; const uint32_t ns = seg_ranges(strm, sg);
    const int e = strm_l;
    ta_keepz = ta_pass + 1 < TA_GAME_PASSES;
    strm_send(strm, e, sg, ns, 0);
    ta_keepz = 0;
    ta_release(e);
    for (int j = 0; j < nseg; j++) segs[j].s[e] = segs[j].e[e] = segs[j].ls[e] = segs[j].le[e] = 0;
    lserial[e] = 0;
    strm_ended |= 1u << e; strm_done |= 1u << e; strm_l = b;
    late_tr();
    return list_spill(0);
}
/* All lists of the streamed scene end: the rest of its streamed list, then the others. strm < 0: the scene's last pass */
static void strm_end(int si) {
    ta_seg_t sg[SEG_MAX]; const uint32_t ns = seg_ranges(si, sg);
    const uint32_t done = strm_ended;                       /* strm_send adds to it */
    const int f = strm_l < 0 ? TA_OP : strm_l;
    if (f == TA_TR) for (int l = 0; l < TA_TR; l++) if (!(done >> l & 1)) ta_depths(l, sg, (int)ns, 0);   /* complete, sent after it */
    strm_send(si, f, sg, ns, 0);
    for (int l = 0; l < TA_NLISTS; l++) if (l != f && !(done >> l & 1)) strm_send(si, l, sg, ns, 0);
}
/* The scene goes on with new lists (pvr_ta.h TA_GAME_PASSES): all three end with what the pool holds, the TA continues, and the PVR
 * draws what comes now after all of that, over the same depth buffer. Nothing is cut or copied, and the GS order holds between the
 * two passes whatever the list. For a pool full of lists that wait, or a punch-through draw after its list's end.
 * 0: not possible (no scene streams, entries of another open scene in the pool, no pass, vertex room or pointers left): cut. The TA's
 * own pointer position says so after the lists have ended (ta_pass_begin): then the scene is closed as it is (strm_close), and cut. */
static int pass_next(void) {
    if (strm < 0 || ta_pass + 1 >= TA_GAME_PASSES) return 0;
    strip_end(); vq_sync(); seg_close();
    for (int j = 0; j < nseg; j++) for (int l = 0; l < TA_NLISTS; l++)
        if (segs[j].e[l] > segs[j].s[l] && seg_scn[j] != strm && !scn[seg_scn[j]].sent) return 0;
    /* the pool by the bound, and chunks for the next pass: the first strip's, the current state's, some of the other lists */
    if (strm_vram + TA_ENTRY_VRAM * TA_CHUNK * (ta_used - ta_nfree + 8u) > VB_PASS) return 0;
    strm_more = 1;
    const int ok = opb_ok(strm);
    strm_more = 0;
    if (!ok) return 0;
    strm_ends = ta_keepz = 1; strm_end(strm); strm_ends = ta_keepz = 0;
    for (int l = 0; l < TA_NLISTS; l++) { ta_release(l); lserial[l] = 0; }
    nseg = 0;                                               /* no segment holds an entry any more */
    uint32_t w;
    ta_opb_words(256u, 256u, &w);
    strm_ow += w; strm_ptrs += strm_ptr; strm_ptr = strm_draw = 0; memset(ta_opb_tile, 0, sizeof ta_opb_tile);
    strm_l = -1;
    if (!ta_pass_begin()) { strm_done = strm_ended = (1u << TA_NLISTS) - 1; opb_short = 1; return 0; }
    strm_done = strm_ended = 0; rs_late = 0; scn[strm].tr_seen = scn[strm].pt_seen = 0;
    S.passes++;
    strm_lim();
    late_end(); gs_pvr_vu_fgen = 0;
    memset(scn[strm].cm, 0, sizeof scn[strm].cm); memset(scn[strm].cr, 0, sizeof scn[strm].cr);   /* new lists: no strip, no clip yet */
    if (seg_ensure(scn[strm].tgt, 0)) emit_none(&scn[strm]);
    return 1;
}
/* The game's present (PS2Skeleton_vfunc10 0x500D50): the copy of the back buffer to the display from a packet of its own (func_00500C10),
 * the DISPFB write (our flip), then the kick of the main packet: the first VIF1 chain after a flip is the whole next picture, HUD
 * included, and all the game draws until the copy is over with it. The rest of the update, 25 to 40 %, is logic. Its
 * scene used to end at the copy: the PVR stood still during the logic, and the next picture's first spill, soon after the flip, waited for
 * its render (buffer set 0). Now it ends with that chain. (The copy packet also clears the back buffer, after its copy: the next
 * picture's.) Only a flush of the main packet by hand (PS2Skeleton_vfunc11) could draw into it
 * after that: the picture then goes on from its capture as after any cut (the colour, not the depth), is counted, and CE_WARY pictures (twice
 * as many after each further time, 128 times at most) end at the copy again. After CE_CALM good ones the count starts anew. (It
 * never did: a few such pictures anywhere could cost up to 76,800 later ones the PVR's time beside the logic. None was ever seen in a run.) */
static void ce_miss(void) {
    static uint32_t n, lv;
    lv = ce_calm >= CE_CALM ? 0 : lv < 7 ? lv + 1 : 7; ce_calm = 0;
    if (++n <= 4 || !(n & 63)) printf("PVR-NOTE: draw into the picture its chain had ended #%lu\n", (unsigned long)n);
    zcarry = 1;                                             /* it takes the depth masks along */
    gs_pvr_ce_wary = CE_WARY << lv; ce_tgt = -1;   /* twice as long each time: a mode that does it in every picture loses few */
}
void dc_gs_pvr_chain_end(void) {         /* a VIF1 DMA chain has been worked off (dc_ps2hw.c) */
    DC_TP_SYNC();                        /* (the game may write the chain's memory again) */
    if (ce_n++ || !nscn || full) return; /* (full: to the framebuffer at the flip) */
    if (gs_pvr_ce_wary) { gs_pvr_ce_wary--; return; }
    ce_calm++;
    VU_SCLOSE();
    strip_end(); vq_sync(); seg_close();
    int si = strm;
    if (si < 0) {                        /* all of it still in the pool: the open scene of a target that is not shown itself, if it is a large one */
        for (int k = 0; k < nscn; k++) if (scn[k].order == 0 && !scn[k].drop && scn[k].tgt != ce_disp && scn_entries(k) > TA_SET1_MAX) si = k;
        if (si < 0) return;
    }
    const int t = scn[si].tgt;
    if (!scene_seal(si, 0, 1)) return;                      /* (no VRAM for its capture: at the copy, as before) */
    if (!scn[si].sent) { sealed_send(); sent_free(); strm_lim(); }
    if (tg[t].latest >= 0) ce_tgt = t;                      /* (one flat colour: nothing to lose) */
    late_end(); memset(lserial, 0, sizeof lserial); dirty = 1; geo.ok = 0;
}
static void strm_close(void) {   /* the streamed scene is sealed: the rest of its lists, render */
    const int si = strm;
#ifndef DC_NOSTATS
    opb_scan(si, TA_OPB_RUN);
#endif
    strm = -1;
    ta_strm_last();
    if (strm_ended != (1u << TA_NLISTS) - 1) strm_end(si);   /* (all ended: pass_next) */
#ifndef DC_NOSTATS
    ta_strm_est = strm_ptrs + strm_ptr;
#endif
    strm_done = strm_ended = strm_wc = strm_wb = 0; rs_n = 0; rs_z = 1.0f;
    const int full = strm_cut | (RG_CUT & strm_rg);
    if (full || strm_in > TA_POOL_ENTRIES) { strm_last[1] = strm_last[0]; strm_last[0] = full ? ~0u : strm_in; strm_bdl[1] = strm_bdl[0]; strm_bdl[0] = full ? ~0u : strm_bd; }
    const uint32_t stg = dc_game_stage ? dc_game_stage() : 0;
    strm_small = !strm_cut && strm_in <= VB_ROOM / TA_ENTRY_VRAM / 2 ? strm_small + 1 : 0;
    if (stg != strm_stg || strm_small >= STRM_SMALL) { strm_pk = strm_bk = 0; for (int i = 0; i < 2 && !full; i++) if (strm_last[i] == ~0u) strm_last[i] = 0; }   /* (a cut long ago) */
    {
        const uint32_t was = gs_pvr_uv_next;
        gs_pvr_uv_next = (strm_last[0] > strm_last[1] ? strm_last[0] : strm_last[1]) > VB_ROOM / 8 * 7 / (VB_PACKED + strm_pk);   /* (uv16) */
        if (was > gs_pvr_uv_next) strm_bdl[0] = strm_bdl[1] = ~0u;     /* (the entries to come store more than those did) */
    }
    strm_stg = stg;
    strm_cut = 0;
    ta_strm_vram = strm_vram;
    ta_close();
    scn[si].sent = 1; S.scenes++; S.frame_scenes++; S.rtt_scenes++; S.strm_kib += strm_bytes >> 10;
    DC_STAT(strm_less += strm_bytes - strm_vram);
    strm_l = -1;
    sent_free();
    strm_lim();
}
/* Room for `need` entries of the current state's list, or in unused chunks alone (all). */
static int pool_has(uint32_t need, int all) { return all ? ta_free_chunks() * TA_CHUNK >= need : ta_avail(cur.list, need); }
static void strm_more_rest(void) {   /* strm_rest was too little */
    const uint32_t r = rd_n ? rd_b / rd_n + 1 : 0; uint32_t p = VB_PACKED + strm_pk;
    p = r > p ? r : p + 1;
    if (p > TA_ENTRY_VRAM) p = TA_ENTRY_VRAM;
    if (p > VB_PACKED) strm_pk = p - VB_PACKED;
    if (strm_bdl[0] != ~0u && strm_bdl[1] != ~0u && strm_bk < 15) strm_bk++;
}
/* None of it helped: the scene is cut. opb_short: for its object pointers. */
static void strm_flush(void) {
    if (opb_short) {
        S.flush_opb++;
#ifndef DC_NOSTATS
        ta_strm_ref++;
#endif
    }
    strm_cut = strm >= 0 && strm_vram + POOL_VRAM > VB_NOW;
    if (strm_cut && !(RG_CUT && strm_rg)) strm_more_rest();
    DC_STAT(S.flush_vb += (unsigned)strm_cut);
    batch_flush(1);
    opb_short = 0;
}
/* The lists that wait hold most of the pool: what the streamed one gives back is a few chunks, gone after a batch or two (a strip run asks
 * for three unused ones, dc_strip.c ROOM), and each of those would be a spill with its pointer check (boss stages: 90 a frame of 80 entries
 * each, 5.5 ms). The streamed list ends instead, and a waiting one goes. Not the translucent list: opaque draws still go on in it. */
#define WAIT_MAX (TA_NCHUNKS * 3u / 4u)
static int strm_tight(void) {
    return strm >= 0 && strm_l >= 0 && strm_l != TA_TR && ta_used - ta_nfree - (ta_cnt[strm_l] + TA_CHUNK - 1) / TA_CHUNK > WAIT_MAX;
}
/* What waits for the translucent list's end leaves little of the pool: from now on the draws of the other lists go into it as well (late_tr), what they hold
 * stays in the pool to the scene's end. So a pool full of waiting entries no longer cuts a scene (night 0x4E: 370 of 1,800 pictures' worth). */
static void strm_shut(int now) {
    if (!strm_waits() || (!now && ta_used - ta_nfree + SHUT_ROOM / 2 <= TA_NCHUNKS - SHUT_ROOM)) return;
    strip_end(); vq_sync(); seg_close();
    strm_done |= LIST_ALL & ~(1u << TA_TR);
    DC_STAT(S.shut++);
    strm_lim();
    late_tr();
}
/* The vertex buffer's end by the bound: what waits is counted at 40 bytes an entry, up to 110 KiB, and stores some 70. The lists take no more, so they are packed
 * now, in place, and the count takes the place of the bound (strm_wb, strm_wc; the segments' credit makes it strm_send's bound too). Once a scene. */
static int strm_known(void) {
    if (strm < 0 || strm_l != TA_TR || ta_pass + 1 < TA_GAME_PASSES || strm_wc) return 0;
    strm_shut(1);
    strip_end(); vq_sync(); seg_close();
    if (!opb_off) opb_scan(strm, TA_OPB_RUN);                             /* to the lists' ends: what came since the last one is moved below ta_opb_i, and would never be counted */
    const tgt_t *const T = &tg[scn[strm].tgt];
    for (int l = 0; l < TA_TR; l++) {
        ta_seg_t sg[SEG_MAX]; const uint32_t ns = seg_ranges(strm, sg); uint32_t n0 = 0, n = 0, k = 0;
        for (uint32_t j = 0; j < ns; j++) { n0 += sg[j].e[l] - sg[j].s[l]; strm_bd -= sg[j].le[l] - sg[j].ls[l]; }
        if (!n0) continue;
        uv_want = 1;
        const uint32_t r = ta_pack(l, sg, ns, T->pw, T->ph);
        for (uint32_t j = 0; j < ns; j++) n += sg[j].e[l] - sg[j].s[l];
        for (int j = 0; j < nseg; j++) if (seg_scn[j] == strm) {
            segs[j].e[l] = sg[k].e[l]; segs[j].ls[l] = 0; segs[j].le[l] = k++ ? 0 : n * TA_ENTRY_VRAM - r;
        }
        strm_in += n0 - n; strm_bd += n0 * TA_ENTRY_VRAM - r; strm_wb += r;   /* (strm_send counts n and r) */
        if (n) strm_wc += (ta_cnt[l] + TA_CHUNK - 1) / TA_CHUNK;   /* (none left: the scene does not hold the list any more) */
    }
    strm_lim();
    return strm_wc != 0;
}
/* The vertex buffer's end by the count: entries sent unread are in it at the bound, up to all that strm_rest left over, and a picture a little larger than the last
 * two was cut with room to spare. The TA's register says what is stored: it takes the count's place. 1: room was gained. (VB_REG: strips on their way through the TA.) */
#define VB_REG 1024u
static int strm_reg(void) {
    return 0;                                   /* off: no console has run it yet, and in the emulator the register never moves */
    if (strm < 0) return 0;
    const uint32_t v = ta_vb_sent();
    if (!v || v + 2u * VB_REG > strm_vram) return 0;
    if (RG_CUT && !strm_rg) strm_more_rest();
    strm_vram = v + VB_REG; strm_rg = 1;
    strm_lim();
    return 1;
}
/* The pool has not: stream a list if that makes room (cur.list may change: strm_next), else go on with new lists, else flush the batch. */
static void pool_short(uint32_t need, int all) {
    opb_short = 0;
    if (strm >= 0 && strm_l >= 0 && !ta_cnt[strm_l] && opb_lim < TA_NCHUNKS) {   /* only lists that wait have grown up to opb_lim: decide again */
        strip_end(); vq_sync(); seg_close();
        if (opb_ok(strm)) { strm_lim(); if (pool_has(need, all)) return; }
    }
    if (!opb_short && strm_tight()) {
        strip_end(); vq_sync(); seg_close();             /* (strm_next's owners are the closed segments') */
        if (strm_next() && pool_has(need, all)) return;
    }
    if (!opb_short) {
        list_spill(1);
        if (!opb_short) strm_shut(!pool_has(need, all));
        if (pool_has(need, all)) return;
    }
    while (!opb_short && strm_next()) if (pool_has(need, all)) return;
    if (!opb_short && strm_reg() && pool_has(need, all)) return;
    if (!opb_short && pass_next() && pool_has(need, all)) return;
    if (!opb_short && strm_known() && pool_has(need, all)) return;
    strm_flush();
}

extern int dc_fskip_flip(int busy) __attribute__((weak));
/* The perf line in front of the picture (src/prof/dc_hud.c): the last strip of the scene that goes to the screen. */
extern uint32_t dc_hud_line(void **t) __attribute__((weak));
static __attribute__((noinline)) void line_put(int ti) {
    void *t;
    const uint32_t w = dc_hud_line ? dc_hud_line(&t) : 0;
    if (!w || !seg_ensure(ti, 0)) return;
    if (ta_avail(TA_TR, 5 + CLIP_ROOM)) {
        clip_to(&scn[cur_scn], TA_TR, NULL, 0);
        const hdr_in_t H = { .list = TA_TR, .src = PVR_BLEND_SRCALPHA, .dst = PVR_BLEND_INVSRCALPHA, .zcmp = PVR_DEPTHCMP_ALWAYS, .znowr = 1,
                             .tex = 1, .fmt = PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_VQ_ENABLE | PVR_TXRFMT_TWIDDLED, .w = 1024, .h = 16, .ptr = t };
        uint32_t d[8] = { 0 };
        hdr_words(d, &H); ta_put32(TA_TR, d);
        for (uint32_t i = 0; i < 4; i++) {
            const float v[5] = { 32.0f + (float)(int)(i & 1 ? w : 0), i & 2 ? 24.0f + 16.0f : 24.0f, 1.0f, i & 1 ? (float)(int)w * (1.0f / 1024.0f) : 0.0f, i & 2 ? 1.0f : 0.0f };
            d[0] = i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX; memcpy(d + 1, v, sizeof v); d[6] = 0xFFFFFFFFu; d[7] = 0;
            ta_put32(TA_TR, d);
        }
    }
    seg_close();
}
/* End of a flip window whose GS work is a skipped game frame's (dc_fskip_flip; the game's packets run one frame after
 * its displayer calls, dc_gfx_policy.c): nothing is rendered or presented (the PVR keeps showing the last
 * rendered picture) and no state may act as if the frame's scenes were drawn or its display were seen:
 *  - every scene is dropped; the targets' content state goes back to the committed values (tk[]), so the next rendered
 *    frame copies / samples the captures that really hold content, and the displayed target is not re-presented as a
 *    flat colour or an old capture (the clear-only scenes of a skipped frame left flat = 1);
 *  - the per-presented-frame clocks do not tick: texture park ageing (park_age), screen-capture idle release
 *    (scr_idle_free) and the VRAM tenants that grow into free VRAM (zvram, raw ANON tier, L2 code cache) wait for a
 *    rendered frame, whose VRAM demand is the real one;
 *  - uploads, CLUT loads and GS memory overwrites of the frame stay (GS memory state, not rendering).
 * A scene already streaming to the TA (list_spill) is rendering into its capture: it is sealed as usual and commits. */
static void skip_flip(void) {
    seg_close();
    int keep = -1;
    if (strm >= 0) { keep = scn[strm].tgt; scene_seal(strm, 0, 0); }
    else keep = ce_tgt;                                     /* rendered already */
    ce_tgt = -1;
    for (int si = 0; si < nscn; si++) {
        if (!scn[si].drop && !scn[si].sent) { if (scn[si].bg_kind == 1) S.bgcopy--; else if (scn[si].bg_kind == 2) S.flat_bg--; }   /* counters: backgrounds rendered */
        scn[si].drop = 1;
    }
    for (int i = 0; i < TGT_MAX; i++) {
        if (i == keep) { tk[i].latest = tg[i].latest; tk[i].flat = tg[i].flat; tk[i].flat_col = tg[i].flat_col; if (tg[i].latest >= 0) tk[i].w = scr_w[tg[i].latest]; continue; }
        tg[i].latest = tk[i].latest; tg[i].flat = tk[i].flat; tg[i].flat_col = tk[i].flat_col;
        if (tg[i].screen && tk[i].latest >= 0) scr_w[tk[i].latest] = tk[i].w;
        if (tg[i].latest >= 0 && !*tgt_bufp(&tg[i], tg[i].latest)) tg[i].latest = tk[i].latest = -1;   /* buffer gone */
    }
    gs_pvr_stats.scenes = 0; S.frame_scenes = 0; S.fskip++;
#ifndef DC_NOSTATS
    uc.skup += S.uploads - uc.mark; uc.mark = S.uploads;
#endif
    DC_STAT(cut_stat());
    ta_frame_end();
    batch_reset();
    for (int i = 0; i < TGT_MAX; i++) { tg[i].nscenes = 0; tg[i].sampled = 0; }
    frame_prims = 0; dirty = 1; geo.ok = 0; pt_lock = 0; vn = 0; vq_end = 0; zc.n = 0;
    zq_reap();
    vram_snap();
    S.frames++;
    if (S.frames % REPORT_FRAMES == 0) dc_gs_pvr_report();
}
#ifndef DC_NOSTATS
static int copy_no(int line) {            /* why the title's copy stays: each new reason, the first 12 */
    static int last, said;
    if (line != last && said < 12) { last = line; said++; printf("GS-PVR: title: the copy to the display stays (gs_pvr.c:%d), picture %u\n", line, S.frames); }
    return 0;
}
#define COPY_NO copy_no(__LINE__)
#else
#define COPY_NO 0
#endif
/* d: the displayed target's open scene.  1: it held nothing but the game's copy of a back buffer drawn at the display's size (tgt_geometry `full`), pixel for
 * pixel, all of it, in white, and that picture is not sent yet: it goes to the framebuffer in d's place.  Anything else in d (a fade, a second draw), a picture that
 * went on from a capture or that something else reads too: 0, the copy stays. */
static __attribute__((noinline)) int copy_gone(const int d) {
    const scn_t *const s = &scn[d];
    int b = -1, tex = 0;
    if (strm >= 0 || s->src >= 0 || nseg >= SEG_MAX) return COPY_NO;
    for (int k = 0; k < nscn; k++) if (k != d && !scn[k].drop && tg[scn[k].tgt].screen) {
        if (scn[k].reads & s->reads) return COPY_NO;
        if (s->reads == 1u << (scn[k].dst & 31) && scn[k].dst >= 0) { if (b >= 0) return COPY_NO; b = k; }
    }
    if (b < 0 || scn[b].src >= 0 || scn[b].sent || scn[b].to_fb || scn[b].order <= 0 || !tgt_back(&tg[scn[b].tgt])) return COPY_NO;
    tgt_t *const B = &tg[scn[b].tgt];
    if (B->open >= 0 || B->latest == scn[b].dst || tgt_wext(B) != 640.0f) return COPY_NO;
    const uint32_t tcw = ((uint32_t)(uintptr_t)scr_buf[scn[b].dst] & 0x7FFFFF) >> 3;
    float area = 0.0f, x[4], y[4]; uint32_t n = 0, skip = 1, amin = 0;
    for (int j = 0; j < nseg; j++) if (seg_scn[j] == d) {
        if (segs[j].s[TA_PT] != segs[j].e[TA_PT]) return COPY_NO;
        /* (the game blends its copy: it lies in the translucent list, ta_pass.h tz_lead moves it when the scene is sent) */
        for (int l = 0; l < TA_NLISTS; l++) for (uint32_t i = segs[j].s[l]; i < segs[j].e[l]; i++) {
            const uint32_t *const e = ta_entry(l, i); const float *const f = (const float *)(const void *)e;
            if (e[0] >> 29 == 4) {
                skip = !(e[1] >> 29);                               /* emit_none's */
                n = 0;
                if (skip) continue;
                const uint32_t bl = e[2] >> 26;
                if (!(e[0] & 8) || (e[3] & 0x1FFFFF) != tcw || tex++ || e[1] >> 29 != PVR_DEPTHCMP_ALWAYS) return COPY_NO;
                if (bl == (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA) && (e[2] >> 19 & 1) && (e[2] >> 6 & 1)) amin = e[2] >> 20 & 1 ? 255 : 0;
                else if (bl != (PVR_BLEND_ONE << 3 | PVR_BLEND_ZERO)) return COPY_NO;
            } else if (e[0] >> 29 != 7) return COPY_NO;
            else if (!skip) {
                const float u = f[4] * (float)tgt_tw(B, scn[b].dst) - f[1], v = f[5] * (float)B->th - f[2];
                if (n > 3 || e[6] >> 24 < amin || (e[6] & e[6] >> 8 & e[6] >> 16 & 255) != 255 || (e[7] & 0xFFFFFF) || !(fabsf(u) < 1.5f) || !(fabsf(v) < 1.5f)) return COPY_NO;
                x[n] = f[1]; y[n++] = f[2];
                if (e[0] >> 28 & 1) {                                /* a strip's end: a rectangle */
                    if (n != 4 || x[0] != x[2] || x[1] != x[3] || y[0] != y[1] || y[2] != y[3]) return COPY_NO;
                    area += fabsf((x[1] - x[0]) * (y[2] - y[0])); n = 0;
                }
            }
        }
    }
    if (tex != 1 || !(fabsf(area - 640.0f * 480.0f) < 1500.0f)) return COPY_NO;
    scn[d].order = ++seal_ctr; scn[d].drop = 1;
    tgt_t *const D = &tg[s->tgt]; D->open = -1; D->latest = -1; D->flat = 0;
    const tgt_t was = *B;                                         /* (cleared since, for the next picture) */
    B->open = (int8_t)b; scn[b].order = 0;
    line_put(scn[b].tgt);
    scene_seal(b, 1, 0);
    B->latest = was.latest; B->flat = was.flat; B->flat_col = was.flat_col;
    return 1;
}
void dc_gs_pvr_flip(void) {
    DC_STAT(draw_thd = thd_get_current());
    { extern volatile uint32_t dc_hw_beat __attribute__((weak)); if (&dc_hw_beat) dc_hw_beat++; DC_CRUMB(CR_FLIP, dc_hw_beat, 0); }   /* hang reporter (dc_hwwatch.c) */
    VU_SCLOSE();
#ifdef DC_FPU_DETECT
    {   /* game frame: re-arm FPU traps after a native fallback, per-site summary every 600 flips (src/fpu) */
        extern void dc_fpu_ee_tick(void); extern void dc_fpu_ee_report(void); static unsigned nf;
        dc_fpu_ee_tick(); if (++nf % 600 == 0) dc_fpu_ee_report();
    }
#endif
    strip_end();
    ce_n = 0;
    const int fskip = dc_fskip_flip ? dc_fskip_flip(frame_prims || nscn) : 0;   /* frame skip (dc_gfx_policy.c; weak: backend-only harnesses) */
    if (!frame_prims && !nscn) { S.flip_empty++; return; }
    zcarry = 0;
    if (fskip) { skip_flip(); return; }   /* skipped game frame: nothing rendered, presented or aged */
#ifndef DC_NOSTATS
    uc.mark = S.uploads;
#endif
    ce_tgt = -1;
    pd_sync(); park_age();   /* per presented frame: the game writes DISPFB more than once per frame (DISPFB2 + DISPFB1); an empty
                   * write must not age parked textures, or a texture released in frame N is freed before its
                   * re-upload in frame N+1 */
    seg_close();
    /* displayed target: the FBP just put on DISPFB, else the last drawn screen-class target */
    int disp = -1;
    for (int i = 0; i < TGT_MAX; i++) if (tg[i].used && tg[i].fbp == gs.disp_fbp && (tg[i].open >= 0 || tg[i].nscenes)) disp = i;
    if (disp < 0) for (int i = 0; i < TGT_MAX; i++)
        if (tg[i].used && tg[i].screen && (tg[i].open >= 0 || tg[i].nscenes) && (disp < 0 || tg[i].lastdraw > tg[disp].lastdraw)) disp = i;
    ce_disp = disp;
    for (int si = 0; si < nscn; si++) if (scn[si].order == 0 && scn[si].tgt != disp) scene_seal(si, 0, 0);
    if (disp >= 0) {
        tgt_t *D = &tg[disp];
        if (D->open >= 0 && D->open == strm) { scene_seal(strm, 0, 0); S.present++; }   /* streamed: rendered into its capture */
        if (D->open < 0 && (D->latest >= 0 || D->flat)) { seg_ensure(disp, 0); seg_close(); }   /* content only in the capture / flat */
#ifndef DC_NOSTATS
        if (D->open >= 0) { const uint32_t n = scn_entries(D->open); uc.dsp++; uc.dsp_n += n; if (n > uc.dsp_max) uc.dsp_max = n; }
#endif
        if (D->open >= 0 && !(full && copy_gone(D->open))) { line_put(disp); scene_seal(D->open, 1, 0); }
    }
    gs_pvr_stats.entries[0] = ta_cnt[0]; gs_pvr_stats.entries[1] = ta_cnt[1]; gs_pvr_stats.entries[2] = ta_cnt[2];
    int on_screen = batch_submit();
    gs_pvr_stats.gif_ns = S.build_ns - gs_pvr_stats.build_mark; gs_pvr_stats.build_mark = S.build_ns;
    gs_pvr_stats.scenes = S.frame_scenes; S.frame_scenes = 0;
    {   static unsigned r0, b0, f0, c0;
        gs_pvr_stats.rtt = S.rtt_scenes - r0; gs_pvr_stats.bgcopy = S.bgcopy - b0; gs_pvr_stats.flat_bg = S.flat_bg - f0; gs_pvr_stats.clear_only = S.clear_only - c0;
        r0 = S.rtt_scenes; b0 = S.bgcopy; f0 = S.flat_bg; c0 = S.clear_only; }
    DC_STAT(cut_stat());
    ta_frame_end();
    batch_reset();
    for (int i = 0; i < TGT_MAX; i++) { tg[i].nscenes = 0; tg[i].sampled = 0; tk[i].latest = tg[i].latest; tk[i].flat = tg[i].flat; tk[i].flat_col = tg[i].flat_col; if (tg[i].latest >= 0) tk[i].w = scr_w[tg[i].latest]; }
    frame_prims = 0; dirty = 1; geo.ok = 0; pt_lock = 0; vn = 0; vq_end = 0; zc.n = 0;
    if (__builtin_expect((dc_game_title && dc_game_title()) != full, 0)) {
        static uint8_t wait;                /* off after 4 pictures in any case: no other mode is drawn this way */
        int held = 0;
        for (int i = 0; i < TGT_MAX; i++) held |= tgt_back(&tg[i]) && tg[i].latest >= 0 && scr_stamp[tg[i].latest] + 1 >= frame_no;
        if (!held || (full && ++wait > 4)) { full ^= 1; wait = 0; }
    }
    if (on_screen) { fc_snap[frame_no & 7] = pvr_flips(); frame_no++; dc_gfx_stats.part_prev = dc_gfx_stats.part_frame; dc_gfx_stats.part_frame = 0;
                     dc_gfx_stats.frames++; if (dc_gfx_stats.part_prev > dc_gfx_stats.part_hw) dc_gfx_stats.part_hw = dc_gfx_stats.part_prev; }
    scr_idle_free();
    zq_reap();
    vram_snap();
    if (dc_zvram_grow && dc_zvram_grow(av_snap)) vram_snap();       /* first zvram zframes given back earlier (src/mem/dc_zvram.c) */
    if (dc_vm_vraw_grow && dc_vm_vraw_grow(av_snap)) vram_snap();   /* then the ANON pages the codec refuses (src/mem/dc_vmem.c raw tier) */
    if (dc_cold_l2_grow && dc_cold_l2_grow(av_snap)) vram_snap();   /* free VRAM above a margin -> code-page cache (src/mem/dc_cold.c) */
    S.frames++;
    if (S.frames % REPORT_FRAMES == 0) dc_gs_pvr_report();
}

/* Display log (make GSDISP=N: DC_GSDISP_LOG = number of DISPFB writes covered; off by default): every new PMODE / SMODE2 / DISPFB1/2 /
 * DISPLAY1/2 value (complete 64-bit writes) and, at each DISPFB write, the render targets drawn since the previous
 * one (FRAME FBP/FBW/PSM, last XYOFFSET and SCISSOR, targets sampled while drawing it, local->local transfers),
 * printed when that pattern changes. Shows how a game presents: FBP flips, DBX/DBY flips in one FBP, front-buffer
 * drawing, or offscreen drawing + copy. */
#ifdef DC_GSDISP_LOG
static void disp_log(uint32_t a, const uint64_t *gspriv) {
    static uint32_t ndisp, nlines, rep, l2l_prev; static uint64_t last[0x18]; static uint8_t seen[0x18]; static char prev[400];
    uint32_t off = a & 0x1FF8, r = off >> 3;
    if (!(a & 4) || off > 0xA0 || nlines >= 160) return;          /* complete value: after the high word */
    int isfb = off == 0x70 || off == 0x90;
    if (isfb && ++ndisp > DC_GSDISP_LOG) return;
    uint64_t v = gspriv[r];
    if (!seen[r] || last[r] != v) {
        seen[r] = 1; last[r] = v; nlines++;
        if (isfb) printf("GS-DISP: w%u DISPFB%d fbp %03x fbw %u psm %u dbx %u dby %u\n", (unsigned)ndisp, off == 0x90 ? 2 : 1,
                         (unsigned)(v & 0x1FF), (unsigned)((v >> 9) & 0x3F), (unsigned)((v >> 15) & 0x1F),
                         (unsigned)((v >> 32) & 0x7FF), (unsigned)((v >> 43) & 0x7FF));
        else if (off == 0x80 || off == 0xA0)
            printf("GS-DISP: w%u DISPLAY%d dx %u dy %u magh %u magv %u dw %u dh %u\n", (unsigned)ndisp, off == 0xA0 ? 2 : 1,
                   (unsigned)(v & 0xFFF), (unsigned)((v >> 12) & 0x7FF), (unsigned)((v >> 23) & 15), (unsigned)((v >> 27) & 3),
                   (unsigned)((v >> 32) & 0xFFF), (unsigned)((v >> 44) & 0x7FF));
        else printf("GS-DISP: w%u reg %02x = %08x%08x\n", (unsigned)ndisp, (unsigned)off, (unsigned)(v >> 32), (unsigned)v);
    }
    if (!isfb) return;
    char b[400]; int n = 0;
    for (int i = 0; i < TGT_MAX && n < 340; i++) {
        tgt_t *T = &tg[i];
        if (!T->used || !T->dstates) continue;
        n += snprintf(b + n, sizeof b - n, " [fbp %03x w%u psm %u xy %u:%u,%u:%u sc %u-%u,%u-%u samp %02x]", (unsigned)T->fbp,
                      (unsigned)T->fbw, (unsigned)T->psm, (unsigned)((T->dxy & 0xFFFF) >> 4), (unsigned)(T->dxy & 15),
                      (unsigned)(((T->dxy >> 32) & 0xFFFF) >> 4), (unsigned)((T->dxy >> 32) & 15),
                      (unsigned)(T->dsc & 0x7FF), (unsigned)((T->dsc >> 16) & 0x7FF), (unsigned)((T->dsc >> 32) & 0x7FF),
                      (unsigned)((T->dsc >> 48) & 0x7FF), (unsigned)T->dsamp);
    }
    if (S.l2l != l2l_prev && n < 360) n += snprintf(b + n, sizeof b - n, " l2l %u (sbp %04x -> dbp %04x)", (unsigned)(S.l2l - l2l_prev),
                                                (unsigned)(l2l_last & 0x3FFF), (unsigned)((l2l_last >> 32) & 0x3FFF));
    if (!n) snprintf(b, sizeof b, " (no draws)");
    if (strcmp(b, prev)) {
        char st[96]; int m = 0;
        for (int i = 0; i < TGT_MAX && m < 80; i++) if (tg[i].used && tg[i].dstates) m += snprintf(st + m, sizeof st - m, " %u", (unsigned)tg[i].dstates);
        st[m] = 0;
        if (rep) printf("GS-DISP: (same pattern x%u)\n", (unsigned)rep);
        printf("GS-DISP: w%u frames %u disp %03x:%s | states%s\n", (unsigned)ndisp, S.frames, (unsigned)gs.disp_fbp, b, st);
        memcpy(prev, b, sizeof prev); rep = 0; nlines++;
    } else rep++;
    for (int i = 0; i < TGT_MAX; i++) { tg[i].dstates = 0; tg[i].dsamp = 0; }
    l2l_prev = S.l2l;
}
#endif

/* DISPFB1/2 write = the game's flip point. PS2 games write DISPFB once per frame when they flip; a changed FBP is a
 * double-buffer flip. Sonic Unleashed rewrites the SAME FBP every frame (PS2Skeleton_vfunc10 -> func_004FFC00 /
 * func_004FF8F0: DISPFB1 = FBP of the displayed buffer, b12 boot: 2644 writes, 1 FBP change) - the PS2 shows that
 * buffer continuously, so the frame is complete at that write. Each write therefore presents what was drawn since the
 * last present (dc_gs_pvr_flip returns at once when nothing was drawn: the 2nd..4th writes of one flip are empty). */
void dc_gs_pvr_priv_write(uint32_t a, const uint64_t *gspriv) {
    VU_SCLOSE();
    uint32_t off = a & 0x1FF8;
#ifdef DC_GSDISP_LOG
    disp_log(a, gspriv);
#endif
    if (off == 0x80 || off == 0xA0) {     /* DISPLAY1/2: DW (VCK units) / (MAGH+1), DH+1 lines / (MAGV+1) */
        uint64_t d = gspriv[off >> 3]; uint32_t magh = (d >> 23) & 15, magv = (d >> 27) & 3, dw = (d >> 32) & 0xFFF, dh = (d >> 44) & 0x7FF;
        if (dw) { gs.disp_w = (dw + 1) / (magh + 1); gs.disp_h = (dh + 1) / (magv + 1); dirty = 1; geo.ok = 0; }
    } else if (off == 0x70 || off == 0x90) {   /* DISPFB1/2 */
        int k = off == 0x90; uint32_t fbp = gspriv[off >> 3] & 0x1FF;
        S.dispfb_w++;
        if (fbp != gs.last_fbp[k]) { gs.last_fbp[k] = fbp; gs.disp_fbp = fbp; S.dispfb_chg++; dc_gs_pvr_flip(); }
        else { S.dispfb_tick++; dc_gs_pvr_flip(); }
    }
}

void dc_gs_pvr_init_params(pvr_init_params_t *p) {
    memset(p, 0, sizeof *p);
    p->opb_sizes[0] = TA_OPB_OP; p->opb_sizes[1] = PVR_BINSIZE_0; p->opb_sizes[2] = TA_OPB_TR;
    p->opb_sizes[3] = PVR_BINSIZE_0; p->opb_sizes[4] = TA_OPB_PT;   /* KOS PVR_BINSIZE_n = n words */
    p->vertex_buf_size = TA_KOS_VBUF;  /* what KOS shares out; ta_init divides it anew (pvr_ta.c ta_sets) */
    p->autosort_disabled = 1;          /* keep GS submission order for translucent polys */
    p->opb_overflow_count = TA_OPB_OVF1;
}
int dc_gs_pvr_init(void) {
    pvr_init_params_t p; dc_gs_pvr_init_params(&p);
    int r = pvr_init(&p);
    {   /* before any other VRAM user (textures, .cold L2 slots): the vertex buffers' former VRAM -> compressed store */
        extern uint32_t dc_zvram_init(uint32_t bytes) __attribute__((weak));
        if (!r && dc_zvram_init) dc_zvram_init(DC_GS_PVR_ZVRAM);
    }
    pvr_set_pal_format(PVR_PAL_ARGB8888);
    PVR_SET(PVR_PT_ALPHA_REF, 0x80);
    PVR_SET(PVR_TEXTURE_MODULO, SCR_STRIDE / 32);   /* screen captures: stride textures (also set per batch_submit) */
    { const float cv = TA_CULL_DET; uint32_t u; memcpy(&u, &cv, 4); PVR_SET(PVR_OBJECT_CLIP, u); }   /* FPU_CULL_VAL (pvr_ta.h) */
    pvr_set_zclip(0.0f);               /* background depth below every mapped z (>= ZMIN) */
    for (int i = 0; i < VIEW_MAX; i++) views[i].upl = -1;
    for (int i = 0; i < 256; i++) c8lut[i] = i >= 128 ? 255 : (uint8_t)(i * 2);
    for (int i = 0; i < TGT_MAX; i++) { tg[i].open = -1; tg[i].latest = -1; }
    gs.last_fbp[0] = gs.last_fbp[1] = gs.disp_fbp = 0xFFFFFFFFu;   /* first DISPFB write is a flip */
    ta_init();
    return r;
}

/* ---------------- extension interface (gs_pvr_ext.h) ---------------- */
void gs_pvr_set_tex_budget(uint32_t bytes) { VU_SCLOSE(); tex_budget = bytes; }
void gs_pvr_vram_usage(gs_pvr_vram_t *u) {
    VU_SCLOSE();
    u->tex = vram_tex; u->tex_peak = vram_tex_peak; u->rtt = vram_rtt; u->rtt_peak = vram_rtt_peak;
    u->deferred = vram_zq; u->free = (uint32_t)pvr_mem_available(); u->evictions = S.evict;
    u->pal_units_used = 0;
    uint32_t r = retired();
    for (int i = 0; i < 64; i++) if (unit_last[i] > r) u->pal_units_used++;
}
void gs_pvr_zfit(float *a, float *b, int *ok) { VU_SCLOSE(); *a = zc.a; *b = zc.b; *ok = zc.ok; }
