/* Stream-direct (SD) VU1 batches (docs/VU1.md "Stream-direct batches"; design build-plan/render_designs_b93.md SD-0..SD-7).
 *
 * dc_vu1_vif1_run (dc_vu1.c) matches a whole prelit Ninja mesh batch inside one VIF1 packet at its STCYCL 4/4:
 *     STCYCL 4/4, UNPACK V4-32 n 2 -> TOP (header {n, 0, 0, n * 208}, GIF tag), STCYCL 3/1,
 *     UNPACK V3-32 n -> TOP+2 (pos), UNPACK V4-8 n -> TOP+3 (RGBA), UNPACK V2-16 / V2-32 n -> TOP+4 (uv), NOP*, MSCNT
 * (TOP = the VIF's TOPS; STMOD 0; the masked forms only with MASK 0; nothing reaches a constant the kernels cache),
 * when TPC's program has a handler here.  The handler reads the three streams in place in the DMA packet (no UNPACK
 * copy, no dc_vu1_run) and leaves what the per-code path + the native kernel leave: the GIF packet at TOP+112 (direct
 * TA or XGKICK), VF16 / VF28 / VF29 / Q / I / VI6 / VI7 / TPC, the counters.  VU memory [TOP, TOP+2+3n) (the batch's
 * input) is not written: nothing reads it after the program (tests/vu1/sdcmp.c -P poisons it after every taken batch).
 * Shape S (skinned 51e3322a / 3c86d23c; fmt DC_SD_SHAPE_S): STCYCL 4/4, NOP*, UNPACK V4-32 2 + 3n -> TOP (header,
 * tag, per vertex pos+w, normal, s t bones), NOP*, MSCNT, the payload 16-byte aligned: hdr / tag / pos point at it
 * (contiguous qwords, col / uv NULL); dc_vu1.c has set TOPS / ITOP (restored when declined), the native kernel reads
 * the source in place (dc_vu1n_sd_skin; -P also poisons the input range before the kernel runs).
 * Shape L (lit 41493c4e / 5914e443; fmt DC_SD_SHAPE_L): shape P with the third UNPACK V3-32 / V3-16 normals -> TOP+3
 * (col points at them; DC_SD_N16, DC_SD_N_USN); gathered as the UNPACKs write VU memory into a local input buffer and
 * run by the native kernel from there (dc_vu1n_sd_lit); TOPS / ITOP set first as for S.
 * dc_vu1_native2.c's programs (no-clip 6acba9e3 P, db955cfa / fa46111f L; env-mapped 61ab6261 L): their kernels read
 * past the batch in VU memory, so the input is written there as the UNPACKs would and the kernel called directly.
 * Return -1: done.  0: declined before any state change -- dc_vu1.c then runs the batch code by code as before.
 * Runs in the VU FPSCR (RZ|DN, dc_vu1_caller_fp available), as a kernel inside dc_vu1_run. */
#ifndef DC_SD_H
#define DC_SD_H
#include <stdint.h>
#include "dc_vu1.h"

enum { DC_SD_COL_USN = 1, DC_SD_UV16 = 2, DC_SD_UV_USN = 4, DC_SD_SHAPE_S = 8, DC_SD_SHAPE_L = 16, DC_SD_N16 = 32, DC_SD_N_USN = 64 };
typedef struct dc_sd_batch {
    const uint32_t *hdr, *tag;        /* header qword, GIF tag qword (in the packet, 4-byte aligned) */
    const uint32_t *pos;              /* V3-32: x y z per vertex */
    const uint32_t *col;              /* V4-8: R G B A bytes per vertex */
    const uint32_t *uv;               /* V2-16: s t halfwords per vertex (DC_SD_UV16), else V2-32: s t words */
    uint32_t n, top, pc, fmt;         /* vertices (UNPACK num, 1-255), TOP, entry pc (TPC), DC_SD_* bits */
} dc_sd_batch_t;
typedef int (*dc_sd_fn)(dc_vu1_t *v, const dc_sd_batch_t *b);
typedef struct { uint32_t key; dc_sd_fn fn; } dc_sd_prog_t;      /* key = dc_vu1_progs[].key */
extern const dc_sd_prog_t dc_sd_progs[] __attribute__((weak));
extern const unsigned dc_sd_nprogs __attribute__((weak));
void dc_sd_report(void) __attribute__((weak));                     /* "VU1SD:" counters line (dc_vu1_report) */

/* counters (dc_sd.c): matched = handler calls; taken; declined by reason; culled = taken batches dropped whole;
 * near = taken batches with a vertex outside (VF16.w, VF17.w) (the near-plane path), polys = their clipped triangles;
 * s_* / l_* / v_* = shape S (skinned) / L (lit) / VU-memory (no-clip, env) batches taken / their
 * vertices / declined; behind / b_verts = prelit batches with every vertex behind (the library's early exit; not in
 * taken); off = prelit batches the off-target query consumed (not in taken); iv / iv_verts = taken batches sent as the
 * compact packet (dc_vu1.h) that the direct TA path took or that were dropped (their GIF packet never written) */
typedef struct {
    uint32_t matched, taken, d_entry, d_shape, off, d_const, d_near, d_xy, culled, verts, near, polys, s_taken, s_verts, s_declined,
             l_taken, l_verts, l_declined, v_taken, v_verts, v_declined, behind, b_verts, iv, iv_verts,
             b_sphere,                    /* of behind: decided by the batch's sphere (dc_nnmesh.h dc_sd_bound), no w pass */
             b_small,                     /* no-clip prelit batches under SD_SMALL_PX on screen, not drawn (below) */
             b_out, b_out_verts;          /* prelit batches outside the drawn area by their sphere (dc_vu1n_sph_out), not transformed */
} dc_sd_stats_t;
/* Screen-size cull (aggressive-optimisation approval; user 2026-12-21 "hard chase 33 ms"): a no-clip prelit batch
 * (dc_vu1_native2.c nc_small: 6acba9e3 / c515657b of a native mesh packet, the fused and compact paths) whose sphere
 * (dc_nnmesh.h dc_sd_bound) projects within SD_SMALL_PX GS pixels of its centre is dropped as a culled packet (the TA's
 * strip history and GS registers from its last two vertices, VU memory and registers as the kernel leaves them). */
#ifndef SD_SMALL_PX             /* (0: tests without the no-clip handlers' two sphere drops) */
#define SD_SMALL_PX 1.0f
#endif
extern dc_sd_stats_t dc_sd_stats;
#ifdef DC_SD_TEST
extern void (*dc_sd_taken_hook)(uint32_t top, uint32_t n);         /* tests: after every taken batch */
extern void (*dc_sd_iv_hook)(uint32_t lo, uint32_t hi);            /* tests: qwords [lo, hi) a compact batch left unwritten */
#endif
#endif
