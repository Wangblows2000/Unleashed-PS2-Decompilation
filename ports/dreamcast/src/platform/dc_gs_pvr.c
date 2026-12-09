/* GS -> PowerVR2 backend.
 *
 * Input: the PS2 GIF stream (PATH1/2/3, from DMA ch1 DIRECT, ch2, GIF FIFO, later VU1 XGKICK).
 * Output: PVR polygon headers + vertices, buffered per list (OP/PT/TR) and submitted at the flip.
 *
 * Mapping decisions
 *  - Coordinates: screen = (XYZ - XYOFFSET) / 16 scaled to 640x480 from the DISPLAY size (fallback FBW*64 x 448).
 *  - Depth: PVR z must be 1/w for perspective-correct texturing. Textured STQ primitives use z = Q (1/w, so
 *    textures are perspective correct and larger = nearer exactly like the GS GEQUAL convention) and U,V = S/Q,T/Q
 *    (one divide per vertex). Everything else (UV / untextured) uses z = Zgs / 2^zbits (+epsilon). The two scales
 *    are not calibrated against each other: mixing STQ and non-STQ depth-tested geometry may mis-order (open issue).
 *    GS ZTEST GEQUAL/GREATER/ALWAYS/NEVER -> PVR GEQUAL/GREATER/ALWAYS/NEVER; ZBUF.ZMSK -> depth write off.
 *  - Lists: ABE -> TR (autosort off = GS submission order); alpha test GEQUAL/GREATER/NOTEQUAL w/o ABE -> PT;
 *    else OP. FBMSK hiding RGB (depth-only pass) -> TR with blend ZERO,ONE. Opaque ALWAYS prims stay in OP.
 *  - Blend: GS (A-B)*C+D is solved into coefficients on Cs and Cd; (0,1,As,1-As) map to ZERO/ONE/SRCALPHA/INVSRCALPHA.
 *    C=FIX is approximated by vertex alpha = FIX (texture alpha ignored); Ad is treated as 1. Subtractive and other
 *    unsupported forms fall back to SRCALPHA/INVSRCALPHA (logged once).
 *  - Colour: PS2 0x80 = 1.0 -> 255 (values above 0x80 saturate: no overbright). TFX MODULATE -> MODULATEALPHA,
 *    DECAL -> white vertex colour + MODULATEALPHA (exact), HIGHLIGHT* ~ MODULATE. IIP=0 is drawn Gouraud with the
 *    per-vertex colours (identical when the game sets one colour per prim).
 *  - Sprites -> quads; lines/points -> 1px quads; tri strips stay PVR strips; fans/lists -> single triangles.
 *  - Textures: GS IMAGE uploads are stored raw (<=1 MiB each) and converted lazily at first TEX0 use straight into
 *    twiddled PVR VRAM: CT32 -> RGB565/ARGB1555/ARGB4444 by alpha content, CT24 -> RGB565, CT16 -> ARGB1555,
 *    T8/T4 -> PVR PAL8/PAL4 with the CLUT written to hardware palette RAM (ARGB8888 palette, per-frame banks).
 *    CT32 uploads reinterpreted as T8/T4 use the swizzle recovered in assets/tools/svr.py (empirical).
 *    Pre-converted VQ textures are bound by TBP0 through dc_gs_pvr_bind_dt().
 *  - Only render targets with width >= 512 (screen buffers) are drawn; smaller targets (shadow/post effects) are
 *    dropped. Textures sourced from the framebuffer are missing (primitive dropped) -- open issue.
 *  - Scene: finished when DISPFB1/2.FBP changes (double buffer flip) or dc_gs_pvr_flip(). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <kos.h>
#include <arch/timer.h>
#include "dc_gs_pvr.h"
#include "third_party/file_dctex.h"

#ifndef DC_GS_OP_MAX
#define DC_GS_OP_MAX 4096    /* 32-byte entries per list per frame (headers + vertices) */
#endif
#ifndef DC_GS_PT_MAX
#define DC_GS_PT_MAX 1024
#endif
#ifndef DC_GS_TR_MAX
#define DC_GS_TR_MAX 2048
#endif
#define UPL_MAX 192
#define VIEW_MAX 384
#define RAW_MAX (1u << 20)
#define REPORT_FRAMES 120

/* ---------------- stats / logging ---------------- */
static struct {
    unsigned frames, prims, verts, entries[3], dropped, off_target, no_tex, uploads, upl_bytes, conv, conv_bytes,
             hits, vram_fail, unsupported, ovf;
    uint64_t conv_ns;
} S;
static uint32_t warned;
static void warn_once(int id, const char *msg) {
    if (id < 32 && (warned >> id & 1)) return;
    if (id < 32) warned |= 1u << id;
    S.unsupported++;
    printf("GS-PVR: %s\n", msg);
}

/* ---------------- GS state ---------------- */
static struct {
    uint64_t prim, prmode, tex0[2], tex1[2], clamp[2], xyoff[2], scissor[2], alpha[2], test[2], frame[2], zbuf[2];
    uint64_t texa, fogcol, bitbltbuf, trxpos, trxreg, trxdir;
    uint32_t prmodecont;
    float s, t, q;
    uint32_t u, v, r, g, b, a, fog;
    uint32_t disp_w, disp_h, last_fbp[2];
} gs = { .prmodecont = 1, .q = 1.0f };

/* ---------------- list buffers ---------------- */
enum { L_OP, L_PT, L_TR };
static const pvr_list_t list_id[3] = { PVR_LIST_OP_POLY, PVR_LIST_PT_POLY, PVR_LIST_TR_POLY };
static const uint32_t list_max[3] = { DC_GS_OP_MAX, DC_GS_PT_MAX, DC_GS_TR_MAX };
static uint8_t buf_op[DC_GS_OP_MAX * 32] __attribute__((aligned(32)));
static uint8_t buf_pt[DC_GS_PT_MAX * 32] __attribute__((aligned(32)));
static uint8_t buf_tr[DC_GS_TR_MAX * 32] __attribute__((aligned(32)));
static uint8_t *const lbuf[3] = { buf_op, buf_pt, buf_tr };
static uint32_t lcount[3], lserial[3];
static uint32_t frame_prims;

static inline uint32_t *lalloc(int l) {
    if (lcount[l] >= list_max[l]) { S.ovf++; return NULL; }
    return (uint32_t *)(lbuf[l] + 32 * lcount[l]++);
}

/* ---------------- prepared vertex ---------------- */
typedef struct { float x, y, z, u, v; uint32_t argb, oargb; } pv_t;

/* ---------------- derived draw state ---------------- */
static struct {
    int ok, list, textured, stq, decal, fge, flatcol;
    pvr_poly_hdr_t hdr;
    uint32_t clip[8]; int clip_en;
    float kx, ky, ofx, ofy, ufac, vfac, zscale;
    uint32_t fixalpha; int use_fix;
    uint32_t serial;
} cur;
static int dirty = 1;
static uint32_t serial_ctr = 1;

