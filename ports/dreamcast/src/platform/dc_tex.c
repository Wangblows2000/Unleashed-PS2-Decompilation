#include "../dma/dc_dma.h"
#include "dc_tex.h"
#include "third_party/file_dctex.h"
#include <string.h>
#include <stdlib.h>

int dc_tex_is_dt(const void *data, uint32_t size) {
    return size >= 32 && fDtFourccMatches((const fDtHeader *)data);
}

int dc_tex_upload(const void *data, uint32_t size, dc_tex *out) {
    const fDtHeader *h = (const fDtHeader *)data;
    uint32_t tsz;
    if (!dc_tex_is_dt(data, size) || !fDtValidateHeader(h)) return -1;
    tsz = (uint32_t)fDtGetTextureSize(h);
    if (fDtGetHeaderSize(h) + tsz > size) return -1;
    out->vram = pvr_mem_malloc(tsz);
    if (!out->vram) return -1;
    dc_vram_put(out->vram, fDtGetPvrTexData(h), tsz, 1);   /* through the PVR (src/dma/dc_dma.c) */
    out->pvr_type = h->pvr_type; out->w = (uint16_t)fDtGetWidth(h); out->h = (uint16_t)fDtGetHeight(h); out->size = tsz;
    {   /* keep the 32-byte header so TA parameters can be derived later */
        fDtHeader *c = (fDtHeader *)malloc(sizeof *c);
        if (c) memcpy(c, h, sizeof *c);
        out->hdr_copy = c;
    }
    return 0;
}

void dc_tex_free(dc_tex *t) {
    if (t->vram) pvr_mem_free(t->vram);
    free((void *)t->hdr_copy);
    memset(t, 0, sizeof *t);
}

void dc_tex_poly_hdr(pvr_poly_hdr_t *hdr, const dc_tex *t, int list, int blend) {
    pvr_poly_cxt_t cxt;
    pvr_poly_cxt_txr(&cxt, list, PVR_TXRFMT_RGB565 | PVR_TXRFMT_TWIDDLED, t->w, t->h, t->vram, PVR_FILTER_BILINEAR);
    if (blend) { cxt.blend.src = PVR_BLEND_SRCALPHA; cxt.blend.dst = PVR_BLEND_INVSRCALPHA; cxt.txr.alpha = PVR_TXRALPHA_ENABLE; }
    pvr_poly_compile(hdr, &cxt);
    fDtSetTAParameters(hdr, (const fDtHeader *)t->hdr_copy, t->vram);
}
