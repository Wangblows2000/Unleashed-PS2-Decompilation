/* Native-leaf (PVN1) test ELF for the GS -> PVR backend (src/pvr). The synthetic SVRs of tests/pvr/mk_leaves.py are
 * uploaded the way the game's builder func_00534AB0 does it (CLUT, then levels / row bands, each IMAGE transfer a DMA
 * REF straight from the loaded asset), three ways, and drawn side by side:
 *   row A: ORIGINAL asset bytes, identified by hash against a pack of the original transfers (phase-2 path)
 *   row B: native leaf, identified from its stub / record offsets (bytes never read)
 *   row C: native leaf copied into a staging buffer that is overwritten after each upload (CSD path, func_004F64E0)
 *   row D: native leaf copied by the game's payload cache (func_00504520 -> func_005041B0(payload, GS payload bytes,
 *          name), mocked below: Heap_Alloc(size) + memcpy(size) into heap-garbage memory) through the backend's
 *          __wrap_func_005041B0 (src/pvr/gs_pvr.c), which sizes the copy to the leaf; without the wrapper (weak, NULL:
 *          a backend before it) the copy is made at the GS payload size, the measured failure
 * check_inl.py compares the rows pixel for pixel. Also: a transfer inside a leaf's span without its stub and a
 * transfer at the right offset with the wrong size must not be identified from the leaf.
 * Lifetime (after frame 30): rows B/C released by a GS overwrite (plain uploads over their blocks), reloaded, re-uploaded
 * in place, swapped (overwrite + reload in one frame), released and reloaded again: native VRAM must follow the GS copy
 * (freed after the overwrite, free VRAM back to the released baseline, loaded state identical each time) and a re-upload
 * of a released record must reuse its VRAM (no load). The final screen is drawn from the last reload. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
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

/* -DINL_CHAIN (pvrtest_inl_chain.elf): the DMA owner's chain serial, one kick per texture (upload_tex: its transfers
 * are one chain) and per single transfer elsewhere; the backend then skips the stub re-read inside a chain. Same
 * output as pvrtest_inl.elf. */
#ifdef INL_CHAIN
volatile uint32_t dc_dma_chain_serial;
static int in_chain;
#define CHAIN_KICK() do { if (!in_chain) dc_dma_chain_serial++; } while (0)
#define CHAIN_BEGIN() do { dc_dma_chain_serial++; in_chain = 1; } while (0)
#define CHAIN_END() do { in_chain = 0; } while (0)
#else
#define CHAIN_KICK() do { } while (0)
#define CHAIN_BEGIN() do { } while (0)
#define CHAIN_END() do { } while (0)
#endif
/* one IMAGE transfer whose data the GIF reads in place from src (a DMA REF tag) */
static void upload_ref(uint32_t dbp, uint32_t dpsm, uint32_t rrw, uint32_t rrh, const void *src, uint32_t bytes) {
    uint32_t dbw = rrw / 64 ? rrw / 64 : 1;
    CHAIN_KICK();
    ad_begin();
    ad(BITBLTBUF, ((uint64_t)dbp << 32) | ((uint64_t)dbw << 48) | ((uint64_t)dpsm << 56));
    ad(TRXPOS, 0); ad(TRXREG, rrw | ((uint64_t)rrh << 32)); ad(TRXDIR, 0);
    ad_end();
    giftag((bytes + 15) / 16, 1, 0, 0, 2, 0, 0);
    flush();
    dc_gs_gif_stream((const uint64_t *)src, (bytes + 15) / 16);
}

