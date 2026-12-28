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
#include "ta_fog.h"
#include "../dma/dc_dma.h"
#include "../platform/dc_hwwatch.h"
#include <../hardware/pvr/pvr_internal.h>   /* KOS pvr_state: ta_sets (relative to its kernel/arch/dreamcast/include) */

uint8_t ta_pool[TA_NCHUNKS << (TA_CHUNK_SHIFT + 5)] __attribute__((aligned(32)));
uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS];
ta_hot_t ta_hot __attribute__((aligned(32))) = { .free = TA_FREE_ALL, .lim = TA_NCHUNKS };
uint32_t ta_opb_i[TA_NLISTS], ta_farn[TA_NLISTS]; int32_t ta_farz[TA_NLISTS];
uint16_t ta_farr[TA_NLISTS][TA_FAR_MAX][2];
uint32_t ta_peak;
uint32_t ta_ovf;
int ta_mode = TA_SUBMIT_DMA;
int ta_is_open;
ta_frame_stats_t ta_last, ta_cur;

static const pvr_list_t list_id[TA_NLISTS] = { PVR_LIST_OP_POLY, PVR_LIST_PT_POLY, PVR_LIST_TR_POLY };

static void pool_reset(void) {
    memset(ta_cnt, 0, sizeof ta_cnt); memset(ta_less, 0, sizeof ta_less); memset(ta_opb_i, 0, sizeof ta_opb_i); memset(ta_farn, 0, sizeof ta_farn); memset(ta_farz, 0, sizeof ta_farz);
    for (int l = 0; l < TA_NLISTS; l++) ta_wp[l] = ta_we[l] = NULL;
    if (ta_cur.chunks > ta_peak) ta_peak = ta_cur.chunks;
    ta_used = 0; ta_free = TA_FREE_ALL;
}
/* The two buffer sets (pvr_ta.h TA_OPB_OVF) in the memory pvr_init gave KOS's two equal ones: the first H bytes of each 4 MiB
 * bank, H = texture_base / 2; texture memory starts behind them as before.
 *   bank 0: vertices (in their end the tile matrix for several passes, ta_multi), bins and overflow, 128 bytes unused, tile matrix of set 0
 *   bank 1: vertices of set 1, framebuffer 0 (both in what KOS took for vertices), then as KOS has it: bins and overflow, tile matrix,
 *           framebuffer 1
 * TA_OL_LIMIT is the end of the overflow area, and the TA may store there too (register notes: no other data at that address): 128
 * unused bytes in bank 0, KOS's unused header of 72 bytes before the tile matrix in bank 1.
 * TA_ISP_LIMIT likewise: 128 bytes before the end of either set's vertices, so not set 0's bins nor framebuffer 0.
 * Nothing is drawn yet: only addresses change, then KOS's own code writes the tile matrices and the registers. */
#define TA_ENTRY0 (1u << 28 | 1u << 29)   /* the empty first entry: KOS's, but pre-sorted as all others: the PVR may hang where the sort mode changes between tiles */
static uint32_t ta_multi, ta_single;                   /* tile matrix for several passes; set 0's own */
static void ta_sets(void) {
    if (!pvr_state.valid) return;                           /* host-side tests without a PVR */
    volatile pvr_ta_buffers_t *const a = &pvr_state.ta_buffers[0], *const b = &pvr_state.ta_buffers[1];
    const uint32_t H = pvr_state.texture_base / 2, bins = a->opb_size;
    const uint32_t tm = (H - a->tile_matrix_size) & ~127u, opb = (tm - 128u - bins * (1u + TA_OPB_OVF)) & ~127u;
    if (bins != TA_BINS_BYTES || b->vertex_size < TA_SET1_VBUF + TA_FB_BYTES || opb > tm || opb < DC_GS_PVR_VBUF + 128u) {
        printf("PVR-TA: buffer sets not as planned (half %lu KiB, bins %lu)\n", (unsigned long)(H >> 10), (unsigned long)bins);
        arch_abort();
    }
    const int o = irq_disable();
    for (int j = 0; j < PVR_OPB_COUNT; j++) a->opb_addresses[j] += opb - a->opb;
    a->opb = opb; a->vertex_size = opb - 128u; a->opb_overflow_count = TA_OPB_OVF; a->tile_matrix = tm;
    ta_single = tm; ta_multi = opb - 128u - TA_MULTI_ROOM;
    b->vertex_size = TA_SET1_VBUF - 128u;
    pvr_state.frame_buffers[0].frame = b->vertex + TA_SET1_VBUF;
    pvr_init_tile_matrices(true);                           /* true: no autosort, as dc_gs_pvr_init_params */
    for (int i = 0; i < 2; i++) *(volatile uint32_t *)(PVR_RAM_BASE + pvr_state.ta_buffers[i].tile_matrix) = TA_ENTRY0;
    pvr_sync_view();
    pvr_sync_reg_buffer();
    irq_restore(o);
}
/* On an interlaced TV mode KOS sets the vertical scaler to 0x401 (pvr_init), a 3-line filter against flicker. It works on what the PVR writes,
 * renders to a texture too: a capture blurred, and once more each time a scene went on from it. All renders run at 1:1 (0x400, ta_init), not only
 * those: Sega's bug list (CLX, no. 13, all revisions): when a render that scales down follows one that does not, its end may never be
 * reported, unless the core is reset between them. Every picture is such a pair. VGA has 0x400 anyway.
 * Dither (FB_W_CTRL bit 3) for the screen only: each copy of a capture moved its colours one more RGB565 step; without it a copy gives
 * back the same pixels. ld --wrap: KOS starts every render here, in the PVR interrupt, with none running. */
static uint32_t fbw_kos, fbw_now;
extern uint32_t ta_strm_vram;
static struct { uint32_t n, pass, tgt, v, vm, o, o0, o1, est, scn; } rnd;   /* the render started last (dc_pvr_diag2); the TA's registers are still its own here */
extern void __real_pvr_begin_queued_render(void) __attribute__((weak));   /* test programs without the wrap */
/* Registers that must not be written while the PVR draws (Sega, "Notes concerning Drawing System Registers": FPU_CULL_VAL, FOG_COL_VERT, PALETTE_RAM
 * and more; TEXT_CONTROL is not among them). What it does then is not said. They are written here: before a render starts, none running. Fog: the
 * colour as the scene's last list ended (ta_send_list); no scene is opened before the one before has started, so one word is enough. */
uint32_t ta_fogcol = 0xFF000000u;
static uint32_t fog_q = 0xFF000000u;
/* The fog table (ta_fog.h), as the colours: made as a list ends, written as the render starts, none running: a changed line can touch neither the picture before nor half of
 * this one.  Unchanged: only its scale and colour are written (pvr_init sets those) */
float ta_fogl[2];
static float fog_l[2];
static uint16_t fog_t[128];
static uint32_t fog_d;
static uint8_t fog_new;
static void fog_next(void) {
    fog_q = ta_fogcol;
    if (ta_fogl[1] == 0.0f || (ta_fogl[0] == fog_l[0] && ta_fogl[1] == fog_l[1])) return;
    fog_l[0] = ta_fogl[0]; fog_l[1] = ta_fogl[1];
    fog_d = ta_fog_make(fog_t, fog_l[0], fog_l[1]); fog_new = 1;
}
#define PAL_Q 32u                           /* palette units (16 colours) that wait for the next render */
static uint32_t pal_q[PAL_Q][16], pal_n;
static uint8_t pal_u[PAL_Q];
static void pal_put(uint32_t unit, const uint32_t *e) { for (uint32_t i = 0; i < 16; i++) PVR_SET(PVR_PALETTE_TABLE_BASE + 4 * (16 * unit + i), e[i]); }
static void render_regs(void) {             /* interrupts off */
    const float cv = TA_CULL_DET; uint32_t u;
    memcpy(&u, &cv, 4);
    PVR_SET(PVR_OBJECT_CLIP, u);
    PVR_SET(PVR_FOG_VERTEX_COLOR, fog_q);
    PVR_SET(PVR_FOG_TABLE_COLOR, fog_q);
    if (fog_d) PVR_SET(PVR_FOG_DENSITY, fog_d);
    if (fog_new) { for (uint32_t i = 0; i < 128; i++) PVR_SET(PVR_FOG_TABLE_BASE + 4 * i, fog_t[i]); fog_new = 0; }
    for (uint32_t i = 0; i < pal_n; i++) pal_put(pal_u[i], pal_q[i]);
    pal_n = 0;
}
/* 16 colours of a unit no scene handed over still reads. At once if the PVR stands still, else when it starts the next render: the scene being built
 * at the latest. Queue full: until the running render is over (then all go at once: with a scene open none can start). */
void ta_pal(uint32_t unit, const uint32_t *e) {
    if (pal_n == PAL_Q) ta_wait_idle();
    const int o = irq_disable();
    if (pvr_state.render_busy && __real_pvr_begin_queued_render) { pal_u[pal_n] = (uint8_t)unit; memcpy(pal_q[pal_n++], e, 64); }
    else {
        for (uint32_t i = 0; i < pal_n; i++) pal_put(pal_u[i], pal_q[i]);
        pal_n = 0;
        pal_put(unit, e);
    }
    irq_restore(o);
}
/* A scene for which the TA ran out of room must not be rendered. At TA_OL_LIMIT it raises SB_ISTERR bit 3 and stops storing object pointers, but the links to the
 * blocks it did not write stand in the tiles' lists: the PVR follows whatever lies there, and the render may never end. Bit 2: the same for the vertices
 * (TA_ISP_LIMIT). The bits may be pending still, for the last list's end comes in the same interrupt or before them; so they are read here as well, and the
 * TA's positions too. The scene is dropped: nothing is written to the PVR, no picture is flipped, the last one stays, a target keeps its contents. KOS
 * takes the render for started (it sets render_busy behind this call), held_end ends it when the interrupt's handlers have returned. The TA itself is set up
 * anew by KOS for the next scene, as always. Returns why: 8 / 4 the interrupt's bits, 1 / 2 the position of the pointers / vertices; 0: render it. */
