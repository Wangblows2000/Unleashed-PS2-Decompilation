/* Native-leaf (PVN1) test ELF for the GS -> PVR backend (src/pvr). The synthetic SVRs of tests/pvr/mk_leaves.py are
 * uploaded the way the game's builder func_00534AB0 does it (CLUT, then levels / row bands, each IMAGE transfer a DMA
 * REF straight from the loaded asset), three ways, and drawn side by side:
 *   row A: ORIGINAL asset bytes, identified by hash against a pack of the original transfers (phase-2 path)
 *   row B: native leaf, identified from its stub / record offsets (bytes never read)
 *   row C: native leaf copied into a staging buffer that is overwritten after each upload (CSD path, func_004F64E0)
 * check_inl.py compares the rows pixel for pixel. Also: a transfer inside a leaf's span without its stub and a
 * transfer at the right offset with the wrong size must not be identified from the leaf. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvrtex.h"
#include "inl_data.h"

KOS_INIT_FLAGS(INIT_DEFAULT);
extern const uint8_t inl_blob[], inl_pack[], inl_pack_end[];

#define PK_QW 4096
static uint64_t pk[2 * PK_QW] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { if (pq < PK_QW) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; } }
static void giftag(uint32_t nloop, int eop, int pre, uint32_t prim, int flg, int nreg, uint64_t regs) {
    qw((nloop & 0x7FFF) | ((uint64_t)eop << 15) | ((uint64_t)pre << 46) | ((uint64_t)(prim & 0x7FF) << 47) |
       ((uint64_t)flg << 58) | ((uint64_t)(nreg & 15) << 60), regs);
}
static uint32_t ad_pos, ad_n;
static void ad_begin(void) { ad_pos = pq; qw(0, 0); ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { qw(v, reg); ad_n++; }
static void ad_end(void) { pk[2 * ad_pos] = ad_n | (1ull << 60); pk[2 * ad_pos + 1] = 0xE; }
static void flush(void) { dc_gs_gif_stream(pk, pq); pq = 0; }
enum { TEX0_1 = 0x06, CLAMP_1 = 0x08, TEX1_1 = 0x14, XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40, TEST_1 = 0x47,
       FRAME_1 = 0x4C, ZBUF_1 = 0x4E, BITBLTBUF = 0x50, TRXPOS = 0x51, TRXREG = 0x52, TRXDIR = 0x53 };

/* one IMAGE transfer whose data the GIF reads in place from src (a DMA REF tag) */
static void upload_ref(uint32_t dbp, uint32_t dpsm, uint32_t rrw, uint32_t rrh, const void *src, uint32_t bytes) {
    uint32_t dbw = rrw / 64 ? rrw / 64 : 1;
    ad_begin();
    ad(BITBLTBUF, ((uint64_t)dbp << 32) | ((uint64_t)dbw << 48) | ((uint64_t)dpsm << 56));
    ad(TRXPOS, 0); ad(TRXREG, rrw | ((uint64_t)rrh << 32)); ad(TRXDIR, 0);
    ad_end();
    giftag((bytes + 15) / 16, 1, 0, 0, 2, 0, 0);
    flush();
    dc_gs_gif_stream((const uint64_t *)src, (bytes + 15) / 16);
}

typedef struct { uint32_t tbp0, cbp; int ok; } view_t;
static view_t vw[3][INL_N];
static uint32_t gs_next = 144 * 32;              /* blocks after the 640x448 CT32 frame (pages 0..139) */
static uint32_t expect_inl;
/* all transfers of texture i from payload address pay (row r); returns the TEX0 addresses */
static void upload_tex(int r, int i, const uint8_t *pay) {
    const inl_tex_t *T = &inl_tex[i];
    view_t *v = &vw[r][i];
    gs_next = (gs_next + 31) & ~31u;
    for (uint32_t k = 0; k < T->nx; k++) {
        const inl_xfer_t *x = &T->x[k];
        if (x->kind == 0) v->cbp = gs_next;
        if (x->kind == 1) v->tbp0 = gs_next;
        upload_ref(gs_next, x->dpsm, x->rrw, x->rrh, pay + x->off, x->bytes);
        gs_next += (x->bytes + 255) / 256;
        if (r) expect_inl++;
    }
    v->ok = 1;
}

static uint8_t staging[65536] __attribute__((aligned(32)));
static void upload_all(void) {
    for (int i = 0; i < INL_N; i++) upload_tex(0, i, inl_blob + inl_tex[i].orig_pay);
    for (int i = 0; i < INL_N; i++) upload_tex(1, i, inl_blob + inl_tex[i].leaf_pay);
    static const int st[] = { 0, 2, 3, 6, 8, 9 };
    for (unsigned k = 0; k < sizeof st / sizeof st[0]; k++) {
        int i = st[k];
        memcpy(staging, inl_blob + inl_tex[i].leaf_pay, sizeof staging);
        upload_tex(2, i, staging);
        memset(staging, 0xA5, sizeof staging);   /* buffer reused: the stub and data are gone before the draw */
    }
    /* negative cases: no identification from the leaf */
    uint32_t bad0 = gs_pvr_tex_stats.inl_bad, inl0 = gs_pvr_tex_stats.inl;
    const inl_tex_t *T = &inl_tex[0];
    upload_ref(gs_next, 0, 16, 16, inl_blob + T->leaf_pay + T->x[1].off, 1024);            /* inside the span, no stub before */
    gs_next += 4;
    upload_ref(gs_next, T->x[0].dpsm, T->x[0].rrw, T->x[0].rrh, inl_blob + T->leaf_pay, T->x[0].bytes);   /* stub (resolves) */
    gs_next += (T->x[0].bytes + 255) / 256;
    upload_ref(gs_next, 0, 16, 16, inl_blob + T->leaf_pay + T->x[1].off, 1024);            /* right offset, wrong size */
    gs_next += 4;
    printf("PVRINL: negative: inl +%u (expect 1) bad +%u (expect 1)\n", (unsigned)(gs_pvr_tex_stats.inl - inl0),
           (unsigned)(gs_pvr_tex_stats.inl_bad - bad0));
    expect_inl++;
}