typedef struct { uint32_t tbp0, cbp; int ok; } view_t;
static view_t vw[4][INL_N];
#define COLW (640 / INL_N)                         /* one column per texture (tests/pvr/check_inl.py) */
static uint32_t gs_next = 144 * 32;              /* blocks after the 640x448 CT32 frame (pages 0..139) */
static uint32_t expect_inl, tbase[4][INL_N], rstart[4], gs_end, dvram;
static int counting = 1, draw_row[4] = { 1, 1, 1, 1 };
/* all transfers of texture i from payload address pay (row r); returns the TEX0 addresses */
static void upload_tex(int r, int i, const uint8_t *pay) {
    const inl_tex_t *T = &inl_tex[i];
    view_t *v = &vw[r][i];
    gs_next = (gs_next + 31) & ~31u;
    tbase[r][i] = gs_next;
    CHAIN_BEGIN();
    for (uint32_t k = 0; k < T->nx; k++) {
        const inl_xfer_t *x = &T->x[k];
        if (x->kind == 0) v->cbp = gs_next;
        if (x->kind == 1) v->tbp0 = gs_next;
        upload_ref(gs_next, x->dpsm, x->rrw, x->rrh, pay + x->off, x->bytes);
        gs_next += (x->bytes + 255) / 256;
        if (r && counting) expect_inl++;
    }
    CHAIN_END();
    v->ok = 1;
}

static uint8_t staging[65536] __attribute__((aligned(32)));
static const int st[] = { 0, 2, 3, 6, 8, 9 };
#define NST (sizeof st / sizeof st[0])
static void upload_staged(int i) {
    memcpy(staging, inl_blob + inl_tex[i].leaf_pay, sizeof staging);
    upload_tex(2, i, staging);
    memset(staging, 0xA5, sizeof staging);   /* buffer reused: the stub and data are gone before the draw */
}
/* the game's payload cache (func_005041B0): (key, name) -> Heap_Alloc(size) + memcpy(size); the wrapper calls it */
#define HEAP_SLACK 65536                         /* the bytes after a heap block: garbage, as in the game's heap */
static struct { const void *key, *name; void *p; int32_t size; } pc[INL_N];
static unsigned npc, pc_hits;
void *__real_func_005041B0(void *key, int32_t size, void *name) {
    for (unsigned k = 0; k < npc; k++) if (pc[k].key == key && pc[k].name == name) { pc_hits++; return pc[k].p; }
    if (npc == INL_N) return NULL;
    uint8_t *p = memalign(32, size + HEAP_SLACK);
    if (!p) return NULL;
    memset(p, 0xA5, size + HEAP_SLACK);
    memcpy(p, key, size);
    pc[npc].key = key; pc[npc].name = name; pc[npc].p = p; pc[npc].size = size; npc++;
    return p;
}
extern void *__wrap_func_005041B0(void *key, int32_t size, void *name) __attribute__((weak));
extern uint32_t gs_pvr_leaf_bytes(const void *payload) __attribute__((weak));
static void *payload_copy(int i) {   /* func_00504520: size = GS payload bytes of the header (= the stub's span) */
    const uint8_t *pay = inl_blob + inl_tex[i].leaf_pay;
    int32_t size = (int32_t)((const pvn_stub_t *)pay)->span;
    void *name = (void *)inl_tex[i].name;
    return __wrap_func_005041B0 ? __wrap_func_005041B0((void *)pay, size, name) : __real_func_005041B0((void *)pay, size, name);
}
static void upload_all(void) {
    rstart[0] = gs_next;
    for (int i = 0; i < INL_N; i++) upload_tex(0, i, inl_blob + inl_tex[i].orig_pay);
    rstart[1] = (gs_next + 31) & ~31u;
    for (int i = 0; i < INL_N; i++) upload_tex(1, i, inl_blob + inl_tex[i].leaf_pay);
    rstart[2] = (gs_next + 31) & ~31u;
    for (unsigned k = 0; k < NST; k++) upload_staged(st[k]);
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
    gs_end = gs_next;
    /* row D after gs_end: never overwritten by the lifetime phase, its VRAM is a constant offset (dvram) */
    uint32_t v0 = gs_pvr_tex_stats.inl_vram;
    rstart[3] = (gs_next + 31) & ~31u;
    uint32_t grow = 0, shrink = 0;
    for (int i = 0; i < INL_N; i++) {
        const uint8_t *pay = inl_blob + inl_tex[i].leaf_pay;
        uint32_t span = ((const pvn_stub_t *)pay)->span, n = gs_pvr_leaf_bytes ? gs_pvr_leaf_bytes(pay) : 0;
        if (n > span) grow++;
        if (n && n < span) shrink++;
        void *c = payload_copy(i);
        if (c && payload_copy(i) != c) printf("PVRINL: payload copy: second call returned another copy\n");
        if (c) upload_tex(3, i, c);
    }
    printf("PVRINL: payload copies: wrapper %s, %u copies, %u hits, leaf > span %u, leaf < span %u\n",
           __wrap_func_005041B0 ? "yes" : "NO", npc, pc_hits, (unsigned)grow, (unsigned)shrink);
    dvram = gs_pvr_tex_stats.inl_vram - v0;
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
    for (int r = 0; r < 4; r++)
        for (int i = 0; i < INL_N; i++) {
            const view_t *v = &vw[r][i];
            if (!v->ok || !draw_row[r]) continue;
            const inl_xfer_t *x = NULL;
            for (uint32_t k = 0; k < inl_tex[i].nx; k++) if (inl_tex[i].x[k].kind == 1) { x = &inl_tex[i].x[k]; break; }
            uint32_t w = 1u << x->tw, cpsm = inl_tex[i].pf == 9 ? 0 : 2;
            ad_begin();
            ad(TEX0_1, v->tbp0 | (uint64_t)(w / 64 ? w / 64 : 1) << 14 | (uint64_t)x->vpsm << 20 | (uint64_t)x->tw << 26 |
                       (uint64_t)x->th << 30 | 1ull << 34 | 1ull << 35 | (uint64_t)v->cbp << 37 | (uint64_t)cpsm << 51);
            ad_end();
            float f = w >= 512 ? 7.5f : 1.5f;   /* texels per PVR pixel: pixel centres at texel quarters (no boundary rounding) */
            sprite_uv(i * COLW, r * 112, i * COLW + COLW, r * 112 + 56, COLW * f, 60 * f);
            flush();
        }
}