/* ---------------- textures ---------------- */
typedef struct { uint8_t *raw; uint32_t bytes; uint32_t dbp; uint16_t rrw, rrh; uint8_t psm, used, consumed, gen; } upl_t;
typedef struct {
    int16_t upl; uint16_t px, py, w, h; uint8_t psm, tw, th, state, alpha, pal; uint32_t tbp0, fmt;
    pvr_ptr_t vram; const dc_tex *dt; uint32_t blocks;
} view_t;
static upl_t upl[UPL_MAX];
static view_t views[VIEW_MAX];
static int nviews;

static unsigned psm_bpp(unsigned psm) {
    switch (psm) { case 0: return 32; case 1: return 24; case 2: case 10: return 16; case 0x13: return 8; case 0x14: return 4; }
    return 0;
}
static void view_free(view_t *v) { if (!v->dt && v->vram) pvr_mem_free(v->vram); memset(v, 0, sizeof *v); v->upl = -1; }
static void upl_release(int i) {
    for (int k = 0; k < nviews; k++) if (views[k].upl == i && !views[k].dt) view_free(&views[k]);
    free(upl[i].raw); memset(&upl[i], 0, sizeof upl[i]);
}

/* current IMAGE transfer */
static struct { int u; uint32_t got, total; } xfer = { -1 };

static void xfer_begin(void) {
    unsigned dpsm = (gs.bitbltbuf >> 56) & 0x3F, bpp = psm_bpp(dpsm);
    uint32_t rrw = gs.trxreg & 0xFFF, rrh = (gs.trxreg >> 32) & 0xFFF, dbp = (gs.bitbltbuf >> 32) & 0x3FFF;
    xfer.u = -1;
    if (((gs.trxdir) & 3) != 0) { if ((gs.trxdir & 3) == 2) warn_once(0, "local->local copy ignored"); return; }
    if (!bpp) { warn_once(1, "IMAGE upload with unsupported DPSM ignored"); return; }
    if (((gs.trxpos >> 32) & 0x7FF) || ((gs.trxpos >> 48) & 0x7FF)) warn_once(2, "IMAGE DSAX/DSAY != 0 ignored");
    uint32_t bytes = ((uint64_t)rrw * rrh * bpp + 7) / 8;
    S.uploads++; S.upl_bytes += bytes;
    if (!rrw || !rrh || bytes > RAW_MAX) { warn_once(3, "IMAGE upload too large (>1 MiB) not stored"); return; }
    int slot = -1;
    for (int i = 0; i < UPL_MAX; i++) {   /* replace same base, free overlapped older uploads */
        if (!upl[i].used) { if (slot < 0) slot = i; continue; }
        uint32_t e0 = upl[i].dbp, e1 = e0 + (upl[i].bytes + 255) / 256, n1 = dbp + (bytes + 255) / 256;
        if (dbp < e1 && e0 < n1) { upl_release(i); if (slot < 0) slot = i; }
    }
    for (int k = 0; k < nviews; k++)       /* DT bindings overwritten by an IMAGE upload */
        if (views[k].dt && views[k].tbp0 < dbp + (bytes + 255) / 256 && dbp < views[k].tbp0 + views[k].blocks) view_free(&views[k]);
    if (slot < 0) { warn_once(4, "upload table full"); return; }
    uint8_t *raw = malloc((bytes + 15) & ~15u);
    if (!raw) { warn_once(5, "out of memory for upload"); return; }
    upl[slot] = (upl_t){ raw, bytes, dbp, rrw, rrh, dpsm, 1, 0, 0 };
    xfer.u = slot; xfer.got = 0; xfer.total = bytes;
}
static void xfer_feed(const void *p, uint32_t n) {
    if (xfer.u < 0) return;
    if (n > xfer.total - xfer.got) n = xfer.total - xfer.got;
    memcpy(upl[xfer.u].raw + xfer.got, p, n);
    xfer.got += n;
    if (xfer.got >= xfer.total) { xfer.u = -1; dirty = 1; }   /* CLUT / texture content changed */
}

/* ---------------- palette banks (per frame) ---------------- */
static uint64_t pal_used;                       /* 64 units of 16 entries */
static struct { uint32_t cbp, csa, cpsm, ncol, gen; int unit; } palc[16];
static int npalc;
static int pal_bind(uint32_t cbp, uint32_t csa, uint32_t cpsm, unsigned ncol, int *has_alpha) {
    int ui = -1;
    for (int i = 0; i < UPL_MAX; i++) if (upl[i].used && upl[i].dbp == cbp && (cpsm == 0 ? upl[i].psm == 0 : upl[i].psm == 2 || upl[i].psm == 10) && upl[i].rrw * upl[i].rrh <= 256) { ui = i; break; }
    if (ui < 0) { warn_once(6, "CLUT upload not found for TEX0 (CBP)"); return -1; }
    for (int i = 0; i < npalc; i++)
        if (palc[i].cbp == cbp && palc[i].csa == csa && palc[i].cpsm == cpsm && palc[i].ncol == ncol && palc[i].gen == upl[ui].gen) { *has_alpha = 1; return palc[i].unit; }
    int unit = -1, nunit = ncol == 256 ? 16 : 1;
    for (int u = 0; u < 64; u += nunit) {
        uint64_t m = ((nunit == 16 ? 0xFFFFull : 1ull) << u);
        if (!(pal_used & m)) { pal_used |= m; unit = u; break; }
    }
    if (unit < 0 || npalc >= 16) { warn_once(7, "palette RAM exhausted (4x PAL8 / 64x PAL4 per frame)"); return -1; }
    const upl_t *U = &upl[ui];
    unsigned cnt = U->rrw * U->rrh;
    for (unsigned i = 0; i < ncol; i++) {
        unsigned idx = csa * 16 + i;
        if (cnt >= 256) idx = (idx & ~0x18u) | ((idx & 8) << 1) | ((idx & 0x10) >> 1);   /* CSM1 swap of 8-15/16-23 */
        else idx = i;
        uint32_t a, r, g, b;
        if (idx >= cnt) { a = r = g = b = 0; }
        else if (cpsm == 0) { uint32_t w = ((const uint32_t *)U->raw)[idx]; r = w & 255; g = (w >> 8) & 255; b = (w >> 16) & 255; a = w >> 24; a = a >= 128 ? 255 : a * 2; }
        else { uint16_t w = ((const uint16_t *)U->raw)[idx]; r = (w & 31) << 3; g = ((w >> 5) & 31) << 3; b = ((w >> 10) & 31) << 3; a = (w >> 15) ? 255 : 0; r |= r >> 5; g |= g >> 5; b |= b >> 5; }
        pvr_set_pal_entry(unit * 16 + i, (a << 24) | (r << 16) | (g << 8) | b);
    }
    palc[npalc] = (typeof(palc[0])){ cbp, csa, cpsm, ncol, U->gen, unit }; npalc++;
    *has_alpha = 1;
    return unit;
}