static uint64_t fb(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static void sprite_uv(float x0, float y0, float x1, float y1, float u1, float v1) {
    giftag(1, 0, 1, 6 | 1 << 4 | 1 << 8, 0, 6, 0x531531);   /* SPRITE, TME, FST */
    for (int k = 0; k < 2; k++) {
        float x = k ? x1 : x0, y = k ? y1 : y0, u = k ? u1 : 0, v = k ? v1 : 0;
        qw(128 | (128ull << 32), 128 | (128ull << 32));
        qw((uint32_t)(u * 16) | ((uint64_t)(uint32_t)(v * 16) << 32), 0);
        qw((uint32_t)((x + 2048) * 16) | ((uint64_t)(uint32_t)((y + 2048) * 16) << 32), 0);
    }
    (void)fb;
}
static void draw(void) {
    ad_begin();
    ad(FRAME_1, 0 | (10ull << 16)); ad(ZBUF_1, 300 | (1ull << 24) | (1ull << 32));
    ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad(PRMODECONT, 1); ad(TEX1_1, 0); ad(CLAMP_1, 0); ad(TEST_1, 1 << 16 | 1 << 17);
    ad_end();
    giftag(1, 0, 1, 6, 0, 4, 0x5151);                         /* clear */
    qw(40 | (40ull << 32), 40 | (128ull << 32)); qw((2048 * 16) | ((uint64_t)(2048 * 16) << 32), 0);
    qw(40 | (40ull << 32), 40 | (128ull << 32)); qw(((2048 + 640) * 16) | ((uint64_t)((2048 + 448) * 16) << 32), 0);
    flush();
    for (int r = 0; r < 3; r++)
        for (int i = 0; i < INL_N; i++) {
            const view_t *v = &vw[r][i];
            if (!v->ok) continue;
            const inl_xfer_t *x = NULL;
            for (uint32_t k = 0; k < inl_tex[i].nx; k++) if (inl_tex[i].x[k].kind == 1) { x = &inl_tex[i].x[k]; break; }
            uint32_t w = 1u << x->tw, cpsm = inl_tex[i].pf == 9 ? 0 : 2;
            ad_begin();
            ad(TEX0_1, v->tbp0 | (uint64_t)(w / 64 ? w / 64 : 1) << 14 | (uint64_t)x->vpsm << 20 | (uint64_t)x->tw << 26 |
                       (uint64_t)x->th << 30 | 1ull << 34 | 1ull << 35 | (uint64_t)v->cbp << 37 | (uint64_t)cpsm << 51);
            ad_end();
            float f = w >= 512 ? 7.5f : 1.5f;   /* texels per PVR pixel: pixel centres at texel quarters (no boundary rounding) */
            sprite_uv(i * 64, r * 112, i * 64 + 64, r * 112 + 56, 64 * f, 60 * f);
            flush();
        }
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    if (gs_pvr_attach_pack(inl_pack, (uint32_t)(inl_pack_end - inl_pack))) printf("PVRINL: pack rejected\n");
    static uint64_t gspriv[0x400];
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);   /* DISPLAY1 640 x 448 */
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    gspriv[0x70 >> 3] = 0; dc_gs_pvr_priv_write(0x12000070, gspriv);       /* DISPFB1 = FBP 0 */
    uint64_t t0 = timer_ns_gettime64();
    upload_all();
    uint64_t t1 = timer_ns_gettime64();
    const gs_pvr_tex_stats_t *S = &gs_pvr_tex_stats;
    printf("PVRINL: uploads %u us: inl %u (expect %u, %u B) in %u us, stub checks %u, bad %u, vram %u, fail %u | hashed %u (%u B, %u us)\n",
           (unsigned)((t1 - t0) / 1000), (unsigned)S->inl, (unsigned)expect_inl, (unsigned)S->inl_bytes, (unsigned)(S->inl_ns / 1000),
           (unsigned)S->inl_stub, (unsigned)S->inl_bad, (unsigned)S->inl_vram, (unsigned)S->inl_fail, (unsigned)S->xfers,
           (unsigned)S->xfer_bytes, (unsigned)(S->hash_ns / 1000));
    for (int frame = 0;; frame++) {
        draw();
        dc_gs_pvr_flip();
        if (frame == 30) {
            dc_gs_pvr_report();
            printf("PVRINL: frame 30: tex %u clut %u MISS %u (view %u clut %u) pal full %u | inl %u fail %u\n", (unsigned)S->tex_hit,
                   (unsigned)S->clut_hit, (unsigned)S->miss, (unsigned)S->miss_view, (unsigned)S->miss_clut, (unsigned)S->pal_full,
                   (unsigned)S->inl, (unsigned)S->inl_fail);
            printf("PVRINL: ready\n");
        }
    }
    return 0;
}