/* ---- lifetime: GS overwrite frees, re-upload reuses, VRAM returns to baseline */
static void frames(int n) { for (int k = 0; k < n; k++) { draw(); dc_gs_pvr_flip(); } }
static void reload_bc(void) {   /* rows B and C again, at their GS blocks */
    uint32_t save = gs_next;
    counting = 0;
    for (int i = 0; i < INL_N; i++) { gs_next = tbase[1][i]; upload_tex(1, i, inl_blob + inl_tex[i].leaf_pay); }
    for (unsigned k = 0; k < NST; k++) { gs_next = tbase[2][st[k]]; upload_staged(st[k]); }
    counting = 1; gs_next = save;
}
static void overwrite_bc(void) {   /* plain CT32 uploads over every block of rows B, C and the negative cases */
    memset(staging, 0x5A, sizeof staging);
    for (uint32_t b = rstart[1]; b < gs_end; b += 256) {
        uint32_t n = gs_end - b < 256 ? gs_end - b : 256;
        upload_ref(b, 0, 64, n, staging, n * 256);
    }
}
typedef struct { uint32_t free, tex, deferred, vram, park, reuse, drop, loads, miss, fail; } snap_t;
static snap_t snap(void) {
    gs_pvr_vram_t u; gs_pvr_vram_usage(&u);
    const gs_pvr_tex_stats_t *S = &gs_pvr_tex_stats;
    snap_t s = { u.free, u.tex, u.deferred, S->inl_vram - dvram, S->inl_park, S->inl_reuse, S->inl_drop, S->dma + S->sq, S->miss, S->inl_fail };
    return s;
}
static int lt_fail;
static void expect(const char *what, uint32_t got, uint32_t want) {
    if (got != want) { lt_fail++; printf("PVRINL: lifetime MISMATCH %s: %u (expect %u)\n", what, (unsigned)got, (unsigned)want); }
}
static void lifetime(void) {
    const uint32_t ntex = INL_N + NST;   /* one VRAM-holding TEX record per texture (mip levels / extra bands: KNOWN) */
    const int settle = 8;                /* > park window (2 flips) + retirement margin (3 flips) */
    snap_t s0 = snap();
    /* release: the GS copies of rows B/C are overwritten */
    draw_row[1] = draw_row[2] = 0;
    overwrite_bc();
    snap_t s1a = snap();
    frames(settle);
    snap_t s1 = snap();
    printf("PVRINL: lifetime release: inl vram %u -> %u, parked %u | settled: park %u drop +%u deferred %u tex %u -> %u free %u -> %u (+%u)\n",
           (unsigned)s0.vram, (unsigned)s1a.vram, (unsigned)s1a.park, (unsigned)s1.park, (unsigned)(s1.drop - s0.drop),
           (unsigned)s1.deferred, (unsigned)s0.tex, (unsigned)s1.tex, (unsigned)s0.free, (unsigned)s1.free, (unsigned)(s1.free - s0.free));
    expect("released inl vram", s1a.vram, 0); expect("parked", s1a.park, s0.vram); expect("settled park", s1.park, 0);
    expect("dropped", s1.drop - s0.drop, ntex); expect("deferred", s1.deferred, 0); expect("tex after release", s1.tex, s0.tex - s0.vram);
    if (s1.free < s0.free + s0.vram) { lt_fail++; printf("PVRINL: lifetime MISMATCH free after release\n"); }
    /* reload: fresh loads */
    reload_bc(); draw_row[1] = draw_row[2] = 1;
    frames(settle);
    snap_t s2 = snap();
    printf("PVRINL: lifetime reload: inl vram %u loads +%u reuse +%u free %u (first load %u)\n", (unsigned)s2.vram,
           (unsigned)(s2.loads - s1.loads), (unsigned)(s2.reuse - s1.reuse), (unsigned)s2.free, (unsigned)s0.free);
    expect("reloaded inl vram", s2.vram, s0.vram); expect("reload loads", s2.loads - s1.loads, ntex);
    expect("reload reuse", s2.reuse - s1.reuse, 0); expect("reloaded free", s2.free, s0.free);
    /* re-upload in place: the overwrite of each upload by itself reuses its VRAM */
    reload_bc();
    frames(settle);
    snap_t s3 = snap();
    printf("PVRINL: lifetime in-place: reuse +%u (expect %u) loads +%u drop +%u free %u\n", (unsigned)(s3.reuse - s2.reuse), (unsigned)ntex,
           (unsigned)(s3.loads - s2.loads), (unsigned)(s3.drop - s2.drop), (unsigned)s3.free);
    expect("in-place reuse", s3.reuse - s2.reuse, ntex); expect("in-place loads", s3.loads - s2.loads, 0);
    expect("in-place drop", s3.drop - s2.drop, 0); expect("in-place free", s3.free, s2.free); expect("in-place vram", s3.vram, s0.vram);
    /* swap: other data over the blocks, then the textures again in the same frame */
    overwrite_bc(); reload_bc();
    frames(settle);
    snap_t s4 = snap();
    printf("PVRINL: lifetime swap: reuse +%u (expect %u) loads +%u drop +%u free %u\n", (unsigned)(s4.reuse - s3.reuse), (unsigned)ntex,
           (unsigned)(s4.loads - s3.loads), (unsigned)(s4.drop - s3.drop), (unsigned)s4.free);
    expect("swap reuse", s4.reuse - s3.reuse, ntex); expect("swap loads", s4.loads - s3.loads, 0);
    expect("swap drop", s4.drop - s3.drop, 0); expect("swap free", s4.free, s2.free); expect("swap vram", s4.vram, s0.vram);
    /* release again: back to the released baseline */
    draw_row[1] = draw_row[2] = 0;
    overwrite_bc();
    frames(settle);
    snap_t s5 = snap();
    printf("PVRINL: lifetime release 2: free %u (baseline %u) tex %u (baseline %u) inl vram %u park %u deferred %u\n", (unsigned)s5.free,
           (unsigned)s1.free, (unsigned)s5.tex, (unsigned)s1.tex, (unsigned)s5.vram, (unsigned)s5.park, (unsigned)s5.deferred);
    expect("baseline free", s5.free, s1.free); expect("baseline tex", s5.tex, s1.tex); expect("release 2 vram", s5.vram, 0);
    expect("release 2 park", s5.park, 0); expect("release 2 deferred", s5.deferred, 0);
    /* final reload: the screen check (check_inl.py) runs on these uploads */
    reload_bc(); draw_row[1] = draw_row[2] = 1;
    frames(settle);
    snap_t s6 = snap();
    expect("final free", s6.free, s2.free); expect("final vram", s6.vram, s0.vram); expect("final loads", s6.loads - s5.loads, ntex);
    expect("MISS", s6.miss - s0.miss, 0); expect("fail", s6.fail - s0.fail, 0);
    printf("PVRINL: lifetime reload 2: free %u (loaded %u) inl vram %u loads +%u | MISS +%u fail +%u -> %s\n", (unsigned)s6.free,
           (unsigned)s2.free, (unsigned)s6.vram, (unsigned)(s6.loads - s5.loads), (unsigned)(s6.miss - s0.miss),
           (unsigned)(s6.fail - s0.fail), lt_fail ? "FAIL" : "PASS");
}