/* ---------------- texture conversion ---------------- */
static inline uint32_t spread(uint32_t x) {
    x = (x | (x << 8)) & 0x00FF00FF; x = (x | (x << 4)) & 0x0F0F0F0F;
    x = (x | (x << 2)) & 0x33333333; x = (x | (x << 1)) & 0x55555555; return x;
}
#define TWID(x, y) (spread(y) | (spread(x) << 1))

/* GS swizzle of PSMT8 / PSMT4 data uploaded as CT32 (empirical, assets/tools/svr.py map8/map4). */
static inline uint32_t map8(uint32_t x, uint32_t y, uint32_t w) {
    uint32_t blk = (y & ~15u) * w + (x & ~15u) * 2, swap = (((y + 2) >> 2) & 1) * 4, py = (((y & ~3u) >> 1) + (y & 1)) & 7;
    return blk + py * w * 2 + ((x + swap) & 7) * 4 + ((y >> 1) & 1) + ((x >> 2) & 2);
}
static inline uint32_t map4(uint32_t x, uint32_t y, uint32_t w, uint32_t h) {
    uint32_t S2 = w < h ? w : h, ph = (w + 127) / 128, pv = (h + 127) / 128, pn = (y / 128) * ph + (x / 128);
    uint32_t page = (pn / pv) * 32 * S2 * 2 + (pn % pv) * 64 * 4, lx = x & 0x7F, ly = y & 0x7F;
    uint32_t blk = ((lx & ~0x1Fu) >> 1) * S2 + (ly & ~15u) * 2, swap = (((y + 2) >> 2) & 1) * 4, py = (((y & ~3u) >> 1) + (y & 1)) & 7;
    uint32_t col = py * S2 * 2 + ((x + swap) & 7) * 4, byte = (x >> 3) & 3;
    return (page + blk + col + byte) * 2 + ((y >> 1) & 1);
}
/* map4 for power-of-two w, h (every converted view: w = 1 << tw, h = 1 << th, see view_get): ph, pv are powers of two,
 * so pn / pv and pn % pv are a shift and a mask. Same value as map4(x, y, w, h); per-view constants from m4_init. */
typedef struct { uint32_t S2, ph, pvs; } m4_t;
static inline unsigned lg2(uint32_t v) { unsigned n = 0; while (v > 1) { v >>= 1; n++; } return n; }
static inline m4_t m4_init(uint32_t w, uint32_t h) { m4_t M = { w < h ? w : h, (w + 127) / 128, lg2((h + 127) / 128) }; return M; }
static inline uint32_t map4p(uint32_t x, uint32_t y, const m4_t *M) {
    uint32_t S2 = M->S2, pn = (y >> 7) * M->ph + (x >> 7);
    uint32_t page = (pn >> M->pvs) * 32 * S2 * 2 + (pn & ((1u << M->pvs) - 1)) * 64 * 4, lx = x & 0x7F, ly = y & 0x7F;
    uint32_t blk = ((lx & ~0x1Fu) >> 1) * S2 + (ly & ~15u) * 2, swap = (((y + 2) >> 2) & 1) * 4, py = (((y & ~3u) >> 1) + (y & 1)) & 7;
    uint32_t col = py * S2 * 2 + ((x + swap) & 7) * 4, byte = (x >> 3) & 3;
    return (page + blk + col + byte) * 2 + ((y >> 1) & 1);
}
static inline uint32_t wrap(uint32_t i, uint32_t n) { return i < n ? i : i % n; }   /* == i % n, no division in range */

static inline uint32_t texel32(const upl_t *U, const view_t *V, unsigned x, unsigned y) {   /* RGBA bytes (R low) */
    x += V->px; y += V->py;
    if (x >= U->rrw) x = U->rrw - 1;
    if (y >= U->rrh) y = U->rrh - 1;
    switch (U->psm) {
    case 0: return ((const uint32_t *)U->raw)[y * U->rrw + x];
    case 1: { const uint8_t *p = U->raw + (y * U->rrw + x) * 3; return p[0] | (p[1] << 8) | (p[2] << 16) | (0x80u << 24); }
    default: { uint16_t w = ((const uint16_t *)U->raw)[y * U->rrw + x];
               uint32_t r = (w & 31) << 3, g = ((w >> 5) & 31) << 3, b = ((w >> 10) & 31) << 3;
               return (r | (r >> 5)) | ((g | (g >> 5)) << 8) | ((b | (b >> 5)) << 16) | ((w >> 15) ? 0x80u << 24 : 0); }
    }
}
static inline unsigned index_at(const upl_t *U, const view_t *V, unsigned x, unsigned y, int bits, int swz, const m4_t *M) {
    if (swz) {
        if (bits == 8) return U->raw[wrap(map8(x, y, V->w), U->bytes)];
        uint32_t n = map4p(x, y, M); return (U->raw[wrap(n >> 1, U->bytes)] >> ((n & 1) * 4)) & 15;
    }
    x += V->px; y += V->py;
    if (x >= U->rrw) x = U->rrw - 1;
    if (y >= U->rrh) y = U->rrh - 1;
    uint32_t i = y * U->rrw + x;
    return bits == 8 ? U->raw[i] : (U->raw[i >> 1] >> ((i & 1) * 4)) & 15;
}