#define TA_ERR (1u << 3 | 1u << 2)
#define HOLLY_ERR (*(volatile uint32_t *)0xA05F6908u)
#define HOLLY_NRM (*(volatile uint32_t *)0xA05F6900u)
extern uint32_t dc_holly_err __attribute__((weak)), dc_ta_err __attribute__((weak)), dc_holly_own __attribute__((weak));   /* src/platform/dc_kosfast.c */
extern void (*dc_holly_end)(void) __attribute__((weak));
uint32_t ta_tight;                          /* gs_pvr.c opb_fits: eighths of the pointer room taken off: 2 more for each scene held, 1 less after TIGHT_N good ones, or TIGHT_Q far from the limit. Not 0: scenes go in pieces (send_tight) */
#define TIGHT_MAX 5u
#define TIGHT_N 256u
#define TIGHT_Q 32u                         /* scenes in a row (some ten pictures) that used less than half of what the last one held ran out of: what made that one large is gone */
#define ODD_MAX 32u                         /* so many scenes with a bit although both positions say that there was plenty of room: then the positions alone count, or no picture would ever come */
static uint32_t tight_n, tight_full, tight_v, odd;   /* good scenes since the last step, one of them past the half, the last one held had too many vertices */
static struct { uint32_t n, why, tgt, o, v; } held;          /* the last one: words behind the start of the overflow area, bytes of vertices */
static int opb_sh = -1;                     /* PVR_TA_OPB_POS << opb_sh = bytes; -1: not usable (opb_unit) */
extern uint32_t dc_game_stage(void) __attribute__((weak)), dc_game_section(void) __attribute__((weak));   /* src/platform/dc_gamecut.c */
static struct { uint32_t n, stage, section, tgt; } scn_ta;   /* the scene in the TA (ta_open): its number; an interrupt cannot ask the game */
dc_holly_rec_t dc_holly_rec[DC_HOLLY_RECS];                  /* dc_hwwatch.h */
volatile uint32_t dc_holly_recs;
void dc_holly_new(uint32_t bits) {          /* interrupts off */
    if (dc_holly_recs >= DC_HOLLY_RECS) return;
    dc_holly_rec_t *const r = &dc_holly_rec[dc_holly_recs];
    const uint32_t v0 = PVR_GET(PVR_TA_VERTBUF_START);
    *r = (dc_holly_rec_t){ .bits = bits, .stage = scn_ta.stage, .section = scn_ta.section, .scene = scn_ta.n, .set = v0 >= 0x400000u, .pass = ta_pass, .tgt = scn_ta.tgt,
        .o = opb_sh < 0 ? ~0u : ((PVR_GET(PVR_TA_OPB_POS) << opb_sh) - PVR_GET(PVR_TA_OPB_INIT)) >> 2, .v = PVR_GET(PVR_TA_VERTBUF_POS) - v0, .draws = pvr_state.render_busy ? rnd.scn : 0 };
    dc_holly_recs++;
}
static uint32_t opb_last = ~0u;              /* overflow words of the last picture's largest scene, by the register (ta_opb_quiet) */
static uint32_t scene_over(uint32_t err) {
    const uint32_t v = PVR_GET(PVR_TA_VERTBUF_POS), pos = opb_sh < 0 ? 0 : PVR_GET(PVR_TA_OPB_POS) << opb_sh, lim = PVR_GET(ta_pass ? PVR_TA_OPB_START : PVR_TA_OPB_END);   /* (a further pass's bins lie at the end of the area) */
    const uint32_t vlim = PVR_GET(PVR_TA_VERTBUF_END), room = opb_sh >= 0 && pos + 4096u < lim && v + 4096u < vlim;
    if (room && (err & TA_ERR) && odd < ODD_MAX && ++odd == ODD_MAX) dc_perf_held_why |= 16;
    if (room && odd == ODD_MAX) err = 0;
    const uint32_t why = (err & TA_ERR) | (uint32_t)(pos > lim) | (uint32_t)(v > vlim) << 1;
    static uint32_t most;                                       /* of the scenes since the last one for the screen */
    const uint32_t words = why | (uint32_t)(opb_sh < 0) ? ~0u : (pos - PVR_GET(PVR_TA_OPB_INIT)) >> 2;
    if (words > most) most = words;
    if (!pvr_state.curr_to_texture) { opb_last = most; most = 0; }
    if (!why) {
        if (!ta_tight) return 0;
        tight_full |= opb_sh < 0 || pos - PVR_GET(PVR_TA_OPB_INIT) > (lim - PVR_GET(PVR_TA_OPB_INIT)) / 2 || (tight_v && v - PVR_GET(PVR_TA_VERTBUF_START) > (vlim - PVR_GET(PVR_TA_VERTBUF_START)) / 2);
        if (++tight_n >= (tight_full ? TIGHT_N : TIGHT_Q)) { tight_n = tight_full = 0; ta_tight--; }
        return 0;
    }
    tight_n = tight_full = 0; tight_v = why & 6; ta_tight = ta_tight + 2 < TIGHT_MAX ? ta_tight + 2 : TIGHT_MAX;
    held.n++; held.why |= why; held.tgt = pvr_state.curr_to_texture ? (uint32_t)pvr_state.to_txr_addr & 0xFFFFFFu : 0;
    held.o = (pos - PVR_GET(PVR_TA_OPB_INIT)) >> 2; held.v = v - PVR_GET(PVR_TA_VERTBUF_START);
    dc_perf_held++; dc_perf_held_why |= why;
    return why;
}
static void held_end(void) { pvr_state.render_busy = 0; genwait_wake_all((void *)&pvr_state.render_busy); }
void __wrap_pvr_begin_queued_render(void) {
    render_regs();
    if (&dc_holly_own && dc_holly_own) {
        const uint32_t e = HOLLY_ERR & TA_ERR, a = dc_ta_err | e;
        if (e) { HOLLY_ERR = e; if (e & ~dc_holly_err) dc_holly_new(e & ~dc_holly_err); dc_holly_err |= e; }
        dc_ta_err = 0;                      /* (the TA gets the next scene after this) */
        if (__builtin_expect(scene_over(a) != 0, 0)) { ta_strm_vram = 0; pvr_state.curr_to_texture = 1; dc_holly_end = held_end; return; }
    }
    const uint32_t w = pvr_state.curr_to_texture ? fbw_kos & ~8u : fbw_kos;
    if (w != fbw_now) { PVR_SET(PVR_FB_CFG_2, w); fbw_now = w; }
    rnd.n++; rnd.scn = scn_ta.n; rnd.pass = ta_pass; rnd.tgt = pvr_state.curr_to_texture ? (uint32_t)pvr_state.to_txr_addr & 0xFFFFFFu : 0; rnd.est = ta_strm_vram; ta_strm_vram = 0;
    { const uint32_t v0 = PVR_GET(PVR_TA_VERTBUF_START); rnd.v = PVR_GET(PVR_TA_VERTBUF_POS) - v0; rnd.vm = PVR_GET(PVR_TA_VERTBUF_END) - v0; }
    rnd.o = PVR_GET(PVR_TA_OPB_POS); rnd.o0 = PVR_GET(PVR_TA_OPB_START); rnd.o1 = PVR_GET(PVR_TA_OPB_END);
    __real_pvr_begin_queued_render();
}
void ta_init(void) {
    ta_sets();
    PVR_SET(PVR_SCALER_CFG, (PVR_GET(PVR_SCALER_CFG) & ~0xFFFFu) | 0x400u);
    fbw_kos = fbw_now = PVR_GET(PVR_FB_CFG_2);
    dc_dma_init();
#ifdef __sh__
    if ((uintptr_t)ta_pool >> 29 != 4) { printf("PVR-TA: the pool is not in P1 (%p): the DMA needs memory that stays\n", (void *)ta_pool); arch_abort(); }
#endif
    pool_reset();
    ta_ovf = 0;
    printf("PVR-TA: chip revision %lx, system bus %lx\n", (unsigned long)(PVR_GET(PVR_REVISION) & 0xFFFF), (unsigned long)(*(volatile uint32_t *)0xA05F689Cu & 0xFF));   /* (also in the hang report) */
}
/* The CPU goes on while the TA DMA of a spill runs; a released chunk may still be its source. ta_grow, the only place that hands out a
 * chunk, waits for the last transfer that reads it: ta_tk[] (0: none). Whose turn a chunk is, is decided as if the transfer were over
 * (ta_release), so the pictures do not depend on its speed. */
static dc_dma_ticket ta_tks[TA_NCHUNKS + 1] __attribute__((aligned(32)));
#define ta_tk (ta_tks + 1)
#define ta_tkd ta_tks[0]                     /* a transfer known to be over, and all before it: one question a transfer, not one a chunk */
#ifndef DC_NOSTATS
static uint32_t ck_sum[TA_NCHUNKS], ck_n;   /* four lines of each chunk, those a DMA took: until it is handed out again nobody may write them */
static uint8_t ck_lo[TA_NCHUNKS], ck_hi[TA_NCHUNKS];    /* the chunk's entries it took: others may be another scene's, still being written */
static uint32_t ck_lines(uint32_t c) {
    uint32_t h = 0, e = c * 7u % (TA_CHUNK / 4);
    for (uint32_t i = 0; i < 4; i++, e += TA_CHUNK / 4) {
        const uint32_t *p = (const uint32_t *)(const void *)(ta_pool + (((c << TA_CHUNK_SHIFT) + e) << 5));
        if (e >= ck_lo[c] && e < ck_hi[c]) for (int k = 0; k < 8; k++) h = (h << 5 | h >> 27) + p[k];
    }
    return h;
}
/* Entries a to b - 1 of the pool sent; not the run's last one, `end` (ta_pass.h tz_rest writes a clip over it, after its transfer) */
static void ck_take(uint32_t a, uint32_t b, uint32_t end) {
    if (b == end) b--;
    for (uint32_t c = a >> TA_CHUNK_SHIFT; c <= (b - 1) >> TA_CHUNK_SHIFT && b > a; c++) {
        const uint32_t o = c << TA_CHUNK_SHIFT;
        ck_lo[c] = (uint8_t)(a > o ? a - o : 0); ck_hi[c] = (uint8_t)(b - o < TA_CHUNK ? b - o : TA_CHUNK);
        ck_sum[c] = ck_lines(c);
    }
}
#endif
static void guard_line(uint32_t n, const char *what, uint32_t a, uint32_t b, uint32_t c);
static void bus_free(const char *what);
static void ta_sync(void);
static void ends_again(void);
#ifdef DC_BENCH
#define TA_AT(k, call) do { const uint32_t w_ = dc_perf_pw[DCW_TA]; call; dc_perf_ta_at[k] += dc_perf_pw[DCW_TA] - w_; } while (0)
#else
#define TA_AT(k, call) do { call; } while (0)
#endif
static __attribute__((noinline)) uint32_t *grow_wait(uint32_t *const p, const dc_dma_ticket t) {
    TA_AT(DCT_POOL, dc_dma_wait(DC_DMA_PVR, t));
    ta_tkd = t;
    return p;
}
/* chunk c is list l's i-th */
static inline __attribute__((always_inline)) uint32_t *chunk_take(const int l, const uint32_t c, const uint32_t i) {
    ta_used++; ta_free &= ~(1u << c);
    DC_STAT(if (c >= ta_cur.chunks) ta_cur.chunks = c + 1);
    uint32_t *const p = (uint32_t *)(ta_pool + (c << (TA_CHUNK_SHIFT + 5)));
    ta_we[l] = p + 8 * TA_CHUNK;
    ta_chunk[l][i] = (uint16_t)c;
    ta_whole[c] = 0;
    const dc_dma_ticket t = ta_tk[c];
#ifndef DC_NOSTATS
    if (t) {
        dc_dma_wait(DC_DMA_PVR, t);
        if (ck_lines(c) != ck_sum[c]) guard_line(++ck_n, "pool chunk written while the DMA reads it", c, (uint32_t)l, t);
        ck_sum[c] = ck_hi[c] = 0;
        ta_tk[c] = 0;                                       /* (its sum is compared once; for the wait an old number does no harm) */
    }
#endif
    if (__builtin_expect((int32_t)(ta_tkd - t) < 0, 0) && t) return grow_wait(p, t);   /* (t 0: none; numbers are given out in order) */
    return p;
}
uint32_t ta_more(int l) {
    const uint32_t c = (uint32_t)((uint8_t *)ta_we[l] - ta_pool) >> (TA_CHUNK_SHIFT + 5);
    if (ta_used >= ta_lim || c >= TA_NCHUNKS || !(ta_free >> c & 1)) return 0;
    chunk_take(l, c, (ta_cnt[l] + ta_room(l)) >> TA_CHUNK_SHIFT);
    return 1;
}
uint32_t *ta_grow(int l) {
    const uint32_t us = ta_used, fr = ta_free, low = fr & -fr;
    if (us >= ta_lim) return NULL;                          /* the streamed scene's budget (ta_free_chunks), TA_NCHUNKS at most */
    const float f = (float)(int32_t)low;                    /* the bit's number is the exponent (-2^31 for the last) */
    uint32_t c;
    memcpy(&c, &f, 4); c = (c >> 23 & 255) - 127;
    return ta_wp[l] = chunk_take(l, c, ta_cnt[l] >> TA_CHUNK_SHIFT);   /* ta_cnt[l] is a multiple of TA_CHUNK here */
}
void ta_cut(int l, uint32_t n) {
    const uint32_t have = (ta_cnt[l] + ta_room(l)) >> TA_CHUNK_SHIFT, c = (n - 1) >> TA_CHUNK_SHIFT;
    for (uint32_t i = have; i-- > c + 1;) { ta_free |= 1u << ta_chunk[l][i]; ta_used--; }
    ta_we[l] = ta_entry(l, c << TA_CHUNK_SHIFT) + 8 * TA_CHUNK;
    ta_wp[l] = ta_we[l] - 8 * (((c + 1) << TA_CHUNK_SHIFT) - n); ta_cnt[l] = n;
}

/* ---------------- kick guard ----------------
 * Every PVR render this backend starts goes through ta_open .. ta_close. The guard checks the kick against what the
 * hardware needs and reports each violation on serial as a "PVR-GUARD:" line (tests: expect_absent, so a Flycast run
 * that would hang or corrupt a console fails):
 *  - bad target: a render-to-texture kick without a buffer, with a zero size or a stride below the width / not a
 *    multiple of 4 px. KOS pvr_scene_begin_rtt refuses those WITHOUT starting a scene (the previous scene's list state
 *    stays and the data would go to a closed scene); the scene is not kicked (ta_open returns 0, nothing sent);
 *  - render timeout: pvr_wait_ready gave up (100 ms) - the PVR did not finish / start the previous render;
 *  - header of another list: the TA takes a list's type from its first header. The end of a translucent list that begins with an
 *    opaque header is signalled as the opaque list's, and KOS waits for the translucent one for ever (render timeouts without end);
 *  - YUV overlap: a render started while the movie YUV converter was converting a frame. STARTRENDER resets the
 *    converter on hardware (Flycast models it since 2026-02, 805d014b5): the rest of the frame lands from the texture
 *    base again. ta_yuv_begin / ta_yuv_end keep the PVR idle around every conversion; the movie player reports a
 *    frame the converter did not complete (ta_yuv_end(0)) and a kick from another thread while a conversion runs is
 *    held back until it ends.
 * Lines: the first 8 of each kind, then every 64th (counts in the line). */
