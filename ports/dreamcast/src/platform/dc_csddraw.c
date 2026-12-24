/* Native, exact replacements of the CSD (HUD, menus, subtitles) cast draw below the walk 0028C0A0 (dc_gamefast.c), ld --wrap,
 * Makefile GAME_WRAPS: the same packets, texlist and drawing state as the translated originals with their call trees.  Host
 * test tests/asm_c/test_csddraw.sh.  Plain C, no KOS headers.
 *
 * Texlist o (func_0028C810): +4 begun, +8 changed, +0xC texture list pointer, +0x14 texture, +0x18 / +0x1C clamp, +0x20 filter
 *   (unused by the draw), +0x24 blend, +0x28 page, +0x2C textured, +0x30 the open batch's +0x2C, +0x34 three option words, +0x40
 *   the open batch's three.  R = [0x873144], the draw object: +0x14 blend 0027FEE0, +0x18 begin textured 004F6E30, +0x1C quad
 *   0027FF00, +0x20 end 004F6F00.
 * func_0028C2D0 (scene, cast, list, node), func_0028C400 (scene, cast, list, c, node): the node's options and texture into the
 *   texlist (0028C8E0, 0028C620, 0028CC00), 0028CA20, then one quad (node+0x90, 20 B a point) or node+0x88 of them with a
 *   texture each (node+0x94: index, < 0 none).
 * func_0028CA20 (o): nothing unless changed; ends the open batch, sets clamp, texture, blend, begins the next.
 * func_00525760 (mode, page): the batch's A+D packet {(0x42 blend FIX), mode 2: CLAMP 0x3B TEXA, 0x14 TEX1, 0x06 TEX0, 0x08 CLAMP,
 *   0x1B PRMODE, 0x47 TEST, 0x4E ZBUF}.  The original builds it at 0x89CC80 (scratch, always rewritten before use) and copies
 *   it; here it goes into the packet buffer directly.
 * The quad is func_00525A30 (1, points, 4, [0x8713FC]) with its depth kept while its inputs stay, and with the 4th word of
 * the ST quadword (never written there, ignored by the GS) as 0, so that whole lines are written.
 * Anything else (no texture, another draw object, options bit 0, the texture callback 0x873D48) goes to the original. */
#include <stdint.h>
#include <string.h>

#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define WF(a) (*(volatile float *)(uintptr_t)(a))
#define IS(word, fn, ps2) ((word) == (uint32_t)(uintptr_t)(fn) || (word) == (ps2))   /* linked address (make_psdata.py --fnptr) */
#define CUR 0x00873DD0u   /* write cursor of the open batch */
#define TAG 0x00873DD4u   /* its last GIF tag, 0 none */
#define CTX 0x00873F48u