/* Convert a view's upload to PVR VRAM. Returns 0 on success. */
static int view_convert(view_t *V) {
    upl_t *Uo = &upl[V->upl], Ul = *Uo, *U = &Ul;   /* local copy: stride remap must not stick */
    uint64_t t0 = timer_ns_gettime64();
    unsigned w = V->w, h = V->h, mn = w < h ? w : h, mask = mn - 1, ms = lg2(mn);   /* mn power of two: x / mn = x >> ms */
    if (w < 8 || h < 8 || w > 1024 || h > 1024) { warn_once(8, "texture size outside PVR range (8..1024)"); return -1; }
    m4_t M4 = m4_init(w, h);
    int tex_psm = V->psm, up_psm = U->psm;
    int pal = tex_psm == 0x13 ? 8 : tex_psm == 0x14 ? 4 : 0, swz = 0;
    if (pal) {
        if (up_psm == tex_psm) swz = 0;
        else if (up_psm == 0 && ((pal == 8 && w >= 128 && h >= 64) || (pal == 4 && w >= 128 && h >= 128)) && U->bytes * 2 >= w * h * (pal == 8 ? 2 : 1)) swz = 1;
        else if (up_psm == 0) swz = 0;   /* small T8/T4 stored as CT32-sized raster: byte order is raster */
        else { warn_once(9, "unsupported upload/TEX0 PSM combination"); return -1; }
        if (up_psm == 0 && !swz) { /* raw bytes in raster order, upload dims in pixels differ: remap stride */
            U->rrw = (uint16_t)(pal == 8 ? U->rrw * 4 : U->rrw * 8); }
    } else if (!(up_psm == 0 || up_psm == 1 || up_psm == 2 || up_psm == 10) || !(tex_psm == up_psm || (tex_psm == 2 && up_psm == 10) || (tex_psm == 10 && up_psm == 2))) {
        warn_once(9, "unsupported upload/TEX0 PSM combination"); return -1;
    }
    uint32_t bytes; uint16_t *tw;
    if (pal == 8) bytes = w * h; else if (pal == 4) bytes = w * h / 2; else bytes = w * h * 2;
    tw = memalign(32, (bytes + 31) & ~31u);
    if (!tw) return -1;
    uint32_t fmt = 0;
    if (!pal) {
        unsigned kind = 0;   /* 0 opaque 565, 1 binary 1555, 2 graded 4444 */
        if (up_psm == 0) {
            for (unsigned y = 0; y < h && kind < 2; y++) for (unsigned x = 0; x < w; x++) {
                unsigned a = texel32(U, V, x, y) >> 24;
                if (a >= 0x80) continue;
                if (a == 0) { kind = 1; continue; }
                kind = 2; break;
            }
        } else if (up_psm == 2 || up_psm == 10) kind = 1;
        fmt = kind == 0 ? PVR_TXRFMT_RGB565 : kind == 1 ? PVR_TXRFMT_ARGB1555 : PVR_TXRFMT_ARGB4444;
        V->alpha = kind != 0;
        for (unsigned y = 0; y < h; y++) for (unsigned x = 0; x < w; x++) {
            uint32_t c = texel32(U, V, x, y), r = c & 255, g = (c >> 8) & 255, b = (c >> 16) & 255, a = c >> 24;
            uint16_t o;
            if (kind == 0) o = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
            else if (kind == 1) o = ((a >= 0x40) << 15) | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3);
            else { unsigned a4 = (a * 15 + 64) >> 7; if (a4 > 15) a4 = 15; o = (a4 << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4); }
            tw[TWID(x & mask, y & mask) + ((x >> ms) + (y >> ms)) * mn * mn] = o;
        }
    } else if (pal == 8) {
        fmt = PVR_TXRFMT_PAL8BPP;
        for (unsigned y = 0; y < h; y += 2) for (unsigned x = 0; x < w; x++)
            tw[TWID(((y & mask) >> 1), x & mask) + ((x >> ms) + (y >> ms)) * mn * mn / 2] =
                index_at(U, V, x, y, 8, swz, &M4) | (index_at(U, V, x, y + 1, 8, swz, &M4) << 8);
    } else {
        fmt = PVR_TXRFMT_PAL4BPP;
        for (unsigned y = 0; y < h; y += 2) for (unsigned x = 0; x < w; x += 2)
            tw[TWID(((x & mask) >> 1), ((y & mask) >> 1)) + ((x >> ms) + (y >> ms)) * mn * mn / 4] =
                index_at(U, V, x, y, 4, swz, &M4) | (index_at(U, V, x, y + 1, 4, swz, &M4) << 4) |
                (index_at(U, V, x + 1, y, 4, swz, &M4) << 8) | (index_at(U, V, x + 1, y + 1, 4, swz, &M4) << 12);
    }
    V->vram = pvr_mem_malloc(bytes);
    if (!V->vram) { free(tw); S.vram_fail++; warn_once(10, "PVR VRAM exhausted for texture"); return -1; }
    pvr_txr_load(tw, V->vram, bytes);
    free(tw);
    V->fmt = fmt; V->pal = pal;
    S.conv++; S.conv_bytes += bytes; S.conv_ns += timer_ns_gettime64() - t0;
    if (bytes * 4 > RAW_MAX / 2 && !pal) { free(Uo->raw); Uo->raw = NULL; Uo->consumed = 1; }   /* big raster: drop raw after use */
    return 0;
}

static view_t *view_find(uint32_t tbp0, unsigned psm, unsigned tw, unsigned th) {
    for (int i = 0; i < nviews; i++)
        if (views[i].tbp0 == tbp0 && views[i].psm == psm && views[i].tw == tw && views[i].th == th && (views[i].upl >= 0 || views[i].dt)) return &views[i];
    return NULL;
}
static view_t *view_get(uint32_t tbp0, unsigned tbw, unsigned psm, unsigned tw, unsigned th) {
    view_t *v = view_find(tbp0, psm, tw, th);
    if (v) { if (v->state == 2) return NULL; if (v->dt || v->state == 1) { S.hits++; return v; } }
    for (int i = 0; i < nviews && !v; i++)       /* DT binding by block address (any PSM/size) */
        if (views[i].dt && views[i].tbp0 == tbp0) { S.hits++; return &views[i]; }
    int ui = -1; uint32_t px = 0, py = 0;
    for (int i = 0; i < UPL_MAX; i++) {
        if (!upl[i].used) continue;
        uint32_t blocks = (upl[i].bytes + 255) / 256;
        if (tbp0 < upl[i].dbp || tbp0 >= upl[i].dbp + blocks) continue;
        uint32_t ofs = tbp0 - upl[i].dbp;
        if (ofs) {   /* texture inside a larger upload: page granular offset only */
            unsigned bpp = psm_bpp(upl[i].psm), pw = bpp == 4 ? 128 : bpp == 8 ? 128 : 64, ph = bpp == 4 ? 128 : bpp == 8 ? 64 : (bpp == 32 ? 32 : 64);
            uint32_t perrow = (upl[i].rrw + pw - 1) / pw;
            if ((ofs & 31) || bpp == 24) { warn_once(11, "TEX0 inside upload at non-page offset unsupported"); return NULL; }
            uint32_t pg = ofs / 32; px = (pg % perrow) * pw; py = (pg / perrow) * ph;
            (void)tbw;
        }
        ui = i; break;
    }
    if (ui < 0) return NULL;
    if (upl[ui].consumed && !v) { warn_once(12, "upload raw already consumed by a previous view"); return NULL; }
    if (!v) {
        if (nviews < VIEW_MAX) v = &views[nviews++]; else { for (int i = 0; i < nviews; i++) if (!views[i].dt && views[i].upl < 0) { v = &views[i]; break; } }
        if (!v) { warn_once(13, "view table full"); return NULL; }
        memset(v, 0, sizeof *v);
        v->upl = ui; v->px = px; v->py = py; v->psm = psm; v->tw = tw; v->th = th; v->tbp0 = tbp0; v->w = 1u << tw; v->h = 1u << th;
    }
    if (view_convert(v)) { v->state = 2; return NULL; }
    v->state = 1;
    return v;
}