/* ---- churn: the game's texture swapping. Every frame the textures go through ONE GS address in turn, each drawn
 * before the next replaces it (band below row A, not probed by check_inl.py): the replaced upload's VRAM is parked
 * and taken back a frame later, with its views. Variations by frame: the order, textures left out for a few frames
 * (parked VRAM ages out), a second address, uploads that are replaced undrawn, an identical re-upload, a re-upload
 * after only the texture's blocks were overwritten, and a draw with another texture's CLUT before the right one. */
static uint32_t churn_base;
static void churn_draw(int i, const view_t *v, uint32_t cbp, int slot) {
    const inl_xfer_t *x = NULL;
    for (uint32_t k = 0; k < inl_tex[i].nx; k++) if (inl_tex[i].x[k].kind == 1) { x = &inl_tex[i].x[k]; break; }
    uint32_t w = 1u << x->tw, cpsm = inl_tex[i].pf == 9 ? 0 : 2;
    ad_begin();
    ad(TEX0_1, v->tbp0 | (uint64_t)(w / 64 ? w / 64 : 1) << 14 | (uint64_t)x->vpsm << 20 | (uint64_t)x->tw << 26 |
               (uint64_t)x->th << 30 | 1ull << 34 | 1ull << 35 | (uint64_t)cbp << 37 | (uint64_t)cpsm << 51);
    ad_end();
    float f = w >= 512 ? 7.5f : 1.5f;
    sprite_uv(slot * COLW, 62, slot * COLW + COLW, 106, COLW * f, 44 * f);
    flush();
}
static void churn(int frame) {
    static view_t cv;
    uint32_t save = gs_next;
    counting = 0;
    for (int n = 0; n < INL_N; n++) {
        int i = (n * 5 + frame) % INL_N;
        if (i == 7) continue;                                      /* the banded 512 texture: two uploads, kept in its rows */
        if ((frame / 4 + i) % 5 == 0) continue;                    /* out for 4 frames */
        gs_next = churn_base + ((frame + i) % 7 == 0 ? 64 : 0);    /* now and then at another address */
        upload_tex(0, i, inl_blob + inl_tex[i].leaf_pay);
        cv = vw[0][i];
        if ((frame + n) % 6 == 1) continue;                        /* replaced undrawn */
        if ((frame + n) % 4 == 2) { gs_next = cv.cbp ? cv.cbp : cv.tbp0; upload_tex(0, i, inl_blob + inl_tex[i].leaf_pay); }   /* identical */
        if (cv.cbp && (frame + n) % 7 == 3) {   /* the texture's blocks overwritten, then the asset again: its first transfer is
                                                 * identical, the following one is not */
            memset(staging, 0x33, 1024);
            upload_ref(cv.tbp0, 0, 16, 16, staging, 1024);
            gs_next = cv.cbp; upload_tex(0, i, inl_blob + inl_tex[i].leaf_pay);
        }
        if (cv.cbp && (frame + n) % 5 == 0) churn_draw(i, &cv, vw[1][(i + 1) % INL_N].cbp ? vw[1][(i + 1) % INL_N].cbp : cv.cbp, n);
        churn_draw(i, &cv, cv.cbp, n);
        if ((frame + n) % 3 == 0) churn_draw(i, &cv, cv.cbp, n);   /* a second state on the same view */
    }
    counting = 1; gs_next = save;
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
    view_t rowa[INL_N];
    memcpy(rowa, vw[0], sizeof rowa);   /* upload_tex(0, ..) in churn() writes vw[0]: row A's addresses are put back */
    churn_base = (gs_next + 31 + 2048) & ~31u;
    for (int frame = 0;; frame++) {
        draw();
        if (frame > 30) {
            churn(frame);
            memcpy(vw[0], rowa, sizeof rowa);
            if (frame == 90) {
                gs_pvr_vram_t u; gs_pvr_vram_usage(&u);
                printf("PVRINL: churn: tex %u clut %u MISS %u (view %u clut %u) inl %u reuse %u (%u B) park %u drop %u vram %u fail %u | free %u tex %u deferred %u\n",
                       (unsigned)S->tex_hit, (unsigned)S->clut_hit, (unsigned)S->miss, (unsigned)S->miss_view, (unsigned)S->miss_clut,
                       (unsigned)S->inl, (unsigned)S->inl_reuse, (unsigned)S->inl_reuse_bytes, (unsigned)S->inl_park, (unsigned)S->inl_drop,
                       (unsigned)S->inl_vram, (unsigned)S->inl_fail, (unsigned)u.free, (unsigned)u.tex, (unsigned)u.deferred);
                dc_gs_pvr_report();
            }
        }
        dc_gs_pvr_flip();
        if (frame == 30) {
            dc_gs_pvr_report();
            printf("PVRINL: frame 30: tex %u clut %u MISS %u (view %u clut %u) pal full %u | inl %u fail %u\n", (unsigned)S->tex_hit,
                   (unsigned)S->clut_hit, (unsigned)S->miss, (unsigned)S->miss_view, (unsigned)S->miss_clut, (unsigned)S->pal_full,
                   (unsigned)S->inl, (unsigned)S->inl_fail);
            lifetime();
            dc_gs_pvr_report();
            printf("PVRINL: ready\n");
#ifdef INL_TIGHT   /* pvrtest_inl_tight.elf: the churn with VRAM nearly full (2 KiB blocks taken until INL_TIGHT bytes
                    * are left): allocations go through the release steps of vram_alloc (eviction, parked VRAM,
                    * mid-frame flush); same screen, no texture lost */
            { unsigned nb = 0; while (pvr_mem_available() > INL_TIGHT + 4096u && pvr_mem_malloc(2048)) nb++;
              printf("PVRINL: tight: %u blocks of 2 KiB taken, %u B free\n", nb, (unsigned)pvr_mem_available()); }
#endif
        }
    }
    return 0;
}