uint32_t func_0028C810(void);
uint32_t func_0028C8E0(uint32_t, uint32_t, uint32_t);
uint32_t func_0028CA20(uint32_t);
uint32_t func_0027FF00(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0027FEE0(uint32_t, uint32_t);
uint32_t func_004F6E30(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                       float, float, float, float, float, float, float, float);
uint32_t func_004F6F00(uint32_t, uint32_t);
uint32_t func_000D2130(uint32_t, uint32_t);
uint32_t func_000D1C90(void);
uint32_t func_002802C0(uint32_t, uint32_t, uint32_t);
uint32_t func_00525660(uint32_t);
uint32_t func_00525A30(uint32_t, uint32_t, uint32_t, float);
uint32_t func_005371A0(uint32_t);
uint32_t func_00537B60(uint32_t, uint32_t);
uint32_t __real_func_0028C2D0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __real_func_0028C400(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __real_func_0028CA20(uint32_t);
uint32_t __real_func_00525760(uint32_t, uint32_t);

/* the whole cache lines of [d, d + n) are written next: taken without reading them from memory */
static inline void cd_lines(uint32_t d, uint32_t n) {
#ifdef __sh__
    register uint32_t r0 __asm__("r0") = 0;
    for (uint32_t a = (d + 31) & ~31u; a + 32 <= d + n; a += 32) __asm__ __volatile__("movca.l r0,@%0" : : "r"(a), "z"(r0) : "memory");
#else
    (void)d; (void)n;
#endif
}
static inline uint32_t cd_bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static inline uint32_t cd_cvt(float f) {   /* cvt.w.s with the 2^31 split, as the translation */
    const float c = 2147483648.0f;
    if (c <= f) { const float d = f - c; return (uint32_t)(int32_t)d | 0x80000000u; }
    return (uint32_t)(int32_t)f;
}
static inline float cd_rcp(float b) {      /* EE 1 / b: +-Fmax for a zero / denormal divisor, saturated */
    const uint32_t ub = cd_bits(b); float q; uint32_t u;
    if (!(ub & 0x7F800000u)) { u = (ub & 0x80000000u) | 0x7F7FFFFFu; memcpy(&q, &u, 4); return q; }
    q = 1.0f / b; u = cd_bits(q);
    if ((u & 0x7F800000u) == 0x7F800000u) { u = (u & 0x80000000u) | 0x7F7FFFFFu; memcpy(&q, &u, 4); }
    return q;
}
static __attribute__((noinline)) uint32_t cd_depth(void) {
    static uint32_t kz, k6, k2, kd, z, on;
    const uint32_t bz = W(0x008713FCu), b6 = W(0x008A4348u), b2 = W(0x008A4338u), bd = W(0x00873CD0u);   /* camera block words 6, 2 */
    if (on && !((bz ^ kz) | (b6 ^ k6) | (b2 ^ k2) | (bd ^ kd))) return z;
    float f, c6, c2;
    memcpy(&f, &bz, 4); memcpy(&c6, &b6, 4); memcpy(&c2, &b2, 4);
    if (f < 0.0f) {
        if (!bd) f = cd_rcp(f);
        const float g = -f, acc = 0.0f + c6;
        z = cd_cvt(acc + g * c2) << 4;
    } else z = (cd_cvt(255.0f * f) + 0x00FFFF00u) << 4;
    kz = bz; k6 = b6; k2 = b2; kd = bd; on = 1;
    return z;
}
static __attribute__((noinline)) void cd_quad(uint32_t p) {
    if (W(0x00873DB0u) == 1) { func_00525A30(1, p, 4, WF(0x008713FCu)); return; }
    const uint32_t z = cd_depth(), tg = W(CUR);
    const float ox = 0.0f + WF(0x0089C7B0u), sx = WF(0x0089C7B4u), oy = 0.0f + WF(0x0089C7B8u), sy = WF(0x0089C7BCu);
    uint32_t last = 0, c0 = 0, c1 = 0, c2 = 0, c3 = 0, t = tg + 16;
    cd_lines(tg, 208);
    W(TAG) = tg;
    W(tg) = 4; W(tg + 4) = 0x30004000u | (W(0x00873DB8u) | 4) << 15; W(tg + 8) = 0x412; W(tg + 12) = 0;
    for (int i = 4; i; i--, p += 20, t += 48) {
        const uint32_t c = W(p + 8), s = W(p + 12), v = W(p + 16);
        if (c != last) {
            last = c;
            c0 = ((c >> 24) + 1) >> 1; c1 = ((c >> 16 & 0xFF) + 1) >> 1; c2 = ((c >> 8 & 0xFF) + 1) >> 1; c3 = ((c & 0xFF) + 1) >> 1;
        }
        const uint32_t x = cd_cvt(ox + WF(p) * sx), y = cd_cvt(oy + WF(p + 4) * sy);
        W(t) = s; W(t + 4) = v; W(t + 8) = 0x3F800000u; W(t + 12) = 0;
        W(t + 16) = c0; W(t + 20) = c1; W(t + 24) = c2; W(t + 28) = c3;
        W(t + 32) = x; W(t + 36) = y; W(t + 40) = z; W(t + 44) = 0;
    }
    W(CUR) = t;
}

static inline void cd_set(uint32_t o, uint32_t off, uint32_t v) { if (W(o + off) != v) { W(o + off) = v; W(o + 8) = 1; } }
static inline void cd_options(uint32_t o, uint32_t cast, uint32_t node) {   /* func_0028C620, node+0x94 set */
    cd_set(o, 0x34, W(node + 0x58)); cd_set(o, 0x38, W(node + 0x5C)); cd_set(o, 0x3C, W(node + 0x60));
    const uint32_t f = W(cast + 0x38), b = f >> 8 & 3, x = f >> 16 & 3, y = f >> 18 & 3, m = f & 0xFF;
    cd_set(o, 0x20, f >> 12 & 3);
    if (W(o + 0x18) != x || W(o + 0x1C) != y) { W(o + 0x18) = x; W(o + 0x1C) = y; W(o + 8) = 1; }
    if (m <= 1) cd_set(o, 0x24, m ^ 1);
    cd_set(o, 0x28, !(b & 1));
}
static inline void cd_texture(uint32_t o, uint32_t list, uint32_t i) {   /* func_0028C8E0, the pointers' compare 002864E0 in place */
    const uint32_t a = W(o + 0x10), b = W(list + 4);
    if (W(o + 0x14) != i || !(a && b ? W(a) == W(b) : a == b)) func_0028C8E0(o, list, i);
}
static inline int cd_ours(void) {
    const uint32_t r = W(0x00873144u);
    return r && IS(W(W(r) + 0x1C), func_0027FF00, 0x0027FF00u);
}

uint32_t __wrap_func_0028C2D0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t p = W(a3 + 0x94);
    if (!p || !cd_ours()) return __real_func_0028C2D0(a0, a1, a2, a3);
    const uint32_t o = func_0028C810();
    cd_texture(o, a2, W(p));
    cd_options(o, a1, a3);
    cd_set(o, 0x2C, 1);
    if (W(o + 8)) func_0028CA20(o);
    cd_quad(W(a3 + 0x90));
    return 0;
}
uint32_t __wrap_func_0028C400(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0) {
    const uint32_t p = W(t0 + 0x94);
    if (!p) return __real_func_0028C400(a0, a1, a2, a3, t0);
    const int32_t n = (int32_t)W(t0 + 0x88);
    int32_t neg = cd_ours() ? 0 : -1;
    for (int32_t i = 0; i < n; i++) neg |= (int32_t)W(p + 4 * i);
    if (neg < 0) return __real_func_0028C400(a0, a1, a2, a3, t0);
    const uint32_t o = func_0028C810();
    cd_options(o, a1, t0);
    for (int32_t i = 0; i < n; i++) {
        cd_set(o, 0x2C, 1);
        cd_texture(o, a2, W(p + 4 * i));
        if (W(o + 8)) func_0028CA20(o);
        cd_quad(W(t0 + 0x90) + 80 * i);
    }
    return 0;
}

static inline uint32_t cd_ad(uint32_t d, uint32_t reg, uint32_t lo, uint32_t hi) { W(d) = lo; W(d + 4) = hi; W(d + 8) = reg; W(d + 12) = 0; return d + 16; }
uint32_t __wrap_func_00525760(uint32_t a0, uint32_t a1) {
    if (a0 == 2 && W(0x00873D48u) && W(0x00873D90u)) return __real_func_00525760(a0, a1);
    const uint32_t blend = a1 == 1, n = (a0 == 2 ? 7 : 3) + blend, dc4 = blend ? 0x40 : 0;
    const uint32_t d = func_005371A0(0), hd = d;
    uint32_t q = d + 16;
    cd_lines(d, 16 * n + 16);
    W(0x00873DC4u) = dc4;
    W(hd) = n | 0x8000u; W(hd + 4) = 0x10000000u; W(hd + 8) = 0xE; W(hd + 12) = 0;
    if (blend) q = cd_ad(q, 0x42, W(0x008728A8u), W(0x008728ACu));
    uint32_t pm = dc4 | 8;
    if (a0 == 2) {
        const uint32_t e = W(W(0x00873D88u) + 4) + W(0x00873D8Cu) * 0x50;
        uint32_t t0 = W(e + 0x10), t1 = W(e + 0x14);
        if (!(W(e + 0x4C) & 0x1000)) { t0 |= 1; t1 &= ~0xFFFu; }
        q = cd_ad(q, 0x3B, 0, 0x80);
        q = cd_ad(q, 0x14, t0, t1);
        q = cd_ad(q, 0x06, W(e + 0x18), (W(e + 0x1C) & ~0x18u) | (W(0x00873D94u) ? 8 : 0));
        q = cd_ad(q, 0x08, W(0x00873DA8u), W(0x00873DACu));
        pm = dc4 | 0x18;
    }
    W(0x00873DB8u) = pm; W(0x00873DBCu) = 0;
    q = cd_ad(q, 0x1B, pm, 0);
    q = cd_ad(q, 0x47, W(0x00768CA8u), W(0x00768CACu));
    const uint32_t zb = 0x00768C80u + 8 * (W(0x00768C84u) + 1);
    q = cd_ad(q, 0x4E, W(zb), W(zb + 4));
    W(0x00873E04u) = n; W(0x00873E00u) = 0x0089CC80u;
    func_00537B60(W(CTX), q);
    W(0x00873DB0u) = a0;
    const uint32_t v0 = func_005371A0(0);
    W(CUR) = v0; W(TAG) = 0;
    return v0;
}

uint32_t __wrap_func_0028CA20(uint32_t o) {
    if (!W(o + 8)) return __real_func_0028CA20(o);
    const uint32_t r = W(0x00873144u), rv = r ? W(r) : 0, h = W(o + 0x10), x = h ? W(h) : 0, xv = x ? W(x) : 0;
    if (!rv || !xv || !W(o + 0x2C) || (W(o + 4) && !W(o + 0x30)) || ((W(o + 0x34) | W(o + 0x40)) & 1)
        || !IS(W(rv + 0x14), func_0027FEE0, 0x0027FEE0u) || !IS(W(rv + 0x18), func_004F6E30, 0x004F6E30u) || !IS(W(rv + 0x20), func_004F6F00, 0x004F6F00u)
        || !IS(W(xv + 0x18), func_000D2130, 0x000D2130u) || !IS(W(xv + 0x1C), func_000D1C90, 0x000D1C90u) || !IS(W(xv + 0x20), func_002802C0, 0x002802C0u))
        return __real_func_0028CA20(o);
    if (W(o + 4)) {   /* the end 004F6F00: 00525EC0 */
        const uint32_t tg = W(TAG);
        if (tg) W(tg) = W(tg) | 0x8000u;
        func_00537B60(W(CTX), W(CUR));
    }
    func_000D2130(x, W(o + 0x14));
    const uint32_t cx = W(o + 0x18), cy = W(o + 0x1C);   /* 002802C0: 00525710 (0, 0, cx, cy) */
    W(0x00873DA0u) = 0; W(0x00873D94u) = 0; W(0x00873D98u) = cx; W(0x00873D9Cu) = cy;
    W(0x00873DA8u) = (cx == 1) | (uint32_t)(cy == 1) << 2; W(0x00873DACu) = 0;
    func_00525660(W(o + 0x24));
    __wrap_func_00525760(2, W(o + 0x28));
    W(o + 0x40) = W(o + 0x34); W(o + 0x44) = W(o + 0x38); W(o + 0x48) = W(o + 0x3C);
    W(o + 0x30) = W(o + 0x2C); W(o + 4) = 1; W(o + 8) = 0;
    return 0;
}