/* legacy backend (not in the build): no UV map */
int dc_gs_pvr_bind_dt_uv(uint32_t tbp0, uint32_t blocks, const dc_tex *t, float us, float vs) { (void)us; (void)vs; return dc_gs_pvr_bind_dt(tbp0, blocks, t); }
int dc_gs_pvr_bind_dt(uint32_t tbp0, uint32_t blocks, const dc_tex *t) {
    dc_gs_pvr_unbind(tbp0);
    view_t *v = NULL;
    for (int i = 0; i < nviews; i++) if (views[i].upl < 0 && !views[i].dt) { v = &views[i]; break; }
    if (!v) { if (nviews >= VIEW_MAX) return -1; v = &views[nviews++]; }
    memset(v, 0, sizeof *v);
    v->upl = -1; v->tbp0 = tbp0; v->blocks = blocks ? blocks : 1; v->dt = t; v->w = t->w; v->h = t->h; v->state = 1;
    v->vram = t->vram; v->alpha = ((t->pvr_type >> 27) & 7) != 1;
    dirty = 1;
    return 0;
}
void dc_gs_pvr_unbind(uint32_t tbp0) {
    for (int i = 0; i < nviews; i++) if (views[i].dt && views[i].tbp0 == tbp0) { memset(&views[i], 0, sizeof views[i]); views[i].upl = -1; }
    dirty = 1;
}

/* ---------------- GS blend -> PVR ---------------- */
static int map_k(int c1, int cC, int *out) {
    if (!c1 && !cC) { *out = PVR_BLEND_ZERO; return 1; }
    if (c1 == 1 && !cC) { *out = PVR_BLEND_ONE; return 1; }
    if (!c1 && cC == 1) { *out = PVR_BLEND_SRCALPHA; return 1; }
    if (c1 == 1 && cC == -1) { *out = PVR_BLEND_INVSRCALPHA; return 1; }
    return 0;
}
static void blend_solve(uint64_t al, int *src, int *dst, int *fix) {
    int A = al & 3, B = (al >> 2) & 3, C = (al >> 4) & 3, D = (al >> 6) & 3;
    int s1 = 0, sC = 0, d1 = 0, dC = 0;
    if (A == 0) sC++; else if (A == 1) dC++;
    if (B == 0) sC--; else if (B == 1) dC--;
    if (D == 0) s1++; else if (D == 1) d1++;
    if (C == 1) { s1 += sC; d1 += dC; sC = dC = 0; }       /* Ad treated as 1 */
    *fix = C == 2;
    if (!map_k(s1, sC, src) | !map_k(d1, dC, dst)) {
        warn_once(14, "unsupported GS ALPHA combination (subtractive/other): SRCALPHA,INVSRCALPHA used");
        *src = PVR_BLEND_SRCALPHA; *dst = PVR_BLEND_INVSRCALPHA;
    }
}

/* ---------------- state build ---------------- */
static void build_state(void) {
    uint64_t pa = gs.prmodecont ? gs.prim : gs.prmode;
    int c = (gs.prim >> 9) & 1, tme = (pa >> 4) & 1, fge = (pa >> 5) & 1, abe = (pa >> 6) & 1, fst = (pa >> 8) & 1;
    uint64_t fr = gs.frame[c], zb = gs.zbuf[c], te = gs.test[c], t0 = gs.tex0[c];
    unsigned fbw = (fr >> 16) & 0x3F;
    dirty = 0; cur.ok = 1; cur.serial = ++serial_ctr;
    if (fbw * 64 < 512) { cur.ok = 0; return; }                     /* off-screen render target */
    unsigned atst = (te >> 1) & 7, ate = te & 1, ztst = (te >> 17) & 3, zte = (te >> 16) & 1;
    if (ate && atst == 0) { cur.ok = 0; return; }                      /* alpha test NEVER */
    /* geometry transform */
    float sw = gs.disp_w ? gs.disp_w : fbw * 64, sh = gs.disp_h ? gs.disp_h : 448;
    cur.kx = (640.0f / sw) / 16.0f; cur.ky = (480.0f / sh) / 16.0f;
    cur.ofx = (float)(gs.xyoff[c] & 0xFFFF); cur.ofy = (float)((gs.xyoff[c] >> 32) & 0xFFFF);
    unsigned zpsm = (zb >> 24) & 0xF;
    cur.zscale = zpsm == 0 ? 1.0f / 4294967296.0f : zpsm == 1 ? 1.0f / 16777216.0f : 1.0f / 65536.0f;
    /* texture */
    view_t *V = NULL; unsigned tfx = (t0 >> 35) & 3, tcc = (t0 >> 34) & 1;
    cur.textured = 0; cur.stq = 0; cur.decal = 0;
    if (tme) {
        unsigned tbp0 = t0 & 0x3FFF, tbw = (t0 >> 14) & 0x3F, psm = (t0 >> 20) & 0x3F, tw = (t0 >> 26) & 15, th = (t0 >> 30) & 15;
        V = view_get(tbp0, tbw, psm, tw, th);
        if (!V) { S.no_tex++; cur.ok = 0; return; }
        if (V->pal) {
            unsigned cbp = (t0 >> 37) & 0x3FFF, cpsm = (t0 >> 51) & 15, csa = (t0 >> 56) & 31; int ha;
            if ((t0 >> 55) & 1) { warn_once(15, "CSM2 CLUT unsupported"); cur.ok = 0; return; }
            int unit = pal_bind(cbp, csa, cpsm, V->pal == 8 ? 256 : 16, &ha);
            if (unit < 0) { cur.ok = 0; return; }
            V->alpha = 1;
            V->fmt = (V->pal == 8 ? PVR_TXRFMT_PAL8BPP | PVR_TXRFMT_8BPP_PAL(unit / 16) : PVR_TXRFMT_PAL4BPP | PVR_TXRFMT_4BPP_PAL(unit));
        }
        cur.textured = 1; cur.stq = !fst; cur.decal = (tfx == 1);
        cur.ufac = 1.0f / (16.0f * V->w); cur.vfac = 1.0f / (16.0f * V->h);
        if (tfx >= 2) warn_once(16, "TFX HIGHLIGHT approximated as MODULATE");
    }
    /* blend / list */
    int src = PVR_BLEND_ONE, dst = PVR_BLEND_ZERO, fix = 0, list = L_OP;
    uint64_t fbmsk = fr >> 32;
    int rgb_masked = (fbmsk & 0xFFFFFF) == 0xFFFFFF;
    int pt = 0;
    if (ate && !abe && (atst == 5 || atst == 6 || atst == 7)) pt = 1;
    else if (ate && atst >= 2 && atst <= 4) warn_once(17, "alpha test LESS/LEQUAL/EQUAL ignored");
    if (rgb_masked) { list = L_TR; src = PVR_BLEND_ZERO; dst = PVR_BLEND_ONE; }
    else if (abe) { blend_solve(gs.alpha[c], &src, &dst, &fix); if (src == PVR_BLEND_ONE && dst == PVR_BLEND_ZERO) list = pt ? L_PT : L_OP; else list = L_TR; }
    else if (pt) list = L_PT;
    cur.list = list; cur.use_fix = fix && list == L_TR; cur.fixalpha = (gs.alpha[c] >> 32) & 0xFF;
    cur.fge = fge;
    /* header */
    pvr_poly_cxt_t cx;
    int has_a = list != L_OP;
    if (cur.textured) {
        int f = V->fmt;
        if (V->dt) f = PVR_TXRFMT_RGB565 | PVR_TXRFMT_TWIDDLED; else if (!V->pal) f |= PVR_TXRFMT_TWIDDLED;
        pvr_poly_cxt_txr(&cx, list_id[list], f, V->w, V->h, V->vram, ((gs.tex1[c] >> 5) & 1) ? PVR_FILTER_BILINEAR : PVR_FILTER_NEAREST);
        cx.txr.env = has_a ? PVR_TXRENV_MODULATEALPHA : PVR_TXRENV_MODULATE;
        if (cur.decal || !has_a) cx.txr.env = has_a ? PVR_TXRENV_MODULATEALPHA : PVR_TXRENV_MODULATE;
        cx.txr.alpha = (!tcc || !V->alpha || cur.use_fix || !has_a) ? PVR_TXRALPHA_DISABLE : PVR_TXRALPHA_ENABLE;
        unsigned wms = gs.clamp[c] & 3, wmt = (gs.clamp[c] >> 2) & 3;
        int cu = wms == 1 || wms == 2, cv = wmt == 1 || wmt == 2;
        cx.txr.uv_clamp = cu && cv ? PVR_UVCLAMP_UV : cu ? PVR_UVCLAMP_U : cv ? PVR_UVCLAMP_V : PVR_UVCLAMP_NONE;
    } else pvr_poly_cxt_col(&cx, list_id[list]);
    cx.gen.alpha = has_a;
    cx.gen.culling = PVR_CULLING_NONE;
    cx.gen.shading = true;
    cx.blend.src = src; cx.blend.dst = dst;
    if (!zte || ztst == 1) cx.depth.comparison = PVR_DEPTHCMP_ALWAYS;
    else cx.depth.comparison = ztst == 2 ? PVR_DEPTHCMP_GEQUAL : ztst == 3 ? PVR_DEPTHCMP_GREATER : PVR_DEPTHCMP_NEVER;
    cx.depth.write = ((zb >> 32) & 1) ? PVR_DEPTHWRITE_DISABLE : PVR_DEPTHWRITE_ENABLE;
    if (fge) { cx.gen.fog_type = PVR_FOG_VERTEX; cx.gen.specular = true; } else cx.gen.fog_type = PVR_FOG_DISABLE;
    /* scissor -> PVR user clip (32 px tiles, rounded outward) */
    uint64_t sc = gs.scissor[c];
    float x0 = (float)(sc & 0x7FF), x1 = (float)((sc >> 16) & 0x7FF) + 1, y0 = (float)((sc >> 32) & 0x7FF), y1 = (float)((sc >> 48) & 0x7FF) + 1;
    float kx = 640.0f / sw, ky = 480.0f / sh;
    cur.clip_en = !(x0 <= 0 && y0 <= 0 && x1 * kx >= 639.0f && y1 * ky >= 479.0f);
    if (cur.clip_en) {
        int tx0 = (int)(x0 * kx) / 32, ty0 = (int)(y0 * ky) / 32, tx1 = ((int)(x1 * kx) + 31) / 32 - 1, ty1 = ((int)(y1 * ky) + 31) / 32 - 1;
        if (tx1 > 19) { tx1 = 19; }
        if (ty1 > 14) { ty1 = 14; }
        if (tx1 < tx0) { tx1 = tx0; }
        if (ty1 < ty0) { ty1 = ty0; }
        memset(cur.clip, 0, sizeof cur.clip);
        cur.clip[0] = PVR_CMD_USERCLIP; cur.clip[4] = tx0; cur.clip[5] = ty0; cur.clip[6] = tx1; cur.clip[7] = ty1;
        cx.gen.clip_mode = PVR_USERCLIP_INSIDE;
    }
    pvr_poly_compile(&cur.hdr, &cx);
    if (cur.textured && V->dt) fDtSetTAParameters(&cur.hdr, (const fDtHeader *)V->dt->hdr_copy, V->vram);
    cur.flatcol = 0;
}