static uint32_t g_bad, g_yuv, g_hold;
uint32_t ta_guard_n;
static void guard_line(uint32_t n, const char *what, uint32_t a, uint32_t b, uint32_t c) {
    ta_guard_n++;
    if (n <= 8 || !(n & 63)) printf("PVR-GUARD: %s #%lu (%lu %lu %lu)\n", what, (unsigned long)n, (unsigned long)a, (unsigned long)b, (unsigned long)c);
}
#ifndef DC_NOSTATS
void ta_guard_type(int l, uint32_t pcw) { static uint32_t n; if ((pcw >> 24 & 7) != (uint32_t)list_id[l]) guard_line(++n, "header of another list (list, word)", (uint32_t)l, pcw, 0); }
void ta_guard_bg(uint32_t what) { static uint32_t n; guard_line(++n, "scene begun without its background", what, ta_room(TA_OP), ta_free_chunks()); }
#endif
volatile int ta_yuv_busy;                   /* a movie frame is being converted (ta_yuv_begin .. ta_yuv_end) */
static kthread_t *volatile yuv_thd;
static uint32_t g_tmo;
static void render_tmo(void) {              /* a wait for the PVR gave up after KOS's 100 ms: HUD T, serial, hang report at the 20th */
    dc_perf_rtmo++;
    guard_line(++g_tmo, "render timeout", ta_last.lbytes[0], ta_last.lbytes[1], ta_last.lbytes[2]);
    if (g_tmo == 20 && dc_hw_report) {      /* PVR hung (hardware rejects something Flycast accepts): the hang report
                                             * (dc_hwwatch.c) now, its pvr line (dc_pvr_diag) names the awaited scene */
        static const char *const l[1] = { "PVR HANG: 20 render timeouts" };
        dc_hw_report(l, 1);
    }
}
/* One of KOS's two waits, counted by cause: until the render before has ended (KOS keeps its start and length), then until that
 * picture is shown (KOS starts no render to the display before the flip), else until the TA has worked off the lists. */
static int kos_wait(int rend) {
    const int o = irq_disable();
    const int busy = pvr_state.render_busy, flip = !pvr_state.curr_to_texture && (busy ? !pvr_state.was_to_texture : pvr_state.render_completed);
    const uint64_t s = pvr_state.rnd_start_time;
    irq_restore(o);
    const uint64_t t0 = timer_ns_gettime64();
    const int r = rend ? pvr_wait_render_done() : pvr_wait_ready();
    const uint64_t t1 = timer_ns_gettime64();
    uint64_t d = t0;                        /* the render's end */
    if (busy) {
        d = pvr_state.render_busy && pvr_state.rnd_start_time == s ? t1 : s + pvr_state.rnd_last_len;
        if (d < t0) d = t0; else if (d > t1) d = t1;
    }
    const uint32_t all = (uint32_t)((t1 - t0) / 1000u), a = (uint32_t)((d - t0) / 1000u);
    dc_perf_pvr(DCW_REND, a);               /* perf line (src/prof/dc_hud.c) */
    dc_perf_pvr(flip ? DCW_FLIP : DCW_TA, all - a);
    return r;
}
static int wait_ready(void) {               /* pvr_wait_ready with the timeout reported */
    const int r = kos_wait(0);
    if (r >= 0) return 0;
    render_tmo();
    return -1;
}
/* Until every kicked scene is rendered (with a scene open here: the earlier one). KOS's waits give up after 100 ms, and the callers
 * write or free what the PVR may still read: wait again, however long it takes, each timeout reported. */
uint32_t ta_wait_idle(void) {               /* returns us */
    const uint32_t t0 = (uint32_t)timer_us_gettime64();
    while (pvr_state.render_busy || (!ta_is_open && pvr_state.ta_busy)) {
        if (!ta_is_open) dc_dma_wait(DC_DMA_PVR, dc_dma_last(DC_DMA_PVR));      /* (KOS's wait does not look after the queue) */
        if (kos_wait(pvr_state.render_busy) < 0) { render_tmo(); ends_again(); }
    }
    return (uint32_t)timer_us_gettime64() - t0;
}
/* A large scene needs set 0. Called with the last scene's render started (ta_open: the TA is idle), so if set 1 is next, set 0 is
 * the one being rendered; when that is done the TA can have it again. */
static uint32_t last_rtt, lw, lh, ls;  /* hang report: the scene whose render is awaited */
static uint32_t last_n, open_n;        /* its pool entries, those of the scene to open (0: streamed, not known yet) */
uint32_t ta_set_waits, ta_set_wait_us;
static void ta_set0(uint32_t rtt, uint32_t rw, uint32_t rh) {
    if (!pvr_state.ta_target) return;
    const uint32_t t = ta_wait_idle();
    ta_set_wait_us += t;
#ifndef DC_NOSTATS
    if (ta_set_waits < 4 || !(ta_set_waits & 63))
        printf("PVR-NOTE: wait for set 0 #%lu, %lu us: %s %lux%lu, %lu entries, behind %s %lux%lu, %lu entries (0: streamed)\n", (unsigned long)ta_set_waits + 1, (unsigned long)t,
               rtt ? "target" : "display", (unsigned long)rw, (unsigned long)rh, (unsigned long)open_n, last_rtt ? "target" : "display", (unsigned long)lw, (unsigned long)lh, (unsigned long)last_n);
#else
    (void)rtt; (void)rw; (void)rh;
#endif
    bus_free("TA registers written beside its DMA");
    const int o = irq_disable();
    pvr_state.ta_target = 0;
    pvr_sync_reg_buffer();
    irq_restore(o);
    ta_set_waits++;
}
/* Before the movie player feeds the YUV converter: no render may start until ta_yuv_end. Renders start in the PVR
 * interrupt once a scene's lists are in (ta_busy) and the previous render is done / flipped; so the last kicked scene
 * must have started (pvr_wait_ready) and finished (pvr_wait_render_done). With a scene open here (list streaming:
 * its lists are not complete, its render cannot start before ta_close) only the earlier render is waited for. Kicks
 * from other threads wait in ta_open until ta_yuv_end. */
void ta_yuv_begin(void) {
    yuv_thd = thd_get_current();
    ta_yuv_busy = 1;
    ta_wait_idle();
    dc_dma_wait(DC_DMA_PVR, dc_dma_last(DC_DMA_PVR));   /* channel 2 too: the converter's registers must not change while it runs (docs/DMA.md) */
}
void ta_yuv_end(int complete) {
    ta_yuv_busy = 0; yuv_thd = NULL;
    if (!complete) guard_line(++g_yuv, "YUV frame cut by a render start", 0, 0, 0);
}

/* ---------------- object pointers ----------------
 * The renderer's bound (gs_pvr.c opb_ok). Sent data: the TA's own position, exact. Its unit is not documented for certain (KOS
 * prints it << 2: words), so it is taken from the register itself: after the list init, before a scene's first data, it holds
 * the start value just written, in its own unit. Anything else there, or a value outside the overflow area: 0, the estimate
 * alone (Flycast: bytes, never advances). */
static void opb_unit(void) {                /* ta_open, for every scene */
    static int said;
    const uint32_t init = PVR_GET(PVR_TA_OPB_INIT), pos = PVR_GET(PVR_TA_OPB_POS);
    const int sh = !init ? -1 : pos == init ? 0 : pos << 2 == init ? 2 : -1;
    if ((sh != opb_sh || !said) && said < 4) {
        said++;
        printf("PVR-TA: pointer register %lx at start %lx: %s\n", (unsigned long)pos, (unsigned long)init, sh < 0 ? "not usable, estimate" : sh ? "words" : "bytes");
    }
    opb_sh = sh;
}
uint32_t ta_opb_sent(void) {
    if (opb_sh < 0) return 0;
    TA_AT(DCT_REG, ta_sync());              /* what is still on its way is not in the register: the bound would be too low */
    const uint32_t init = PVR_GET(PVR_TA_OPB_INIT), pos = PVR_GET(PVR_TA_OPB_POS) << opb_sh;
    if (pos > PVR_GET(PVR_TA_OPB_END)) return 2u * TA_OPB_CAP;      /* full: nothing more fits (the scene will not be rendered: scene_over) */
    return pos > init ? (pos - init) >> 2 : 0;
}
uint32_t ta_vb_sent(void) {
    if (opb_sh < 0) return 0;
    TA_AT(DCT_REG, ta_sync());
    return PVR_GET(PVR_TA_VERTBUF_POS) - PVR_GET(PVR_TA_VERTBUF_START);   /* (Flycast: never advances) */
}
int ta_opb_quiet(uint32_t sent, uint32_t wait) {
    if ((opb_sh < 0) | (ta_tight != 0) | (opb_last > TA_OPB_QUIET)) return 0;
    if (!sent) return 1;
    const uint32_t w = ta_opb_sent();
    return w <= TA_OPB_QUIET && w + w / 16u * (32u * wait / sent) <= TA_OPB_QUIET;
}
uint32_t ta_opb_mid(uint32_t sent) { return (opb_sh < 0) | (ta_tight != 0) | (opb_last > TA_OPB_MID) | (sent < TA_POOL_ENTRIES / 2) ? 0 : ta_opb_sent(); }
/* Data in the pool: per chunk one run of entries is cut into objects as the TA does (<= 6 triangles, the tiles
 * of the object's box) and scaled to the chunk. With TA_OPB_RUN a full pool reads 384 of its 4096 entries. The user clip
 * is not applied (too high there).
 * One large object can stand for a hundred others, and a wall close by comes from the near-plane path: the chunks this has written to are read whole (ta_whole,
 * dc_strip.c near_batch). (Not those where the run shows a large object: they would no longer stand for the ones where it has just missed them, and the sum was
 * half of the truth in ta_pack_host.c's dense scenes.) */
uint16_t ta_opb_tile[TA_NLISTS][TA_TILES] __attribute__((aligned(32))), ta_opb_pool[TA_NLISTS][TA_TILES] __attribute__((aligned(32)));
uint32_t ta_opb_draw[TA_NLISTS];
#define OPB_BIG 30u                         /* tiles: send_tight leaves such objects out first */
uint8_t ta_whole[TA_NCHUNKS];
/* The larger boxes of one ta_opb_est as differences: + k at the first tile and behind the last one, - k behind each side; summed over
 * rows and columns they are the k's of every tile (modulo 2^16, as the counts). All 0 between two calls. */
