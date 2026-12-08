/* Test textures of the PVR backend test, shared by pvrtest.c (GS IMAGE uploads) and dump_xfers.c (host program writing
 * the transfer list that assets/tools/pvrtex/pvrtex.py converts into the test's build-time texture pack).
 * The includer defines TT_UP(dbp, dbw, dpsm, w, h, data, bytes, is_clut, view_psm, view_tw, view_th, clut_rel):
 * view = TEX0 (psm, tw, th) the test draws the upload with; clut_rel = position of the paired CLUT upload relative to
 * this one (T8 views are baked with it at build time), -1 none. */
#ifndef TT_UP
#error TT_UP not defined
#endif
#include <stdint.h>
#define T_CHECK 0x3800       /* CT32 64x64 */
#define T_T8 0x3840          /* PSMT8 64x64 */
#define C_T8 0x3850          /* CT32 16x16 CLUT */
#define C_X(k) (0x3B00 + 4 * (k))
#define T_EV(k) (0x3C00 + 0x40 * (k))   /* PVRTEST_PRESSURE: 64x64 CT32 copies for eviction */   /* PVRTEST_PALS: extra CLUT copies */
#define T_T4 0x3860          /* PSMT4 64x64 */
#define C_T4 0x3870          /* CT32 8x2 CLUT */
#define T_ALPHA 0x3880       /* CT32 32x32 binary alpha */
#define T_SVR0 0x3900
#define C_SVR0 0x3980
#define T_SVR1 0x3A00
#define C_SVR1 0x3A80

static uint32_t csm1(uint32_t i) { return (i & ~0x18u) | ((i & 8) << 1) | ((i & 0x10) >> 1); }

static uint32_t tex_check[64 * 64], tex_alpha[32 * 32], clut8[256], clut4[16];
static uint8_t tex_t8[64 * 64], tex_t4[64 * 32];
static uint32_t hue(int i, int n) {   /* RGBA (R low), alpha 0x80 */
    float h = 6.0f * i / n; int k = (int)h; float f = h - k; uint32_t q = (uint32_t)(255 * (1 - f)), t = (uint32_t)(255 * f), r, g, b;
    switch (k % 6) { case 0: r = 255; g = t; b = 0; break; case 1: r = q; g = 255; b = 0; break; case 2: r = 0; g = 255; b = t; break;
                     case 3: r = 0; g = q; b = 255; break; case 4: r = t; g = 0; b = 255; break; default: r = 255; g = 0; b = q; }
    return r | g << 8 | b << 16 | 0x80u << 24;
}
static void gen_textures(void) {
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++)
        tex_check[y * 64 + x] = ((x / 8 + y / 8) & 1) ? 0x80FFFFFFu : 0x800060FFu;           /* white / orange */
    TT_UP(T_CHECK, 1, 0, 64, 64, tex_check, sizeof tex_check, 0, 0, 6, 6, -1);
#ifdef PVRTEST_PRESSURE
    for (int k = 0; k < 6; k++) TT_UP(T_EV(k), 1, 0, 64, 64, tex_check, sizeof tex_check, 0, 0, 6, 6, -1);   /* same image, 6 addresses */
#endif
    for (int i = 0; i < 256; i++) clut8[csm1(i)] = hue(i, 256);
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) tex_t8[y * 64 + x] = (uint8_t)((x * 4 + y) & 255);
    TT_UP(T_T8, 1, 0x13, 64, 64, tex_t8, sizeof tex_t8, 0, 0x13, 6, 6, 1);   /* view baked with the next upload (CLUT) */
    TT_UP(C_T8, 1, 0, 16, 16, clut8, sizeof clut8, 1, 0, 0, 0, -1);
#ifdef PVRTEST_PALS
    for (int k = 0; k < 4; k++) TT_UP(C_X(k), 1, 0, 16, 16, clut8, sizeof clut8, 1, 0, 0, 0, -1);   /* same CLUT at 4 more addresses */
#endif
    for (int i = 0; i < 16; i++) clut4[i] = hue(i, 16);
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x += 2) {
        int a = ((x / 16) + 4 * (y / 16)) & 15, b = ((x + 1) / 16 + 4 * (y / 16)) & 15;
        tex_t4[(y * 64 + x) / 2] = (uint8_t)(a | b << 4);
    }
    TT_UP(T_T4, 1, 0x14, 64, 64, tex_t4, sizeof tex_t4, 0, 0x14, 6, 6, -1);
    TT_UP(C_T4, 1, 0, 8, 2, clut4, sizeof clut4, 1, 0, 0, 0, -1);
    for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x++) {
        int dx = x - 16, dy = y - 16, in = dx * dx + dy * dy < 14 * 14;
        tex_alpha[y * 32 + x] = in ? 0x8000FF00u : 0x00FF00FFu;                     /* green disc, magenta outside (alpha 0) */
    }
    TT_UP(T_ALPHA, 1, 0, 32, 32, tex_alpha, sizeof tex_alpha, 0, 0, 5, 5, -1);
#ifdef HAVE_SVR
    for (int i = 0; i < SVR_COUNT && i < 2; i++) {
        const svr_tex_t *s = &svr_tex[i];
        uint32_t tbp = i ? T_SVR1 : T_SVR0, cbp = i ? C_SVR1 : C_SVR0, bytes = s->w * s->h * s->bits / 8;
        uint32_t cw = s->w / 2, ch = bytes / 4 / cw;                                /* swizzled index data as CT32 */
        int tw = 0, th = 0; while ((1 << tw) < s->w) tw++; while ((1 << th) < s->h) th++;
        TT_UP(tbp, cw / 64 ? cw / 64 : 1, 0, cw, ch, s->idx, bytes, 0, s->bits == 8 ? 0x13 : 0x14, tw, th, s->bits == 8 ? 1 : -1);
        if (s->bits == 8) TT_UP(cbp, 1, 0, 16, 16, s->pal, 1024, 1, 0, 0, 0, -1); else TT_UP(cbp, 1, 0, 8, 2, s->pal, 64, 1, 0, 0, 0, -1);
    }
#endif
}