/* ---------------- vertex conversion / strip emission ---------------- */
static inline uint32_t c8(uint32_t v) { v <<= 1; return v > 255 ? 255 : v; }
static void conv_vertex(pv_t *o, uint32_t X, uint32_t Y, uint32_t Z, uint32_t F) {
    o->x = ((float)(int32_t)X - cur.ofx) * cur.kx;
    o->y = ((float)(int32_t)Y - cur.ofy) * cur.ky;
    o->u = o->v = 0;
    uint32_t r = c8(gs.r), g = c8(gs.g), b = c8(gs.b), a = c8(gs.a);
    if (cur.use_fix) a = c8(cur.fixalpha);
    if (cur.textured) {
        if (cur.stq) {
            float q = gs.q; float rq = q != 0.0f ? 1.0f / q : 0.0f;
            o->u = gs.s * rq; o->v = gs.t * rq;
            o->z = q > 1e-9f ? q : 1e-9f;
        } else { o->u = (float)gs.u * cur.ufac; o->v = (float)gs.v * cur.vfac; o->z = 1e-6f + (float)Z * cur.zscale; }
        if (cur.decal) { r = g = b = 255; if (((gs.tex0[(gs.prim >> 9) & 1] >> 34) & 1)) a = 255; }
    } else o->z = 1e-6f + (float)Z * cur.zscale;
    o->argb = (a << 24) | (r << 16) | (g << 8) | b;
    o->oargb = cur.fge ? ((255u - (F & 255)) << 24) : 0;
}

static pv_t pend; static int has_pend, strip_open;
static inline void put_vertex(int l, const pv_t *v, int eol) {
    uint32_t *d = lalloc(l);
    if (!d) return;
    d[0] = eol ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
    ((float *)d)[1] = v->x; ((float *)d)[2] = v->y; ((float *)d)[3] = v->z; ((float *)d)[4] = v->u; ((float *)d)[5] = v->v;
    d[6] = v->argb; d[7] = v->oargb;
    S.verts++;
}
static void strip_begin(void) {
    int l = cur.list;
    if (lserial[l] != cur.serial) {
        if (cur.clip_en) { uint32_t *d = lalloc(l); if (d) memcpy(d, cur.clip, 32); }
        uint32_t *d = lalloc(l); if (d) memcpy(d, &cur.hdr, 32);
        lserial[l] = cur.serial;
    }
    has_pend = 0; strip_open = 1;
}
static inline void strip_push(const pv_t *v) {
    if (has_pend) put_vertex(cur.list, &pend, 0);
    pend = *v; has_pend = 1;
}
static void strip_end(void) {
    if (strip_open && has_pend) put_vertex(cur.list, &pend, 1);
    has_pend = 0; strip_open = 0;
}

