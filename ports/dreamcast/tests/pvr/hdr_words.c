/* gs_pvr.c hdr_words == pvr_poly_cxt_* + pvr_poly_compile (the KOS source) | TA_PCW_STRIP6 on every context build_full can ask for.
 * TEST ONLY, host: sh tests/pvr/hdr_words.sh */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "pvr_prim.inc"
enum { TA_OP = 0, TA_PT = 1, TA_TR = 2 };
#define TA_PCW_STRIP6 (3u << 18)
#include "hdr_words.inc"
static uint32_t rs = 1; static uint32_t rnd(uint32_t n) { rs = rs * 1103515245u + 12345u; return (rs >> 8) % n; }
int main(void) {
    static const pvr_list_t lid[3] = { PVR_LIST_OP_POLY, PVR_LIST_PT_POLY, PVR_LIST_TR_POLY };
    static const uint32_t fm[5] = { PVR_TXRFMT_RGB565 | PVR_TXRFMT_TWIDDLED, PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_VQ_ENABLE | PVR_TXRFMT_TWIDDLED,
        PVR_TXRFMT_PAL4BPP | PVR_TXRFMT_4BPP_PAL(63), PVR_TXRFMT_PAL8BPP | PVR_TXRFMT_8BPP_PAL(3), PVR_TXRFMT_RGB565 | PVR_TXRFMT_NONTWIDDLED | PVR_TXRFMT_X32_STRIDE };
    static const uint32_t zc[4] = { PVR_DEPTHCMP_ALWAYS, PVR_DEPTHCMP_GEQUAL, PVR_DEPTHCMP_GREATER, PVR_DEPTHCMP_NEVER };
    uint32_t bad = 0, n = 4000000;
    for (uint32_t t = 0; t < n; t++) {
        hdr_in_t H; pvr_poly_cxt_t cx; pvr_poly_hdr_t a; uint32_t b[8] __attribute__((aligned(32)));
        memset(&H, 0, sizeof H);
        H.list = rnd(3); H.src = rnd(8); H.dst = rnd(8); H.zcmp = zc[rnd(4)]; H.znowr = rnd(2); H.fge = rnd(2); H.clip = rnd(2); H.tex = rnd(4) != 0;
        H.fmt = fm[rnd(5)]; H.w = 8u << rnd(8); H.h = 8u << rnd(8); H.bilinear = rnd(2); H.noalpha = rnd(2);
        const int cu = rnd(2), cv = rnd(2);
        H.uvclamp = (uint32_t)cu << 1 | (uint32_t)cv; H.ptr = (const void *)(uintptr_t)(0xA4000000u + rnd(0x800000 / 32) * 32);
        const int has_a = H.list != TA_OP;                 /* gs_pvr.c build_full until 2026-12-23 */
        if (H.tex) {
            pvr_poly_cxt_txr(&cx, lid[H.list], H.fmt, H.w, H.h, (pvr_ptr_t)(uintptr_t)H.ptr, H.bilinear ? PVR_FILTER_BILINEAR : PVR_FILTER_NEAREST);
            cx.txr.env = has_a ? PVR_TXRENV_MODULATEALPHA : PVR_TXRENV_MODULATE;
            cx.txr.alpha = H.noalpha ? PVR_TXRALPHA_DISABLE : PVR_TXRALPHA_ENABLE;
            cx.txr.uv_clamp = cu && cv ? PVR_UVCLAMP_UV : cu ? PVR_UVCLAMP_U : cv ? PVR_UVCLAMP_V : PVR_UVCLAMP_NONE;
        } else pvr_poly_cxt_col(&cx, lid[H.list]);
        cx.gen.alpha = has_a; cx.gen.culling = PVR_CULLING_SMALL; cx.gen.shading = true; cx.blend.src = H.src; cx.blend.dst = H.dst;
        cx.depth.comparison = H.zcmp; cx.depth.write = H.znowr ? PVR_DEPTHWRITE_DISABLE : PVR_DEPTHWRITE_ENABLE;
        if (H.fge) { cx.gen.fog_type = PVR_FOG_VERTEX; cx.gen.specular = true; } else cx.gen.fog_type = PVR_FOG_DISABLE;
        if (H.clip) cx.gen.clip_mode = PVR_USERCLIP_INSIDE;
        pvr_poly_compile(&a, &cx); a.cmd |= TA_PCW_STRIP6;
        hdr_words(b, &H);
        if (memcmp(&a, b, 16)) { if (!bad++) printf("first: %08x %08x %08x %08x | %08x %08x %08x %08x\n", a.cmd, a.mode1, a.mode2, a.mode3, b[0], b[1], b[2], b[3]); }
    }
    printf("hdr_words: %u of %u headers differ\n", bad, n);
    return bad != 0;
}