#define OPB_BOX_MIN 9u
static uint16_t opb_box[TA_TILES / 20 + 1][20 + 1] __attribute__((aligned(32)));
#pragma GCC push_options
#pragma GCC optimize("O2")
static __attribute__((noinline)) void opb_boxes(uint16_t *h) {
    uint32_t col[20 + 1] = { 0 };
    for (uint32_t r = 0; r < TA_TILES / 20; r++) {
        uint16_t *d = opb_box[r]; uint32_t *c = col, k = 0;
        for (uint32_t x = 20; x; x--) { const uint32_t v = *c + *d; *d++ = 0; *c++ = v; k += v; *h = (uint16_t)(*h + k); h++; }
        *d = 0;
    }
    memset(opb_box[TA_TILES / 20], 0, sizeof opb_box[0]);
}
#define TA_OPB_FAR 3.0e38f
uint32_t ta_opb_est(int l, uint32_t s, uint32_t e, uint32_t run) {
    int boxes = 0;
    uint32_t sum = 0, qn = 0, qm = 0, q = 256;       /* q: n / m, 1/256, rounded up; divided again only for others (most chunks are full) */
    while (s < e) {
        uint32_t n = TA_CHUNK - (s & (TA_CHUNK - 1));
        if (n > e - s) n = e - s;
        uint32_t m = n > run && !ta_whole[ta_chunk[l][s >> TA_CHUNK_SHIFT]] ? run : n;
        const uint32_t *p = ta_entry(l, s + (n - m) / 2), *const pe = p + 8 * m;
        if (m == n) q = 256, qn = 0; else if ((n ^ qn) | (m ^ qm)) { qn = n; qm = m; q = ta_udiv(256u * n + m - 1, m); }
        const uint16_t k = (uint16_t)(q >> 6);                      /* quarter pointers a sampled one stands for */
        uint32_t t = 0, dv = 0, rep = 0, most = 8 * 8;   /* dv: vertices of the objects on the target; rep: of this object, the one before's last; most: words of the others */
        float ax = TA_OPB_FAR, ay = ax, bx = -ax, by = bx, vx = 0.0f, vy = 0.0f, px = 0.0f, py = 0.0f;   /* box, vertex, previous: pixels */
        do {
            const uint32_t *const o = p, *oe = p + most, *a = p + 8;      /* a: read ahead, by two entries (one comes too late for the loop) */
            if (oe > pe) oe = pe;
            __builtin_prefetch(a);
            uint32_t w, nv = rep;
#if defined(__sh__)                                                 /* the loop below: 17 cycles a vertex for GCC's 28 */
            __asm__("mov.l @%[p]+,%[w]\n\tcmp/hs %[v],%[w]\n\tbf 8f\n"
                "1:\tfmov.s @%[p]+,%[x]\n\tfcmp/gt %[x],%[ax]\n\tfmov.s @%[p]+,%[y]\n\tbt 4f\n"
                "2:\tfcmp/gt %[bx],%[x]\n\tadd #20,%[p]\n\tbt 5f\n"
                "3:\tfcmp/gt %[y],%[ay]\n\tadd #32,%[a]\n\tbt 6f\n"
                "10:\tfcmp/gt %[by],%[y]\n\tpref @%[a]\n\tbt 7f\n"
                "11:\tcmp/hs %[e],%[w]\n\tbt 9f\n\tcmp/eq %[p],%[q]\n\tbt 9f\n"
                "\tmov.l @%[p]+,%[w]\n\tfmov %[x],%[px]\n\tcmp/hs %[v],%[w]\n\tbt/s 1b\n\tfmov %[y],%[py]\n"
                "8:\tbra 9f\n\tadd #28,%[p]\n"
                "4:\tbra 2b\n\tfmov %[x],%[ax]\n5:\tbra 3b\n\tfmov %[x],%[bx]\n6:\tbra 10b\n\tfmov %[y],%[ay]\n7:\tbra 11b\n\tfmov %[y],%[by]\n9:"
                : [p] "+r"(p), [a] "+r"(a), [w] "=&r"(w), [x] "+f"(vx), [y] "+f"(vy), [px] "+f"(px), [py] "+f"(py), [ax] "+f"(ax), [bx] "+f"(bx), [ay] "+f"(ay), [by] "+f"(by)
                : [q] "r"(oe), [v] "r"(0xE0000000u), [e] "r"(0xF0000000u), "m"(*(const uint32_t (*)[])p) : "t");
#else
            for (;;) {
                w = p[0];
                if (__builtin_expect(w < 0xE0000000u, 0)) { p += 8; break; }
                px = vx; py = vy;
                vx = ((const float *)(const void *)p)[1]; vy = ((const float *)(const void *)p)[2];
                p += 8;
                a += 8; __builtin_prefetch(a);
                if (__builtin_expect(vx < ax, 0)) ax = vx;
                if (__builtin_expect(vx > bx, 0)) bx = vx;
                if (__builtin_expect(vy < ay, 0)) ay = vy;
                if (__builtin_expect(vy > by, 0)) by = vy;
                if (p == oe || w >= 0xF0000000u) break;
            }
#endif
            if (w < 0xE0000000u) nv--;
            nv += (uint32_t)((uintptr_t)p - (uintptr_t)o) >> 5;
            const int x0 = (int)(ax * (1 / 32.0f) + 1.0f), y0 = (int)(ay * (1 / 32.0f) + 1.0f), x1 = (int)(bx * (1 / 32.0f) + 1.0f), y1 = (int)(by * (1 / 32.0f) + 1.0f);   /* tiles + 1 (0: before the first) */
            if (nv >= 3 && x1 > 0 && y1 > 0 && x0 <= 20 && y0 <= 15) {
                dv += nv - rep;
                const uint32_t a = x0 > 0 ? (uint32_t)x0 - 1 : 0, c = (x1 < 20 ? (uint32_t)x1 : 20) - a;
                uint32_t r = y0 > 0 ? (uint32_t)y0 - 1 : 0;
                const uint32_t nr = (y1 < 15 ? (uint32_t)y1 : 15) - r, nt = nr * c;
                t += nt;
                if (nt >= OPB_BOX_MIN) {
                    uint16_t *const h = &opb_box[r][a], *const g = h + 21 * nr;
                    boxes = 1;
                    h[0] += k; h[c] -= k; g[0] -= k; g[c] += k;
                } else {
                    uint16_t *h = &ta_opb_pool[l][20 * r + a];
                    r = nr;
                    do {
                        uint32_t u = c;
                        do *h++ += k; while (--u);
                        h += 20 - c;
                    } while (--r);
                }
            }
            if (nv == 8 && w - 0xE0000000u < 0x10000000u) {         /* the next object repeats the last two vertices */
                rep = 2; most = 8 * 6;
                ax = vx < px ? vx : px; bx = vx < px ? px : vx; ay = vy < py ? vy : py; by = vy < py ? py : vy;
            } else { rep = 0; most = 8 * 8; ax = ay = TA_OPB_FAR; bx = by = -TA_OPB_FAR; }
        } while (p != pe);
        sum += t * q >> 8;
        ta_opb_draw[l] += dv * q >> 8;
        s += n;
    }
    if (boxes) opb_boxes(ta_opb_pool[l]);
    return sum;
}
#pragma GCC pop_options
void ta_opb_add(int l) {                    /* ta_opb_tile += ta_opb_pool, two tiles at a time (no carry: 16,383 pointers fit a tile) */
    typedef uint32_t __attribute__((may_alias)) u32a_t;
    u32a_t *d = (u32a_t *)(void *)ta_opb_tile[l]; const u32a_t *p = (const u32a_t *)(const void *)ta_opb_pool[l];
    for (uint32_t t = TA_TILES / 2u; t; t--) { const uint32_t v = *p++; if (v) *d += v; d++; }
}
/* Blocks behind the first one of a tile's list of q quarter pointers (1 or more) and its end mark: the first block holds B - 1 of them and the link,
 * every further one B - 1 more (chk_close counts the same way). (n - 1) / (B - 1) with n = (q + 3) / 4 is (q - 1) / (4 (B - 1)); c is 2^32 / that, rounded up. */
#define OPB_INV(B) ((uint32_t)((1ull << 32) / (4u * ((B) - 1u)) + 1u))
static inline uint32_t opb_blocks(uint32_t q, uint32_t c) { return (uint32_t)((uint64_t)(q - 1u) * c >> 32); }
#pragma GCC push_options
#pragma GCC optimize("O2")
uint32_t ta_opb_words(uint32_t k, uint32_t kp, uint32_t *sent) {
    uint32_t a = 0, v = 0, w = 0;
    const uint32_t m = k > kp ? k : kp;                             /* (both 256 or more) */
    for (int l = 0; l < TA_NLISTS; l++) {
        const uint32_t B = l == TA_PT ? TA_OPB_PT : TA_OPB_OP, c = l == TA_PT ? OPB_INV(TA_OPB_PT) : OPB_INV(TA_OPB_OP);
        const uint32_t lim = ((4u * B - 3u) * 256u + m - 1u) / m;   /* below it the first block holds the pointers of all three: no words */
        const uint16_t *ts = ta_opb_tile[l], *tp = ta_opb_pool[l];
        uint32_t la = 0, lv = 0, lw = 0;
        for (uint32_t t = TA_TILES; t; t--) {
            const uint32_t s = *ts++, p = *tp++;
            if (s + p < lim) continue;
            if (s) la += opb_blocks(s, c);
            lv += opb_blocks((s + p) * k >> 8, c); lw += opb_blocks(s + (p * kp >> 8), c);
        }
        a += la * B; v += lv * B; w += lw * B;
    }
    *sent = a;
    return v > w ? v : w;
}
#pragma GCC pop_options
_Static_assert(TA_OPB_OP == TA_OPB_TR, "ta_opb_words");

/* ---------------- TA stream check (dev builds; compiled out with DC_NOSTATS, the dist profile) ----------------
 * Parses every 32-byte entry a sampled scene sends (one in TA_CHK_STRM of the streamed scenes, one in TA_CHK_EVERY of
 * the others: counted apart and odd, a streamed frame is always stream + present) the way the TA does and flags what the
 * real CLX2 handles differently from Flycast (Flycast's TA keeps everything in host memory and its GL rasterizer clips
 * any float). PVR-GUARD lines (pads fail on them):
 *  - bad vertex: x / y / z not finite, or z = 1/w <= 0 (the ISP's depth / perspective planes are then meaningless);
 *  - far vertex: |x| or |y| > TA_XY_LIM, beyond any GS coordinate (the VU1 direct paths once sent unclipped packets with
 *    whole FTOI4 words: millions of pixels; the CLX2 bins / rasterizes them wrongly, Flycast clips them);
 *  - short strip: end-of-strip after fewer than 3 vertices; header inside an open strip; list ended inside a strip;
 *    a list (of a scene) starting with a vertex (the TA has no polygon type for it);
 *  - list type: the first global parameter of a list names another list (the TA latches the list type from it);
 *  - texture: mipmapped non-square (the TSP mip offsets assume u = v), stride + twiddled / mipmapped / paletted,
 *    texture outside the 8 MiB VRAM;
 *  - punch-through blend: a PT header with another pair than SRCALPHA / INVSRCALPHA: a console showed the texels that
 *    fail the alpha test black (boxes around leaves; inferred from photos), Flycast discards them whatever the pair;
 *  - own target: a scene samples the buffer it renders into. The CLX2 writes a tile back before it shades the next, so
 *    what a later tile fetches is already new: a 512 -> 640 stretch repeats itself to the right, every copy 1.25 x as
 *    far out as the one before (console photos 16 and 22 of 2026-12-22). Flycast binds the picture from before the
 *    scene and shows nothing. Allowed: a draw whose every texel is fetched at its own pixel (the background copy, or a 1:1
 *    copy in place): no tile reads another. Everything else counts, also where scn_dst (gs_pvr.c) found no VRAM for a
 *    capture and took the sampled one knowingly: the console's picture is wrong there, whatever the reason.
 *    A small VQ codebook starts below its own block (rec_vram): only its last entry counts;
 *  - OPB: object pointers of the scene (one per strip object, header strip length, per tile its box touches, + end of list)
 *    need more overflow blocks than pvr_init gave (opb_overflow_count x the per-tile bins). The TA then drops objects
 *    from tiles (TA_OL_LIMIT); Flycast has no limit;
 *  - vertex buffer: estimated parameter bytes (12 per unit + 16..28 per stored vertex) past the vertex buffer.
 * PVR-CHECK lines (every 512 frames, not an error): scenes / vertices checked, zero-area triangles (|det| <
 * TA_CULL_DET: the ISP draws them as one-scanline spans unless culled, see gs_pvr.c TA_CULL_DET), the largest
 * |x| / |y| / z, peak OPB overflow use and peak estimated vertex-buffer bytes of one scene.
 * PVR-PEAK line (with every GS-PVR line, and when the stage changes): peaks since the stage began, per CGameSetting stage id: overflow
 * words exact (checker) / from the TA's register (console only) of TA_OPB_CAP, of the largest streamed scene the exact
 * pointers and the renderer's estimate, vertex buffer, streamed scenes checked, scenes ended by the pointer bound. */