static void emit_tri(const pv_t *a, const pv_t *b, const pv_t *c) {
    strip_begin(); strip_push(a); strip_push(b); strip_push(c); strip_end(); S.prims++; frame_prims++;
}
static void emit_sprite(const pv_t *a, const pv_t *b) {
    pv_t p0 = *b, p1 = *b, p2 = *b, p3 = *b;
    p0.x = a->x; p0.y = a->y; p0.u = a->u; p0.v = a->v;
    p1.x = b->x; p1.y = a->y; p1.u = b->u; p1.v = a->v;
    p2.x = a->x; p2.y = b->y; p2.u = a->u; p2.v = b->v;
    strip_begin(); strip_push(&p0); strip_push(&p1); strip_push(&p2); strip_push(&p3); strip_end(); S.prims++; frame_prims++;
}
static void emit_line(const pv_t *a, const pv_t *b) {
    float dx = b->x - a->x, dy = b->y - a->y, l = sqrtf(dx * dx + dy * dy), nx = 0.5f, ny = 0;
    if (l > 1e-4f) { nx = -dy * 0.5f / l; ny = dx * 0.5f / l; }
    pv_t p0 = *a, p1 = *a, p2 = *b, p3 = *b;
    p0.x += nx; p0.y += ny; p1.x -= nx; p1.y -= ny; p2.x += nx; p2.y += ny; p3.x -= nx; p3.y -= ny;
    strip_begin(); strip_push(&p0); strip_push(&p1); strip_push(&p2); strip_push(&p3); strip_end(); S.prims++; frame_prims++;
}
static void emit_point(const pv_t *a) {
    pv_t p0 = *a, p1 = *a, p2 = *a, p3 = *a;
    p0.x -= .5f; p0.y -= .5f; p1.x += .5f; p1.y -= .5f; p2.x -= .5f; p2.y += .5f; p3.x += .5f; p3.y += .5f;
    strip_begin(); strip_push(&p0); strip_push(&p1); strip_push(&p2); strip_push(&p3); strip_end(); S.prims++; frame_prims++;
}

static pv_t vq[3]; static int vn;
static void prim_reset(void) { strip_end(); vn = 0; }

