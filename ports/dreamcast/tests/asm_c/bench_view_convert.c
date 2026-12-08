/* SH-4 equivalence + timing of dc_gs_pvr.c view_convert (texture conversion of GS uploads) for the strength-reduction
 * patch src/prof/patches/dc_gs_pvr_view_convert.patch. Includes the real file (VC_SRC = original or patched copy) so the
 * static converter runs unchanged; converts a deterministic set of uploads (PSMT4/PSMT8 swizzled and raster, CT32 opaque /
 * 1-bit / graded alpha, CT24, CT16; all power-of-two sizes 8..1024 that fit; offsets px/py) and prints, per case, a
 * checksum of the converted VRAM bytes and the conversion time. Build/run: tests/asm_c/sh4_bench_view_convert.sh */
#include VC_SRC
#include <kos.h>

static uint32_t rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint64_t tot_ns[8]; static uint32_t tot_n[8];

static void one(int kind, unsigned tw, unsigned th, unsigned up_psm, unsigned tex_psm, unsigned rrw, unsigned rrh, uint32_t bytes,
                unsigned px, unsigned py, int alpha_mode) {
    memset(upl, 0, sizeof upl); memset(views, 0, sizeof views); nviews = 0;
    uint8_t *raw = malloc((bytes + 15) & ~15u);
    if (!raw) { printf("VC oom\n"); return; }
    for (uint32_t i = 0; i < bytes; i++) raw[i] = (uint8_t)rnd();
    if (up_psm == 0 && alpha_mode >= 0)   /* CT32 alpha: 0 opaque (>= 0x80), 1 binary (0 / 0x80), 2 graded */
        for (uint32_t i = 3; i < bytes; i += 4) raw[i] = alpha_mode == 0 ? (0x80 | raw[i]) : alpha_mode == 1 ? (raw[i] & 0x80) : raw[i];
    upl[0] = (upl_t){ raw, bytes, 0, (uint16_t)rrw, (uint16_t)rrh, (uint8_t)up_psm, 1, 0, 0 };
    view_t *V = &views[nviews++];
    V->upl = 0; V->px = px; V->py = py; V->psm = tex_psm; V->tw = tw; V->th = th; V->w = 1u << tw; V->h = 1u << th;
    uint64_t t0 = timer_ns_gettime64();
    int r = view_convert(V);
    uint64_t dt = timer_ns_gettime64() - t0;
    uint32_t sum = 0x811C9DC5u, n = 0;
    if (!r) {
        n = V->pal == 8 ? V->w * V->h : V->pal == 4 ? V->w * V->h / 2 : V->w * V->h * 2;
        const volatile uint16_t *p = (const volatile uint16_t *)V->vram;
        for (uint32_t i = 0; i < n / 2; i++) sum = (sum ^ p[i]) * 16777619u;
        pvr_mem_free(V->vram);
    }
    if (upl[0].raw) free(upl[0].raw);
    tot_ns[kind] += dt; tot_n[kind]++;
    printf("VC %d %ux%u up%u tex%x %ux%u b%u p%u,%u a%d: r%d fmt %08lx sum %08lx %lu us\n", kind, 1u << tw, 1u << th, up_psm, tex_psm,
           rrw, rrh, (unsigned)bytes, px, py, alpha_mode, r, (unsigned long)V->fmt, (unsigned long)sum, (unsigned long)(dt / 1000));
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    pvr_init_defaults();
    printf("VC start %s\n", VC_SRC);
    for (unsigned tw = 3; tw <= 10; tw++) for (unsigned th = 3; th <= 10; th++) {
        unsigned w = 1u << tw, h = 1u << th;
        if (w * h > 512 * 512) continue;   /* RAM for raw + twiddle buffers */
        if (w >= 128 && h >= 128) one(0, tw, th, 0, 0x14, w / 2, h / 4, w * h / 2, 0, 0, -1);           /* PSMT4 swizzled (CT32 upload) */
        if (w >= 128 && h >= 64)  one(1, tw, th, 0, 0x13, w / 2, h / 2, w * h, 0, 0, -1);               /* PSMT8 swizzled */
        one(2, tw, th, 0x14, 0x14, w, h, w * h / 2, 0, 0, -1);                                          /* PSMT4 raster */
        one(3, tw, th, 0x13, 0x13, w, h, w * h, 0, 0, -1);                                              /* PSMT8 raster */
        one(4, tw, th, 0, 0, w, h, w * h * 4, 0, 0, (tw + th) % 3);                                     /* CT32 opaque/binary/graded */
        one(5, tw, th, 2, 2, w, h, w * h * 2, 0, 0, -1);                                                /* CT16 */
        if (w <= 256 && h <= 256) one(6, tw, th, 1, 1, w, h, w * h * 3, 0, 0, -1);                      /* CT24 */
        if (w <= 128 && h <= 128) one(7, tw, th, 0, 0, w + 64, h + 32, (w + 64) * (h + 32) * 4, 64, 32, 2);   /* CT32 with offset */
    }
    static const char *K[8] = {"psmt4-swz", "psmt8-swz", "psmt4-raw", "psmt8-raw", "ct32", "ct16", "ct24", "ct32-ofs"};
    for (int k = 0; k < 8; k++) printf("VCT %-9s %3lu cases %8lu us\n", K[k], (unsigned long)tot_n[k], (unsigned long)(tot_ns[k] / 1000));
    printf("VC done\n");
    return 0;
}