#ifndef DC_NOSTATS
#define TA_CHK_EVERY 7u
#define TA_CHK_STRM 31u   /* about 30 ms a scene: at 3 every third update of a statistics disc took 100 ms */
#define TA_TW 20
#define TA_TH 15
static const uint8_t chk_bin[TA_NLISTS] = { TA_OPB_OP, TA_OPB_PT, TA_OPB_TR };     /* words per tile block */
static const uint8_t chk_ltype[TA_NLISTS] = { 0, 4, 2 };                          /* PCW list type of OP, PT, TR */
static uint16_t chk_tiles[TA_NLISTS][TA_TW * TA_TH];
static struct {
    int on;                                   /* this scene is checked */
    uint32_t frame, nscene;
    int hdr_seen[TA_NLISTS];
    int nv, vsize;                            /* vertices in the open strip of the list being sent; stored vertex bytes */
    int sprite;                               /* sprite header: 64-byte vertices (not parsed) */
    int clip, cx0, cy0, cx1, cy1;             /* user clip mode (2 inside) and its tile rectangle */
    float ux0, uy0, ux1, uy1;                 /* open strip unit's box */
    int unit_tris, unit_max;                  /* triangles in the open object / the header's strip length */
    float px[2], py[2];
    uint32_t vbytes, ovf, ptrs;               /* overflow words and object pointers of the passes that have ended */
    /* window stats */
    uint32_t scenes, verts, degen, opb_peak, vb_peak;
    uint32_t tmax, tmax_at, ptrs_peak;        /* most object pointers in one tile (list << 16 | y << 8 | x), most in a scene */
    float xmax, ymax, zmax;
    uint32_t rt0, rt1, rtp;                   /* VRAM the scene renders into (none: empty), its pitch in pixels */
    float ownw, ownh;                         /* the current header samples it: texture size (0: it does not) */
    uint32_t owna;
    int set;                                  /* TA buffer set of the scene (ta_sets) */
    int never, nev, lm, full;                 /* the current header's test is NEVER; the list's last strip has it (or: none yet), its clip mode; opaque strip over all tiles */
    int strm; uint32_t nstrm, reg;            /* a streamed scene; streamed scenes seen; TA_NEXT_OPB use of this scene */
} ck;
static struct { uint32_t stage, ovf, reg, vb, sptr, sest, ns, any; } pk = { .stage = ~0u };   /* PVR-PEAK */
uint32_t ta_guard_own;                        /* guard lines "scene samples its own target" (pvrtest_strm) */
uint32_t ta_strm_open, ta_strm_est, ta_strm_ref;
static uint32_t pk_ref0, pk_sw0, pk_su0;
extern uint32_t dc_game_stage(void) __attribute__((weak));   /* src/platform/dc_gamecut.c */
static uint32_t gc_vtx, gc_strip, gc_hdr, gc_list, gc_tex, gc_opb, gc_vb, gc_far, gc_pt, gc_clip, gc_none;
/* No GS vertex lies beyond: X / Y are 16-bit 12.4 words (0..4096 px) less XYOFFSET, times the screen scale (<= 2) */
#define TA_XY_LIM 16384.0f
static int chk_finite(float f) { uint32_t u; memcpy(&u, &f, 4); return ((u >> 23) & 0xFF) != 0xFF; }
static void chk_unit_close(int l) {           /* bin the finished strip unit into the tiles its box touches */
    if (ck.unit_tris <= 0) { ck.unit_tris = 0; return; }
    int tx0 = (int)ck.ux0 >> 5, ty0 = (int)ck.uy0 >> 5, tx1 = (int)ck.ux1 >> 5, ty1 = (int)ck.uy1 >> 5;
    if (ck.ux0 < 0) tx0 = 0;
    if (ck.uy0 < 0) ty0 = 0;
    if (ck.ux1 < 0) tx1 = -1;
    if (ck.uy1 < 0) ty1 = -1;
    if (tx1 >= TA_TW) tx1 = TA_TW - 1;
    if (ty1 >= TA_TH) ty1 = TA_TH - 1;
    if (ck.clip == 2) {
        if (tx0 < ck.cx0) tx0 = ck.cx0;
        if (ty0 < ck.cy0) ty0 = ck.cy0;
        if (tx1 > ck.cx1) tx1 = ck.cx1;
        if (ty1 > ck.cy1) ty1 = ck.cy1;
    }
    for (int y = ty0; y <= ty1; y++) for (int x = tx0; x <= tx1; x++) { uint16_t *t = &chk_tiles[l][y * TA_TW + x]; if (*t != 0xFFFF) (*t)++; }
    ck.unit_tris = 0;
}
static void chk_box(float x, float y) {
    if (x < ck.ux0) ck.ux0 = x;
    if (x > ck.ux1) ck.ux1 = x;
    if (y < ck.uy0) ck.uy0 = y;
    if (y > ck.uy1) ck.uy1 = y;
}
static const char own_msg[] = "scene samples its own target (texture target list)";
static const char clip_msg[] = "clip change right behind a drawn strip (list, word; 1: rectangle)";   /* gs_pvr.c clip_to */
static void chk_entries(int l, const uint32_t *e, uint32_t n) {
    for (; n; n--, e += 8) {
        const uint32_t pcw = e[0], type = pcw >> 29;
        if (type == 7) {
            if (ck.sprite) { ck.sprite ^= 2; continue; }   /* (sprites: not used by this backend; 2 entries a vertex) */
            if (!ck.hdr_seen[l]) { guard_line(++gc_hdr, "vertex before the list's first header", (uint32_t)l, pcw, 0); ck.hdr_seen[l] = 1; ck.vsize = 28; ck.unit_max = 2; }
            float x, y, z; memcpy(&x, &e[1], 4); memcpy(&y, &e[2], 4); memcpy(&z, &e[3], 4);
            ck.verts++;
            if (ck.ownw > 0) {                             /* own target: 1:1 at its own place? (one line per header) */
                float u, v; memcpy(&u, &e[4], 4); memcpy(&v, &e[5], 4);
                const float dx = u * ck.ownw - x, dy = v * ck.ownh - y;
                if (!(dx < 0.125f && dx > -0.125f && dy < 0.125f && dy > -0.125f)) { ck.ownw = 0; guard_line(++ta_guard_own, own_msg, ck.owna, ck.rt0, (uint32_t)l); }
            }
            if (!chk_finite(x) || !chk_finite(y) || !chk_finite(z) || !(z > 0.0f))
                guard_line(++gc_vtx, "bad vertex (x y z*1e6)", (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, (uint32_t)(int32_t)(z * 1e6f));
            float ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
            if (ax > TA_XY_LIM || ay > TA_XY_LIM) guard_line(++gc_far, "vertex beyond the GS range (x y list)", (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, (uint32_t)l);
            if (ax > ck.xmax) ck.xmax = ax;
            if (ay > ck.ymax) ck.ymax = ay;
            if (z > ck.zmax) ck.zmax = z;
            if (ck.nv == 0) { ck.ux0 = ck.ux1 = x; ck.uy0 = ck.uy1 = y; ck.vbytes += 12; }
            else {
                if (ck.unit_tris >= ck.unit_max) {               /* the unit is full and the strip goes on: the next one repeats 2 vertices */
                    chk_unit_close(l);
                    ck.ux0 = ck.ux1 = ck.px[0]; ck.uy0 = ck.uy1 = ck.py[0]; chk_box(ck.px[1], ck.py[1]);
                    ck.vbytes += 12 + 2 * ck.vsize;
                }
                chk_box(x, y);
            }
            if (ck.nv >= 2) {
                float det = (ck.px[1] - ck.px[0]) * (y - ck.py[0]) - (ck.py[1] - ck.py[0]) * (x - ck.px[0]);
                if (!(det > TA_CULL_DET || det < -TA_CULL_DET)) ck.degen++;
                ck.unit_tris++;
            }
            ck.vbytes += ck.vsize;
            ck.px[0] = ck.px[1]; ck.py[0] = ck.py[1]; ck.px[1] = x; ck.py[1] = y;
            ck.nv++;
            if (pcw & (1u << 28)) {                        /* end of strip */
                if (ck.nv < 3) guard_line(++gc_strip, "strip < 3 vertices", (uint32_t)ck.nv, (uint32_t)l, 0);
                ck.nev = ck.never; ck.lm = ck.clip;
                if (l == TA_OP && ck.never && ck.ux0 <= 0 && ck.uy0 <= 0 && ck.ux1 >= 640 && ck.uy1 >= 480) ck.full = 1;
                chk_unit_close(l);
                ck.nv = 0;
            }
        } else if (type == 4 || type == 5) {
            if (ck.nv) { guard_line(++gc_hdr, "header inside an open strip", (uint32_t)ck.nv, (uint32_t)l, pcw); chk_unit_close(l); ck.nv = 0; }
            if (!ck.hdr_seen[l]++ && ((pcw >> 24) & 7) != chk_ltype[l])
                guard_line(++gc_list, "list type of the first header", (pcw >> 24) & 7, (uint32_t)l, pcw);
            if (l == TA_PT && e[2] >> 26 != (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA)) guard_line(++gc_pt, "punch-through blend (tsp)", e[2], pcw, 0);
            ck.sprite = type == 5;
            ck.clip = (pcw >> 16) & 3; ck.never = !(e[1] >> 29);
            if (ck.hdr_seen[l] == 1) ck.nev = 1;           /* (counted above: the list's first) */
            if (!ck.nev && ck.clip != ck.lm) guard_line(++gc_clip, clip_msg, (uint32_t)l, pcw, 0);
            { static const uint8_t sl[4] = { 1, 2, 4, 6 }; ck.unit_max = sl[(pcw >> 18) & 3]; }
            ck.ownw = 0;
            const int tex = (pcw >> 3) & 1, off = (pcw >> 2) & 1, uv16 = pcw & 1;
            ck.vsize = 12 + 4 + (tex ? (uv16 ? 4 : 8) : 0) + (off ? 4 : 0);
            if (tex) {
                const uint32_t tsp = e[2], tcw = e[3], us = (tsp >> 3) & 7, vs = tsp & 7, fmt = (tcw >> 27) & 7;
                const int mip = (int)(tcw >> 31), vq = (tcw >> 30) & 1, pal = fmt == 5 || fmt == 6;
                const int stride = !pal && ((tcw >> 25) & 1), nontw = !pal && ((tcw >> 26) & 1);
                const uint32_t addr = (tcw & 0x1FFFFF) << 3;
                const uint32_t bpp4 = fmt == 5 ? 1 : fmt == 6 ? 2 : 4;   /* 4-bit units per texel (VQ: below) */
                uint32_t bytes = vq ? ((8u << us) * (8u << vs)) / 4 : ((8u << us) * (8u << vs) * bpp4) / 2;
                if (mip) bytes += bytes / 3 + 8;           /* the smaller levels precede the top level */
                if (vq) bytes += 2048;
                if ((mip && us != vs) || (stride && (!nontw || mip)) || (nontw && mip) || (vq && nontw) || addr + (stride ? 0 : bytes) > (8u << 20))
                    guard_line(++gc_tex, "texture word (tsp tcw)", tsp, tcw, (uint32_t)l);
                if (addr + (vq ? 2040 : 0) < ck.rt1 && addr + (stride ? 640u * 2u * 480u : bytes) > ck.rt0) {
                    if (addr == ck.rt0 && nontw && !vq && !mip && !uv16 && bpp4 == 4 && (stride ? 640u : 8u << us) == ck.rtp) {
                        ck.ownw = (float)(8u << us); ck.ownh = (float)(8u << vs); ck.owna = addr;   /* the vertices decide */
                    } else guard_line(++ta_guard_own, own_msg, addr, ck.rt0, (uint32_t)l);
                }
            }
        } else if (type == 1) {                            /* user tile clip */
            if (ck.hdr_seen[l] && !ck.nev) guard_line(++gc_clip, clip_msg, (uint32_t)l, pcw, 1);
            ck.cx0 = (int)(e[4] & 63); ck.cy0 = (int)(e[5] & 31); ck.cx1 = (int)(e[6] & 63); ck.cy1 = (int)(e[7] & 31);
        }
    }
}
static void chk_open(uint32_t rt, uint32_t bytes, uint32_t pitch) {   /* render target: VRAM offset, size (0: the framebuffer), pitch in pixels */
    ck.rt0 = rt; ck.rt1 = rt + bytes; ck.rtp = pitch; ck.ownw = 0;
    ck.set = pvr_state.ta_target; ck.strm = ta_strm_open != 0; ta_strm_open = 0; ck.reg = 0;
    ck.on = ck.strm ? (ck.nstrm++ % TA_CHK_STRM) == 0 : (ck.nscene++ % TA_CHK_EVERY) == 0;
    if (!ck.on) return;
    memset(chk_tiles, 0, sizeof chk_tiles);
    memset(ck.hdr_seen, 0, sizeof ck.hdr_seen);
    ck.nv = 0; ck.vbytes = 0; ck.sprite = 0; ck.unit_tris = 0; ck.ovf = ck.ptrs = 0;
}
static void chk_list_end(int l, int keep_open) {
    if (!ck.on || keep_open) return;
    { const uint32_t r = ta_opb_sent(); if (r > ck.reg) ck.reg = r; }   /* list still open: this scene's */
    if (ck.nv) { guard_line(++gc_strip, "list ends inside a strip", (uint32_t)ck.nv, (uint32_t)l, 0); chk_unit_close(l); ck.nv = 0; }
}
static void chk_pass(void) {                          /* a pass has ended: its overflow words and object pointers */
    if (!ck.on) return;
    if (!ck.full) guard_line(++gc_none, "no opaque strip over the screen (pass)", ta_pass, last_rtt, 0);   /* gs_pvr.c emit_none */
    ck.full = 0;
    for (int l = 0; l < TA_NLISTS; l++) {
        const uint32_t B = chk_bin[l];
        for (int t = 0; t < TA_TW * TA_TH; t++) {
            const uint32_t n = chk_tiles[l][t] + 1u;  /* + end of list */
            ck.ptrs += n - 1;
            if (n - 1 > ck.tmax) { ck.tmax = n - 1; ck.tmax_at = (uint32_t)l << 16 | (uint32_t)(t / TA_TW) << 8 | (uint32_t)(t % TA_TW); }
            if (n > B) ck.ovf += (n - B + B - 2) / (B - 1) * B;
        }
    }
    memset(chk_tiles, 0, sizeof chk_tiles); memset(ck.hdr_seen, 0, sizeof ck.hdr_seen);
}
static void chk_close(void) {
    if (!ck.on) return;
    chk_pass();
    const uint32_t ovf = ck.ovf, ptrs = ck.ptrs;
    const uint32_t vcap = ck.set ? TA_SET1_VBUF - 128u : TA_VBUF_BYTES - (ta_pass ? TA_MULTI_ROOM : 0u), cap = ck.set ? TA_OPB_CAP / TA_OPB_OVF * TA_OPB_OVF1 : TA_OPB_CAPP(ta_pass);
    const uint32_t pct = (uint32_t)((uint64_t)ovf * 100u / cap);   /* of the set the scene went to */
    if (pct > ck.opb_peak) ck.opb_peak = pct;
    if (ptrs > ck.ptrs_peak) ck.ptrs_peak = ptrs;
    pk.any = 1;
    if (ovf > pk.ovf) pk.ovf = ovf;
    if (ck.reg > pk.reg) pk.reg = ck.reg;
    if (ck.vbytes > pk.vb) pk.vb = ck.vbytes;
    if (ck.strm) { pk.ns++; if (ptrs > pk.sptr) { pk.sptr = ptrs; pk.sest = ta_strm_est; } }
    if (ovf > cap) guard_line(++gc_opb, "OPB overflow (words cap)", ovf, cap, (uint32_t)ck.set);
    if (ck.vbytes > ck.vb_peak) ck.vb_peak = ck.vbytes;
    if (ck.vbytes > vcap) guard_line(++gc_vb, "vertex buffer overflow (est bytes)", ck.vbytes, vcap, (uint32_t)ck.set);
    ck.scenes++;
}
void ta_peak_report(void) {              /* with every GS-PVR line: the last one of a run says how it ended */
    if (!pk.any) return;
    printf("PVR-PEAK: stage 0x%02lX OPB overflow %lu%% (words %lu, TA reg %lu, cap %u) streamed max pointers %lu est %lu, "
           "vbuf %lu of %u KiB, streamed checked %lu, ended by pointer bound %lu; large scenes that waited for their buffer set %lu, %lu us; "
           "passes since boot %lu, waits for the TA before one %lu, longest %lu us\n", (unsigned long)pk.stage,
           (unsigned long)(pk.ovf * 100u / TA_OPB_CAP), (unsigned long)pk.ovf, (unsigned long)pk.reg, (unsigned)TA_OPB_CAP,
           (unsigned long)pk.sptr, (unsigned long)pk.sest, (unsigned long)(pk.vb >> 10), (unsigned)(TA_VBUF_BYTES >> 10),
           (unsigned long)pk.ns, (unsigned long)(ta_strm_ref - pk_ref0), (unsigned long)(ta_set_waits - pk_sw0), (unsigned long)(ta_set_wait_us - pk_su0),
           (unsigned long)dc_perf_passes, (unsigned long)dc_perf_pass_waits, (unsigned long)dc_perf_pass_us);
}
static void chk_frame(void) {
    const uint32_t stg = dc_game_stage ? dc_game_stage() : 0;
    if (pk.stage == ~0u) pk.stage = stg;                /* first frame */
    if (stg != pk.stage) { ta_peak_report(); memset(&pk, 0, sizeof pk); pk.stage = stg; pk_ref0 = ta_strm_ref; pk_sw0 = ta_set_waits; pk_su0 = ta_set_wait_us; }
    if ((ck.frame++ % 512u) == 0 && ck.scenes) {
        printf("PVR-CHECK: %lu scenes %lu verts, zero-area tris %lu, max |x| %d |y| %d z %d, OPB overflow peak %lu%% (pointers %lu, "
               "tile max %lu list %lu at %lu,%lu), vbuf est peak %lu KiB\n",
               (unsigned long)ck.scenes, (unsigned long)ck.verts, (unsigned long)ck.degen, (int)ck.xmax, (int)ck.ymax, (int)ck.zmax,
               (unsigned long)ck.opb_peak, (unsigned long)ck.ptrs_peak, (unsigned long)ck.tmax, (unsigned long)(ck.tmax_at >> 16),
               (unsigned long)(ck.tmax_at & 255), (unsigned long)(ck.tmax_at >> 8 & 255), (unsigned long)(ck.vb_peak >> 10));
        ck.scenes = ck.verts = ck.degen = ck.opb_peak = ck.vb_peak = ck.tmax = ck.tmax_at = ck.ptrs_peak = 0; ck.xmax = ck.ymax = ck.zmax = 0;
    }
}
#define CHK_ENTRIES(l, p, n) do { if (ck.on) { const uint64_t t_ = timer_us_gettime64(); chk_entries((l), (const uint32_t *)(const void *)(p), (n)); dc_perf_chk_us += (uint32_t)(timer_us_gettime64() - t_); } } while (0)   /* not the update's time */
#else
#define CHK_ENTRIES(l, p, n) ((void)0)
#define chk_open(a, n, p) ((void)0)
#define chk_list_end(l, k) ((void)0)
#define chk_close() ((void)0)
#define chk_pass() ((void)0)
#define chk_frame() ((void)0)
#endif

#include "ta_itp.h"      /* did all of a scene arrive at the TA? (stats and bench builds) */

/* TA ranges >= TA_DMA_MIN bytes go through the shared DMA queue (src/dma: SH-4 DMAC ch2, FIFO with texture uploads);
 * smaller ones by store queues. Queued TA transfers reach the TA in submission order, so consecutive DMA ranges are
 * not waited for; anything written to the TA by the CPU (sq_send) first waits for the last one. So behind a DMA the small pieces go by
 * DMA too: up to TA_TAILS rests under TA_DMA_MIN a call (an interrupt each), and a list's end always (list_end). Nothing is waited for but
 * the pool's chunks (ta_grow). The order, and what may go wrong: docs/DMA.md, "A list ends without the CPU". The pool's
 * lines are written back before the first transfer of a run starts. A long run goes in parts, the first of TA_PART chunks: they are the
 * first to be handed out again (ta_release sorts them), so what comes next need not wait for the whole run. */
#define TA_DMA_MIN 4096u
#define TA_TAILS 4u
#define TA_PART 2u                          /* chunks; then 4 times as many, then the rest */
static dc_dma_ticket ta_pending;
static uint32_t ta_tails;                   /* small transfers this call may still send by DMA */
static void bus_free(const char *what) {    /* dev builds: is a TA DMA running where none may? */
#ifndef DC_NOSTATS
    static uint32_t n;
    if (dc_dma_ta_busy()) guard_line(++n, what, (uint32_t)ta_pending, dc_dma_last(DC_DMA_PVR), 0);
#else
    (void)what;
#endif
}
static void ta_sync(void) {
    if (ta_pending) { uint64_t t = DC_STAT_NS(); dc_dma_wait(DC_DMA_PVR, ta_pending); dc_dma_fifo(); if ((int32_t)(ta_pending - ta_tkd) > 0) ta_tkd = ta_pending; ta_pending = 0; ta_cur.dmawait_ns += DC_STAT_NS() - t; }
    bus_free("TA written beside its DMA");
}
/* Something of ours, or a texture upload, is on its way: a store queue burst would have to wait for it. */
static int ta_behind(void) { return ta_pending || dc_dma_busy(DC_DMA_PVR); }
static void sq_send(const void *p, uint32_t n) {
    ta_sync();
    sq_lock((void *)PVR_TA_INPUT);          /* (waits for the uploads: dc_dma_sq). pvr_prim: KOS's pvr_list_dma must be off (dc_platform.c) */
    pvr_prim(p, n);
    sq_unlock();
}
/* Small pieces that are not in the pool: 192 bytes at most, not written again before their transfer is over. */
#define SMALL_N 8u
static uint32_t sm_buf[SMALL_N][48] __attribute__((aligned(32)));
static dc_dma_ticket sm_tk[SMALL_N];
static uint32_t sm_i;
static uint32_t *small_get(void) {
    sm_i = (sm_i + 1) % SMALL_N;
    dc_dma_wait(DC_DMA_PVR, sm_tk[sm_i]);
    sm_tk[sm_i] = 0;
    return sm_buf[sm_i];
}
static void small_put(uint32_t n) {         /* what small_get gave last */
    if (ta_mode == TA_SUBMIT_DMA && ta_behind()) {
        const dc_dma_ticket t = dc_dma_pvr(sm_buf[sm_i], 0, n, DC_DMA_TA, 0, NULL, NULL);
        if (t) { sm_tk[sm_i] = ta_pending = t; ta_cur.dma_xfers++; return; }
    }
    sq_send(sm_buf[sm_i], n);
}
/* n entries from entry `off` of pool chunk c on, chunks that follow each other */
static void send_run(uint32_t c, uint32_t off, uint32_t n, int open) {
    const uint8_t *src = ta_pool + (c << (TA_CHUNK_SHIFT + 5)) + (off << 5);
    uint32_t a = 0, part = TA_PART;
    ta_cur.bytes += 32 * n; ta_cur.xfers++;
    if (ta_mode == TA_SUBMIT_DMA && (32 * n >= TA_DMA_MIN || (ta_tails && ta_behind() && ta_tails--))) {
        dc_dma_wback(src, 32 * n);
        while (a < n) {
            uint32_t e = part * TA_CHUNK - off;
            if (e > n || part > 5 * TA_PART) e = n;
            const dc_dma_ticket t = dc_dma_pvr(src + 32 * a, 0, 32 * (e - a), DC_DMA_TA, DC_DMA_CLEAN, NULL, NULL);
            if (!t) break;                  /* rejected: store queues keep the frame complete */
            for (uint32_t k = (off + a) >> TA_CHUNK_SHIFT; k <= (off + e - 1) >> TA_CHUNK_SHIFT; k++) ta_tk[c + k] = t;
            DC_STAT(ck_take((c << TA_CHUNK_SHIFT) + off + a, (c << TA_CHUNK_SHIFT) + off + e, (c << TA_CHUNK_SHIFT) + off + n));
            ta_pending = t; ta_cur.dma_xfers++;
            a = e; part *= 5;
        }
        if (a == n) return;
    }
    sq_send(src + 32 * a, 32 * (n - a));
}
uint32_t ta_end_clip[TA_NLISTS];
static int ta_lead;                         /* the opaque list is being sent, with the head of the translucent one at its end (ta_pass.h tz_lead) */
/* Entries [s,e) of list l: one transfer per run of chunks that follow each other in the pool. */
static void send_range(int l, uint32_t s, uint32_t e, int open) {
    while (s < e) {
        const uint32_t c0 = ta_chunk[l][s >> TA_CHUNK_SHIFT], off = s & (TA_CHUNK - 1);
        uint32_t c = c0, n = TA_CHUNK - off;
        while (s + n < e && ta_chunk[l][(s + n) >> TA_CHUNK_SHIFT] == ++c) n += TA_CHUNK;
        if (n > e - s) n = e - s;
        CHK_ENTRIES(ta_lead ? TA_OP : l, ta_pool + (c0 << (TA_CHUNK_SHIFT + 5)) + (off << 5), n);
        ITP_ENTRIES(ta_pool + (c0 << (TA_CHUNK_SHIFT + 5)) + (off << 5), n);
        send_run(c0, off, n, open);
        s += n;
    }
}
/* After a scene was not rendered for want of pointer room (ta_tight): set 0's scenes go to the TA piece by piece, and its register says after each how much room is
 * left. A piece that would need more than PART of it loses its large objects (all their vertices on one point outside the picture: no tile, no pointer; the strips,
 * the headers and what follows stay), one that still would not fit loses all. So the picture that comes lacks a wall, but it comes, with the HUD (the last of the
 * translucent list, small objects, for which the last eighth stays free). Words are counted from above: every tile of the piece starts a block. */
static uint32_t tight_words(int l, uint32_t s, uint32_t e) {
    const uint32_t B = l == TA_PT ? TA_OPB_PT : TA_OPB_OP;
    uint32_t w = 0;
    memset(ta_opb_pool[l], 0, sizeof ta_opb_pool[l]);
    ta_opb_est(l, s, e, TA_CHUNK);
    for (uint32_t t = 0; t < TA_TILES; t++) w += ((ta_opb_pool[l][t] + 3u) / 4u + B - 2u) / (B - 1u);
    return w * B;
}
static uint32_t tight_tiles(const float *b) {   /* b: least x, y, largest x, y */
    int v[4];
    for (int i = 0; i < 4; i++) { const float m = i & 1 ? 480.0f : 640.0f, x = b[i] < -32.0f ? -32.0f : b[i] > m ? m : b[i]; v[i] = (int)(x * (1 / 32.0f) + 1.0f) - 1; }
    const int x0 = v[0] < 0 ? 0 : v[0], y0 = v[1] < 0 ? 0 : v[1], x1 = v[2] > 19 ? 19 : v[2], y1 = v[3] > 14 ? 14 : v[3];
    return x1 < x0 || y1 < y0 ? 0 : (uint32_t)((x1 - x0 + 1) * (y1 - y0 + 1));
}
static void tight_drop(int l, uint32_t s, uint32_t e, uint32_t least) {   /* the strips in [s, e) with an object of so many tiles or more */
    uint32_t at = s, n = 0, most = 0;           /* the strip's first vertex; the object's vertices; tiles of its largest object */
    float b[4] = { 0 };
    for (uint32_t i = s; i < e; i++) {
        const uint32_t *const p = ta_entry(l, i);
        if (p[0] < 0xE0000000u) { at = i + 1; n = most = 0; continue; }
        const float x = ((const float *)(const void *)p)[1], y = ((const float *)(const void *)p)[2];
        if (!n++) { b[0] = b[2] = x; b[1] = b[3] = y; }
        if (x < b[0]) b[0] = x;
        if (y < b[1]) b[1] = y;
        if (x > b[2]) b[2] = x;
        if (y > b[3]) b[3] = y;
        const uint32_t end = p[0] >= 0xF0000000u;
        if (n < 8 && !end) continue;
        const uint32_t t = tight_tiles(b);
        if (t > most) most = t;
        if (!end) { i -= 2; n = 0; continue; }  /* the next object repeats two vertices */
        if (most >= least) for (; at <= i; at++) { float *const o = (float *)(void *)ta_entry(l, at); o[1] = o[2] = -64.0f; }
        at = i + 1; n = most = 0;
    }
}
static void send_tight(int l, uint32_t s, uint32_t e, int open) {
    uint16_t keep[TA_TILES];
    const uint32_t kd = ta_opb_draw[l], hard = ((PVR_GET(ta_pass ? PVR_TA_OPB_START : PVR_TA_OPB_END) - PVR_GET(PVR_TA_OPB_INIT)) >> 2) - TA_OPB_OP * TA_TILES;
    const uint32_t part = l == TA_TR ? hard - hard / 8 : hard / 4 * 3;
    memcpy(keep, ta_opb_pool[l], sizeof keep);
    for (uint32_t b; s < e; s = b) {
        b = (s | (TA_CHUNK - 1)) + 1;
        if (b > e) b = e;
        while (b < e && *ta_entry(l, b - 1) < 0xF0000000u) b++;     /* to a strip's end */
        const uint32_t sent = ta_opb_sent();
        if (sent + tight_words(l, s, b) > part) {
            tight_drop(l, s, b, OPB_BIG); dc_perf_held_why |= 32;
            if (sent + tight_words(l, s, b) > hard) tight_drop(l, s, b, 0);
        }
        send_range(l, s, b, open);
    }
    memcpy(ta_opb_pool[l], keep, sizeof keep); ta_opb_draw[l] = kd;
}

#include "ta_texchk.h"   /* are the textures in VRAM what was uploaded? (stats builds) */
static uint64_t open_t0, open_t1;
static uint32_t open_b0;
/* Hang report lines (dc_hwwatch.c). 1: render timeouts, the scene that is opened last (render target WxH / stride, or the framebuffer), its pass / the lists the TA has
 * finished (bits: 1 opaque, 4 translucent, 10 punch-through); KOS's state: r render running (for good: the PVR never ended it), c its picture not shown yet,
 * b lists in and render not started, e lists it waits for (80: TA_HOLD); S: every SB_ISTERR bit since boot; KiB of the last frame by list.
 *    Instead of the KiB, once a scene was not rendered (scene_over): K how many / why, t the last one's target, o its overflow words, v its vertices' bytes.
 * 2: the render started last: number, passes, target, bytes of its vertices / their room, object pointers' end - start / their room, the estimate its streaming went by. */
uint32_t ta_strm_vram;                       /* gs_pvr.c strm_close */
int dc_pvr_diag(char *b, int n) {
    int o = snprintf(b, (size_t)n, "pvr tmo%lu p%lu/%lx ", (unsigned long)g_tmo, (unsigned long)ta_pass, (unsigned long)pvr_state.lists_transferred);
    if (last_rtt) o += snprintf(b + o, (size_t)(n - o), "rtt%lux%lu/%lu", (unsigned long)lw, (unsigned long)lh, (unsigned long)ls);
    else o += snprintf(b + o, (size_t)(n - o), "fb");
    if (o < n) o += snprintf(b + o, (size_t)(n - o), " r%dc%db%de%lx S%lx", pvr_state.render_busy != 0, pvr_state.render_completed != 0, pvr_state.ta_busy != 0,
                             (unsigned long)pvr_state.lists_enabled, (unsigned long)(&dc_holly_err ? dc_holly_err : 0));
    if (held.n && o < n) o += snprintf(b + o, (size_t)(n - o), " K%lu/%lu t%lx o%lu v%lx", (unsigned long)held.n, (unsigned long)held.why, (unsigned long)held.tgt, (unsigned long)held.o, (unsigned long)held.v);
    else if (o < n) o += snprintf(b + o, (size_t)(n - o), " %lu/%lu/%luK", (unsigned long)(ta_last.lbytes[0] >> 10),
                             (unsigned long)(ta_last.lbytes[1] >> 10), (unsigned long)(ta_last.lbytes[2] >> 10));
    return o;
}
int dc_pvr_diag2(char *b, int n) {
    const int sh = opb_sh < 0 ? 0 : opb_sh;
    return snprintf(b, (size_t)n, "rnd%lu p%lu t%lx v%lx/%lx o%lx/%lx e%lx", (unsigned long)rnd.n, (unsigned long)rnd.pass, (unsigned long)rnd.tgt, (unsigned long)rnd.v,
                    (unsigned long)rnd.vm, (unsigned long)((rnd.o << sh) - rnd.o0), (unsigned long)(rnd.o1 - rnd.o0), (unsigned long)rnd.est);
}
#include "ta_pass.h"   /* tz_pass: edits of a list before it is sent (depth ties, invisible translucent layers); ta_zkeep: depth kept over a flush */
/* ---------------- passes (pvr_ta.h TA_PASS_MAX) ----------------
 * KOS starts the render when all enabled lists have ended (pvr_irq.c pvr_render_lists). TA_HOLD, a list that never ends, keeps it
 * from doing so between two passes. */
#define TA_LISTS (1 << PVR_LIST_OP_POLY | 1 << PVR_LIST_PT_POLY | 1 << PVR_LIST_TR_POLY)
#define TA_HOLD (1 << 7)
int ta_keepz;
static uint32_t pass_bins(uint32_t p) {     /* address of pass p's bins */
    volatile pvr_ta_buffers_t *const a = &pvr_state.ta_buffers[0];
    return p ? a->opb + a->opb_size * (1u + TA_OPB_OVF) - p * a->opb_size : a->opb;
}
void ta_strm_begin(void) { pvr_state.lists_enabled |= TA_HOLD; }
/* The registers may change only while the TA does nothing: the ends of the three lists are its last input, and their interrupts
 * come when it has worked them off (some microseconds: not worth a thread switch, which may take a time slice). It waits however
 * long that takes, every 100 ms reported like any other wait for the PVR (render_tmo). TA_LIST_CONT leaves its positions
 * (TA_NEXT_OPB, TA_ITP_CURRENT) and writes the new bins at TA_OL_BASE; the read makes sure the writes are done before data comes
 * on the other path. TA_OL_LIMIT stays at the end of the whole area, behind the bins of every pass: the TA compares each address it stores an object
 * pointer at with it and stores nothing beyond (System Architecture 8.4.3). Until hw-ollimit it was moved below the new bins, so these were never
 * written, and the PVR followed what lay there: see docs/PVR.md. So only the pointer count (opb_ok, and the test here) keeps overflow blocks off the bins. Now that the TA is idle its pointer position is exact: 0, and nothing changed, if it has passed the limit
 * the next pass would have (opb_ok's bound was wrong: reported). The scene can only be closed then. The same for the vertices, whose limit
 * moves down to the tile matrix for several passes (128 bytes before it: the TA may store at the limit, KOS puts the background plane at the end). */
static uint32_t g_over;
int ta_pass_begin(void) {
    ta_sync();
    if ((pvr_state.lists_transferred & TA_LISTS) != TA_LISTS) {
        const uint32_t t0 = (uint32_t)timer_us_gettime64(); uint32_t t = 0, due = 100000u;
        while ((pvr_state.lists_transferred & TA_LISTS) != TA_LISTS)
            if ((t = (uint32_t)timer_us_gettime64() - t0) >= due) { due += 100000u; DC_CRUMB(CR_TA, 0xB0 + ta_pass, pvr_state.lists_transferred); render_tmo(); ends_again(); }
        t = (uint32_t)timer_us_gettime64() - t0;
        dc_perf_pass_waits++; if (t > dc_perf_pass_us) dc_perf_pass_us = t;
        dc_perf_pvr(DCW_TA, t);
    }
    const uint32_t lim = pass_bins(ta_pass + 1) - TA_OPB_GAP, pos = PVR_GET(PVR_TA_OPB_POS), vpos = PVR_GET(PVR_TA_VERTBUF_POS);
    if (opb_sh >= 0 && pos << opb_sh > lim) { guard_line(++g_over, "object pointers reach the next pass's bins", pos << opb_sh, lim, ta_pass); return 0; }
    const uint32_t vlim = ta_multi - 128u;
    if (vpos > vlim) { guard_line(++g_over, "vertices reach the tile matrix for several passes", vpos, vlim, ta_pass); return 0; }
    bus_free("TA registers written beside its DMA");
    ta_pass++; ta_cur.passes++;
    pvr_state.lists_transferred = 0; pvr_state.lists_closed = 0;
    PVR_SET(PVR_TA_VERTBUF_END, vlim);
    PVR_SET(PVR_TA_OPB_START, pass_bins(ta_pass));
    PVR_SET(PVR_TA_LIST_CONT, 0x80000000u);
    (void)PVR_GET(PVR_TA_LIST_CONT);
    if (!dc_perf_passes++) printf("PVR-TA: first continuation: pointer position %lx -> %lx, vertex position %lx -> %lx (kept: right)\n", (unsigned long)pos,
                                  (unsigned long)PVR_GET(PVR_TA_OPB_POS), (unsigned long)vpos, (unsigned long)PVR_GET(PVR_TA_VERTBUF_POS));
    tz_pass_end();
    chk_pass();
    return 1;
}
/* n entries a tile, one after the other: only the first clears the depth buffer (bit 30: keep), only the last writes the tile
 * to the frame buffer (bit 28: do not). The render that used the matrix last is over: set 0 is the TA's. */
static void multi_write(uint32_t n) {
    const dc_dma_ticket t0 = dc_dma_last(DC_DMA_PVR);   /* a spill's DMA or a texture upload may still run: no CPU write into VRAM beside it */
    if (t0) { dc_dma_wait(DC_DMA_PVR, t0); dc_dma_fifo(); }
    volatile pvr_ta_buffers_t *const a = &pvr_state.ta_buffers[0];
    volatile uint32_t *v = (volatile uint32_t *)(PVR_RAM_BASE + ta_multi);
    *v++ = TA_ENTRY0;
    for (int i = 1; i < 6; i++) *v++ = 0x80000000u;
    for (uint32_t x = 0; x < 20; x++) for (uint32_t y = 0; y < 15; y++) for (uint32_t p = 0; p < n; p++) {
        const uint32_t t = 20 * y + x, b = pass_bins(p) - a->opb;
        *v++ = y << 8 | x << 2 | 1u << 29 | (p ? 1u << 30 : 0) | (p + 1 < n ? 1u << 28 : x == 19 && y == 14 ? 1u << 31 : 0);
        *v++ = a->opb_addresses[PVR_LIST_OP_POLY] + b + 4u * TA_OPB_OP * t;
        *v++ = 0x80000000u;
        *v++ = a->opb_addresses[PVR_LIST_TR_POLY] + b + 4u * TA_OPB_TR * t;
        *v++ = 0x80000000u;
        *v++ = a->opb_addresses[PVR_LIST_PT_POLY] + b + 4u * TA_OPB_PT * t;
    }
}
void ta_strm_last(void) {
    if (ta_pass) {
        multi_write(ta_pass + 1);
        pvr_state.ta_buffers[0].tile_matrix = ta_multi;
    }
    pvr_state.lists_enabled &= ~TA_HOLD;    /* the end of the last list starts the render; all have ended (ta_pass_begin gave 0): the next PVR interrupt, a vblank at the latest */
}
/* 1: scene open (send its lists, then ta_close); 0: not kicked (bad target, reported): send nothing. */
int ta_open(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride, int small) {
    if (rtt ? (rw == 0 || rh == 0 || stride < rw || (stride & 3)) : (rw | rh | stride) != 0) {
        guard_line(++g_bad, "bad target", rw, rh, stride);
        return 0;
    }
    while (ta_yuv_busy && yuv_thd != thd_get_current()) {   /* a conversion runs on another thread */
        if (!g_hold++) printf("PVR-NOTE: kick held while a YUV conversion runs (another thread)\n");
        thd_pass();
    }
    open_t0 = DC_STAT_NS(); open_b0 = ta_cur.bytes;
    DC_CRUMB(CR_TA, 0xA, (uint32_t)(uintptr_t)rtt);
    TA_AT(DCT_OPEN, ta_sync());             /* (KOS's wait does not look after the queue) */
    TA_AT(DCT_OPEN, while (wait_ready() < 0) ends_again());  /* previous scene's TA data handed to the renderer: until then its set is not free */
    itp_open(rw, rh, !small);
    if (!small) ta_set0(rtt != 0, rw, rh);
    ta_pass = 0;
    if (!pvr_state.ta_target) pvr_state.ta_buffers[0].tile_matrix = ta_single;   /* (its last render has read the register) */
    opb_unit();
    scn_ta.stage = dc_game_stage ? dc_game_stage() : 0; scn_ta.section = dc_game_section ? dc_game_section() : 0; scn_ta.tgt = rtt ? (uint32_t)(uintptr_t)rtt & 0x7FFFFFu : 0; scn_ta.n++;
    last_rtt = rtt != 0; lw = rw; lh = rh; ls = stride; last_n = open_n; open_n = 0;
    chk_open((uint32_t)(uintptr_t)rtt & 0x7FFFFFu, rtt ? stride * rh * 2u : 0, stride);
    open_t1 = DC_STAT_NS();
    if (rtt ? pvr_scene_begin_rtt(rtt, rw, rh, stride) < 0 : (pvr_scene_begin(), 0)) {   /* (checked above: not reached) */
        guard_line(++g_bad, "bad target (KOS refused)", rw, rh, stride);
        return 0;
    }
    /* KOS's pvr_start_ta_rendering, which its pvr_list_begin does before a lock of the store queues (a wait for the uploads). The TA is ready: above. */
    if (!pvr_state.vbuf_doublebuf) pvr_wait_render_done();
    pvr_state.ta_checked_ready = 1;
    pvr_state.curr_to_texture = pvr_state.next_to_texture;
    pvr_state.to_txr_rp = pvr_state.next_to_txr_rp;
    pvr_state.to_txr_w = pvr_state.next_to_txr_w; pvr_state.to_txr_h = pvr_state.next_to_txr_h;
    pvr_state.to_txr_stride_px = pvr_state.next_to_txr_stride_px;
    pvr_state.to_txr_addr = pvr_state.next_to_txr_addr;
    pvr_state.ta_busy = 1;
    ta_is_open = 1;
    zk_open(rtt);
    return 1;
}
void ta_depths(int l, const ta_seg_t *seg, int nseg, int keep_open) { if (!(tz_done >> l & 1)) tz_pass(l, seg, nseg, keep_open); }
static void none_put(uint32_t *e, int l, uint32_t clip) {
    ta_none(e, l, clip);
    CHK_ENTRIES(l, e, 4); ITP_ENTRIES(e, 4);
    ta_cur.bytes += 128;
}
static void send_none(int l, uint32_t clip) {   /* list l open: ta_none behind what was sent */
    none_put(small_get(), l, clip);
    small_put(128);
}
/* The list's end: ta_none if its last strip was clipped, KOS's blank header (a list without one has no type), the end-of-list. KOS's
 * pvr_list_finish would send the last two by store queue, after a wait for the DMA. The last list's end starts the render, by interrupt, at any
 * moment from small_put on: what that reads (the fog) is staged before. */
static uint8_t end_l[TA_NLISTS];            /* the lists as they ended last, the latest last */
static void end_words(uint32_t *h, int l) { memset(h, 0, 64); h[0] = 0x80840012u | (uint32_t)list_id[l] << 24; }
static void list_end(int l, uint32_t clip) {
    uint32_t *const e = small_get(), *h = e;
    if (clip) { none_put(e, l, clip); h += 32; }
    end_words(h, l);
    for (int k = 0; k < TA_NLISTS - 1; k++) end_l[k] = end_l[k + 1];
    end_l[TA_NLISTS - 1] = (uint8_t)l;
    fog_next(); if (!__real_pvr_begin_queued_render) render_regs();
    pvr_state.lists_closed |= 1u << list_id[l];
    small_put((uint32_t)(h + 16 - e) * 4u);
    pvr_state.list_reg_open = PVR_LIST_NONE;
}
/* A wait for the TA has run out (100 ms) with nothing on its way: a list's end was lost, with a DMA that ended wrong or in the TA's FIFO, and the
 * scene would never be drawn. The first of its lists that has not ended gets another end; the next one, if it lacks one too, after the next 100 ms. An end
 * that came late after all must not be followed by a second: that would open and end the list in the next scene. So the look and the burst are one,
 * interrupts off, and an event not taken yet counts as come. */
#define LIST_EVT (1u << ASIC_EVT_PVR_OPAQUEDONE | 1u << ASIC_EVT_PVR_TRANSDONE | 1u << ASIC_EVT_PVR_PTDONE)
static void ends_again(void) {
    uint32_t e[16] __attribute__((aligned(32))), miss = 0;
    if (dc_dma_busy(DC_DMA_PVR)) return;
    sq_lock((void *)PVR_TA_INPUT);          /* the FIFO is empty */
    const int o = irq_disable();
    if (pvr_state.ta_busy && pvr_state.list_reg_open == PVR_LIST_NONE && !(HOLLY_NRM & LIST_EVT)) miss = pvr_state.lists_closed & ~pvr_state.lists_transferred;
    for (int k = 0; miss && k < TA_NLISTS; k++) if (miss >> list_id[end_l[k]] & 1) {
        end_words(e, end_l[k]);
        pvr_state.list_reg_open = list_id[end_l[k]];
        pvr_prim(e, sizeof e);
        pvr_state.list_reg_open = PVR_LIST_NONE;
        break;
    }
    irq_restore(o);
    sq_unlock();
    if (miss) guard_line(++dc_perf_ta_again, "list end sent again", miss, dc_dma_stats.end_bad, dc_dma_stats.end_early);
}
uint32_t ta_send_list(int l, const ta_seg_t *seg, int nseg, int keep_open) {
    uint64_t t0 = DC_STAT_NS();
    uint32_t b0 = ta_cur.bytes;
    ta_cur.lbytes[l] -= b0;
    ta_depths(l, seg, nseg, keep_open);     /* before any byte of the list goes, and before the store queues are locked */
    pvr_state.list_reg_open = list_id[l];   /* (no other is open: each ends in the call that sends its rest) */
    ta_tails = TA_TAILS;
    void (*const send)(int, uint32_t, uint32_t, int) = __builtin_expect(ta_tight != 0, 0) && opb_sh >= 0 && !pvr_state.ta_target ? send_tight : send_range;
    uint32_t rs = 0, re = 0; int open = 0;
    for (int i = 0; i < nseg; i++) {
        uint32_t s = seg[i].s[l], e = seg[i].e[l];
        if (e <= s) continue;
        if (open && s == re) { re = e; continue; }     /* adjacent: one transfer */
        if (open) send(l, rs, re, keep_open);
        rs = s; re = e; open = 1;
    }
    if (open) send(l, rs, re, keep_open);
    uint32_t clip = keep_open ? 0 : ta_end_clip[l];
    if (ta_lead) {
        send_none(l, clip);
        send_range(TA_TR, tl.s, tl.s + tl.n, 0);
        clip = tl.end;
        ta_lead = 0;
    }
    chk_list_end(l, keep_open);
    if (!keep_open) list_end(l, clip);
    if (keep_open) ta_cur.submit_ns += DC_STAT_NS() - t0;   /* outside ta_open..ta_close timing */
    ta_cur.lbytes[l] += ta_cur.bytes;
    return ta_cur.bytes - b0;
}
void ta_close(void) {
    DC_CRUMB(CR_TA, 0xC, ta_cur.bytes);
    pvr_scene_finish();                     /* (all lists have ended: it sends nothing. The scene's texture uploads went into the queue before the last end.) */
    ta_is_open = 0;
    chk_close();
    if (ta_cur.bytes == open_b0) {          /* nothing but KOS's blank list headers: measured, not an error */
        static uint32_t ne;
        if (++ne <= 4 || !(ne & 255)) printf("PVR-NOTE: empty scene kicked #%lu (rtt %lu)\n", (unsigned long)ne, (unsigned long)last_rtt);
    }
    uint64_t t2 = DC_STAT_NS();
    ta_cur.wait_ns += open_t1 - open_t0; ta_cur.submit_ns += t2 - open_t1; ta_cur.scene_ns += t2 - open_t0; ta_cur.scenes++;
    if (ta_cur.bytes - open_b0 > ta_cur.scene_peak) ta_cur.scene_peak = ta_cur.bytes - open_b0;
    tz_scene_end();
}
void ta_scene(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride, ta_seg_t *seg, int nseg) {
    uint32_t n = 0;
    for (int i = 0; i < nseg; i++) for (int l = 0; l < TA_NLISTS; l++) n += seg[i].e[l] - seg[i].s[l];
    open_n = n;
    if (!ta_open(rtt, rw, rh, stride, n <= TA_SET1_MAX)) return;   /* not kicked (guard line printed) */
    ta_lead = tz_lead(seg, nseg) != 0;
    for (int l = 0; l < TA_NLISTS; l++) {
        ta_send_list(l, seg, nseg, 0);
        if (l == TA_OP && tl.n) { if (tl.clipped) ta_sync(); tz_rest(seg); }   /* (it writes the clip over an entry just sent) */
    }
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
        uint32_t m = 0;
        for (uint32_t k = 0; k < nch; k++) m |= 1u << ta_chunk[l][k];
        ta_free |= m; ta_used -= nch;
    }
    ta_cnt[l] = ta_less[l] = ta_opb_i[l] = ta_farn[l] = 0; ta_farz[l] = 0; ta_wp[l] = ta_we[l] = NULL;
}

void ta_frame_end(void) {
    zk_n = 0;                               /* (depth is kept within a frame only) */
    chk_frame();
    tk_frame();
    pool_reset();
    ta_last = ta_cur;
    memset(&ta_cur, 0, sizeof ta_cur);
}
void ta_flush(void) { ta_cur.flushes++; pool_reset(); }