static void vertex_kick(uint32_t X, uint32_t Y, uint32_t Z, uint32_t F, int draw) {
    if (dirty) { strip_end(); build_state(); }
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
            if (strip_open) { strip_push(&nv); S.prims++; frame_prims++; }
            else { strip_begin(); strip_push(&vq[0]); strip_push(&vq[1]); strip_push(&vq[2]); S.prims++; frame_prims++; }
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
static void gs_write(unsigned reg, uint64_t v) {
    int c;
    switch (reg) {
    case 0x00: gs.prim = v & 0x7FF; prim_reset(); dirty = 1; break;
    case 0x01: gs.r = v & 255; gs.g = (v >> 8) & 255; gs.b = (v >> 16) & 255; gs.a = (v >> 24) & 255;
               { uint32_t qb = (uint32_t)(v >> 32); memcpy(&gs.q, &qb, 4); } break;
    case 0x02: { uint32_t sb = (uint32_t)v, tb = (uint32_t)(v >> 32); memcpy(&gs.s, &sb, 4); memcpy(&gs.t, &tb, 4); } break;
    case 0x03: gs.u = v & 0x3FFF; gs.v = (v >> 16) & 0x3FFF; break;
    case 0x04: gs.fog = v >> 56; vertex_kick(v & 0xFFFF, (v >> 16) & 0xFFFF, (v >> 32) & 0xFFFFFF, gs.fog, 1); break;
    case 0x05: vertex_kick(v & 0xFFFF, (v >> 16) & 0xFFFF, v >> 32, gs.fog, 1); break;
    case 0x0C: gs.fog = v >> 56; vertex_kick(v & 0xFFFF, (v >> 16) & 0xFFFF, (v >> 32) & 0xFFFFFF, gs.fog, 0); break;
    case 0x0D: vertex_kick(v & 0xFFFF, (v >> 16) & 0xFFFF, v >> 32, gs.fog, 0); break;
    case 0x06: case 0x07: gs.tex0[reg - 6] = v; dirty = 1; break;
    case 0x08: case 0x09: gs.clamp[reg - 8] = v; dirty = 1; break;
    case 0x0A: gs.fog = v >> 56; break;
    case 0x14: case 0x15: gs.tex1[reg - 0x14] = v; dirty = 1; break;
    case 0x16: case 0x17: { c = reg - 0x16; uint64_t m = (0x3Full << 20) | (~0ull << 37); gs.tex0[c] = (gs.tex0[c] & ~m) | (v & m); dirty = 1; } break;
    case 0x18: case 0x19: gs.xyoff[reg - 0x18] = v; dirty = 1; break;
    case 0x1A: gs.prmodecont = v & 1; dirty = 1; break;
    case 0x1B: gs.prmode = v & 0x7FF; dirty = 1; break;
    case 0x3B: gs.texa = v; break;
    case 0x3D: gs.fogcol = v; PVR_SET(PVR_FOG_VERTEX_COLOR, 0xFF000000u | (uint32_t)(v & 0xFFFFFF)); break;
    case 0x40: case 0x41: gs.scissor[reg - 0x40] = v; dirty = 1; break;
    case 0x42: case 0x43: gs.alpha[reg - 0x42] = v; dirty = 1; break;
    case 0x47: case 0x48: gs.test[reg - 0x47] = v; dirty = 1; break;
    case 0x4C: case 0x4D: gs.frame[reg - 0x4C] = v; dirty = 1; break;
    case 0x4E: case 0x4F: gs.zbuf[reg - 0x4E] = v; dirty = 1; break;
    case 0x50: gs.bitbltbuf = v; break;
    case 0x51: gs.trxpos = v; break;
    case 0x52: gs.trxreg = v; break;
    case 0x53: gs.trxdir = v; if ((v & 3) == 0) xfer_begin(); else xfer.u = -1; break;
    case 0x54: xfer_feed(&v, 8); break;
    default: break;   /* TEXFLUSH, TEXA/DTHE/COLCLAMP/PABE/FBA, SIGNAL/FINISH/LABEL, MIPTBP: no PVR equivalent */
    }
}

/* ---------------- GIF parser ---------------- */
static struct { uint32_t left; uint32_t words; uint8_t flg, nreg, ri; uint64_t regs; } gif;

static void gif_packed(unsigned reg, uint64_t d0, uint64_t d1) {
    switch (reg) {
    case 0x0: gs_write(0x00, d0 & 0x7FF); break;
    case 0x1: gs.r = d0 & 255; gs.g = (d0 >> 32) & 255; gs.b = d1 & 255; gs.a = (d1 >> 32) & 255; break;
    case 0x2: { uint32_t sb = (uint32_t)d0, tb = (uint32_t)(d0 >> 32), qb = (uint32_t)d1; memcpy(&gs.s, &sb, 4); memcpy(&gs.t, &tb, 4); memcpy(&gs.q, &qb, 4); } break;
    case 0x3: gs.u = d0 & 0x3FFF; gs.v = (d0 >> 32) & 0x3FFF; break;
    case 0x4: case 0xC: gs.fog = (d1 >> 36) & 255; vertex_kick(d0 & 0xFFFF, (d0 >> 32) & 0xFFFF, (d1 >> 4) & 0xFFFFFF, gs.fog, reg == 4 && !((d1 >> 47) & 1)); break;
    case 0x5: case 0xD: vertex_kick(d0 & 0xFFFF, (d0 >> 32) & 0xFFFF, (uint32_t)d1, gs.fog, reg == 5 && !((d1 >> 47) & 1)); break;
    case 0x6: case 0x7: case 0x8: case 0x9: gs_write(reg, d0); break;
    case 0xA: gs.fog = (d1 >> 36) & 255; break;
    case 0xE: gs_write(d1 & 0xFF, d0); break;
    default: break;
    }
}
static void gif_list(unsigned reg, uint64_t w) {
    if (reg == 0xE || reg == 0xF) return;
    switch (reg) {
    case 0x0: gs_write(0x00, w); break;
    case 0x1: gs_write(0x01, w); break;
    case 0x2: gs_write(0x02, w); break;
    case 0x3: gs_write(0x03, w); break;
    default: gs_write(reg, w); break;
    }
}

void dc_gs_gif_stream(const uint64_t *p, uint32_t qwc) {
    while (qwc) {
        if (!gif.left) {
            uint64_t t0 = p[0], t1 = p[1]; p += 2; qwc--;
            uint32_t nloop = t0 & 0x7FFF;
            gif.flg = (t0 >> 58) & 3; gif.nreg = (t0 >> 60) & 15; if (!gif.nreg) gif.nreg = 16;
            gif.regs = t1; gif.ri = 0;
            if (!nloop) continue;
            if ((t0 >> 46) & 1 && gif.flg < 2) gs_write(0x00, (t0 >> 47) & 0x7FF);
            if (gif.flg == 0) gif.left = nloop * gif.nreg;
            else if (gif.flg == 1) { gif.words = nloop * gif.nreg; gif.left = (gif.words + 1) / 2; }
            else gif.left = nloop;
            continue;
        }
        if (gif.flg == 0) {
            while (qwc && gif.left) {
                gif_packed((gif.regs >> (gif.ri * 4)) & 15, p[0], p[1]);
                p += 2; qwc--; gif.left--;
                if (++gif.ri == gif.nreg) gif.ri = 0;
            }
        } else if (gif.flg == 1) {
            while (qwc && gif.left) {
                for (int k = 0; k < 2 && gif.words; k++) {
                    gif_list((gif.regs >> (gif.ri * 4)) & 15, p[k]); gif.words--;
                    if (++gif.ri == gif.nreg) gif.ri = 0;
                }
                p += 2; qwc--; gif.left--;
            }
        } else {
            uint32_t n = gif.left < qwc ? gif.left : qwc;
            if (gif.flg == 2) xfer_feed(p, n * 16);
            p += n * 2; qwc -= n; gif.left -= n;
        }
    }
}

/* ---------------- frame / scene ---------------- */
void dc_gs_pvr_report(void) {
    printf("GS-PVR: frames %u prims %u verts %u entries op %u pt %u tr %u | drop off-target %u no-tex %u ovf %u | "
           "upl %u (%u B) conv %u (%u B, %u us) hits %u vramfail %u | VRAM free %lu\n",
           S.frames, S.prims, S.verts, S.entries[0], S.entries[1], S.entries[2], S.off_target, S.no_tex, S.ovf,
           S.uploads, S.upl_bytes, S.conv, S.conv_bytes, (unsigned)(S.conv_ns / 1000), S.hits, S.vram_fail,
           (unsigned long)pvr_mem_available());
}

void dc_gs_pvr_flip(void) {
#ifdef DC_FPU_DETECT
    {   /* game frame: re-arm FPU traps after a native fallback, per-site summary every 600 flips (src/fpu) */
        extern void dc_fpu_ee_tick(void); extern void dc_fpu_ee_report(void); static unsigned nf;
        dc_fpu_ee_tick(); if (++nf % 600 == 0) dc_fpu_ee_report();
    }
#endif
    strip_end();
    if (!frame_prims) { return; }
    pvr_wait_ready();
    pvr_scene_begin();
    for (int l = 0; l < 3; l++) {
        pvr_list_begin(list_id[l]);
        if (lcount[l]) pvr_prim(lbuf[l], lcount[l] * 32);
        pvr_list_finish();
        S.entries[l] = lcount[l];
        lcount[l] = 0; lserial[l] = 0;
    }
    pvr_scene_finish();
    frame_prims = 0; npalc = 0; pal_used = 0; dirty = 1; vn = 0;
    if (++S.frames % REPORT_FRAMES == 0) dc_gs_pvr_report();
}

void dc_gs_pvr_priv_write(uint32_t a, const uint64_t *gspriv) {
    uint32_t off = a & 0x1FF8;
    if (off == 0x80 || off == 0xA0) {     /* DISPLAY1/2: DW (VCK units) / (MAGH+1), DH+1 lines / (MAGV+1) */
        uint64_t d = gspriv[off >> 3]; uint32_t magh = (d >> 23) & 15, magv = (d >> 27) & 3, dw = (d >> 32) & 0xFFF, dh = (d >> 44) & 0x7FF;
        if (dw) { gs.disp_w = (dw + 1) / (magh + 1); gs.disp_h = (dh + 1) / (magv + 1); dirty = 1; }
    } else if (off == 0x70 || off == 0x90) {   /* DISPFB1/2 */
        int k = off == 0x90; uint32_t fbp = gspriv[off >> 3] & 0x1FF;
        if (fbp != gs.last_fbp[k]) { gs.last_fbp[k] = fbp; dc_gs_pvr_flip(); }
    }
}

void dc_gs_pvr_init_params(pvr_init_params_t *p) {
    memset(p, 0, sizeof *p);
    p->opb_sizes[0] = PVR_BINSIZE_16; p->opb_sizes[1] = PVR_BINSIZE_0; p->opb_sizes[2] = PVR_BINSIZE_16;
    p->opb_sizes[3] = PVR_BINSIZE_0; p->opb_sizes[4] = PVR_BINSIZE_8;
    p->vertex_buf_size = 768 * 1024;
    p->autosort_disabled = 1;          /* keep GS submission order for translucent polys */
    p->opb_overflow_count = 3;
}
int dc_gs_pvr_init(void) {
    pvr_init_params_t p; dc_gs_pvr_init_params(&p);
    int r = pvr_init(&p);
    pvr_set_pal_format(PVR_PAL_ARGB8888);
    PVR_SET(PVR_PT_ALPHA_REF, 0x80);
    for (int i = 0; i < VIEW_MAX; i++) views[i].upl = -1;
    return r;
}
