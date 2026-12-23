/* Native, exact replacements of hot CSD (UI scene) functions (ld --wrap, Makefile GAME_WRAPS; same contract as
 * src/platform/dc_gamefast.c: each returns what the translated original returns and writes the same memory, callees
 * get the arguments the translation passes). Host test tests/asm_c/test_csdfast.sh against bin2asm + mips2c of the
 * originals. Plain C, no KOS headers.
 *
 * func_0028A0A0 (node, anim, mask, tbl, t0; f12 t, f13 dt): per-node evaluation of the 15 animation channels (asm v02
 *   fallback; called from the cast walk gf_csd_cast). Channel k (bit b = 1 << k) of the float array node+0x28:
 *   node+0x74 & b -> the override value (node+0x78)[k], done bit (node+0x7C) |= b, and with a mask whose word has b the
 *   track index s3 advances; else with mask & b and not done: func_0028B220 (out, tracks + 12 s3, tbl ? (*tbl)[s3] : 0,
 *   k, &flag = 1, &{t0, anim}, t2, t3, t, dt, f14-f19) -> value, done unless the flag came back 0, s3 + 1; else not
 *   done: id anim+0x2C == func_00288DA0 () ? (anim+0x30)[k] : func_00288E60 (out, k, id, anim+0x30), then
 *   func_0028B990 (out, k, &{t0, anim}, anim+0x60; value, anim+0x68 (k 1) / +0x6C), done. The loop stops once every
 *   channel left is done; then bits 1-5 all done -> 0x200000, bits 0-14 all done -> 0x80000. The callees get pointers
 *   into a frame laid out as the original's sp+0xBC..0xDF ({tbl, t0, anim} at +0xBC: 0028B990 / 0028BCA0 read
 *   {t0, anim} through the pointer). v0: the last callee's (0 if none ran).
 * func_0028C620 (node, attr): texture-list state of a node (asm fallback): func_0028C810 () (the texlist, gamecode's
 *   wrap) gets the 3 words attr+0x58 (func_0028CD70: each change stored, dirty word +8 = 1), with attr+0x94 the
 *   fields +0x20 = node+0x38 bits 12-13 (func_0028C990) and +0x18 / +0x1C = bits 16-17 / 18-19 (func_0028C950),
 *   +0x24 = node+0x38 byte 0 == 1 ? 0 : == 0 ? 1 : unchanged (func_0028C9C0), +0x28 = bits 8-9 in {1, 3} ? 0 : 1
 *   (func_0028C9F0); each setter stores and sets the dirty word only on a change (0028C950: both words). The texlist is
 *   fetched again before each setter, as the original. v0: the last texlist (the setters keep v0, argmask 'k').
 * func_002896A0 (node, anim, tracks, tbl, id, parent; f12 t): scene frame update (asm m08, called from 00287070). t
 *   clamped at 0, dt = t - node+0xC; dirty bits: 2 = id / track set changed (+0x3C / +0x40), 1 = same and dt 0 and
 *   +0x38 clear; then the 4 global pairs (0x8813C0, 0x8813E0, 0x871410 (gp-0x6B60), 0x8813D0 * 0x8813C0: inlined
 *   0028F690 / 0028F6B0 / 0028F7D0+7E0 / 0028F6D0) against node+0x18 / 0x20 / 0x30 / 0x28: a change stores both
 *   words, bits |= 8 | 2, bit 1 cleared; 4 = parent changed or parent+0x7C & 0x8000; 2 = dt * node+0x10 < 0. Stores
 *   +0xC, +0x3C, +0x40, +0x10 (dt != 0), +0x14, clears +0x38; runs the tracks (func_00289B00 per anim+0x24 entry,
 *   inside func_0028D560 / 0028D5D0 with parent+0x7C saved and restored) when bit 4, or bit 2 without bit 1, or +0x8
 *   clear; +0x8 = 1, cleared by any track whose +0x8 comes back 0. v0 as the translation (getters keep v0).
 *   Not the original (hw-game): a parent that is a cast of another scene keeps its dirty bits forever in the original
 *   (a finished cast is skipped with the bits of its last draw), so a scene under it is redrawn on every pass; gf_csd_cast
 *   no longer sets bits for a redraw that changes nothing, so that case and a new parent are asked for here: +0x84 of
 *   the parent (a cast's back pointer to its entry; the scene's own pattern node, 00280F70, has none) -> bit 4 and 0x78000.
 * func_00287DA0 (scene, u32) hide word +0x28, func_00287E30 (scene; f12, f13) position +0x2C / +0x30, func_00287EE0
 *   (scene; f12, f13) scale +0x38 / +0x3C, func_00287F60 (scene, u32 *) colour +0x44: setters of the scene's pattern node
 *   (CsdmScene_GetOrCreateMotionPattern: scene+0xAC, made on first use) that clear the channel's done bit and 0x80000 in
 *   +0x7C, on which 00280F70 recomputes the node and marks it dirty: every cast of the scene is drawn again. The HUD sets
 *   its alpha every update. Here an equal value is no change (the done bit stays as it is), so the scene
 *   stays as drawn.
 * b105 DR PROF (windows 10-12, self): 0028A0A0 0.19 ms/frame, 002896A0 0.16, 0028C620 0.09. */
#include <stdint.h>
#include <string.h>

#define CS_R32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define CS_R8(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define CS_F32(a) (*(volatile float *)(uintptr_t)(a))
#define CS_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define CS_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19

uint32_t func_0028B220(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                       float, float, float, float, float, float, float, float);
uint32_t func_00288DA0(void);
uint32_t func_00288E60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0028B990(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float);
uint32_t func_0028C810(void);
uint32_t func_00289B00(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                       float, float, float, float, float, float, float, float);
uint32_t func_0028D560(uint32_t);
uint32_t func_0028D5D0(void);
uint32_t __real_func_0028A0A0(CS_ARGS);

/* frames for the pointers the callees get (static: the translated callees take u32 addresses), one per nesting level */
#define CS_DEPTH 8
enum { F_BC, F_C0, F_C4, F_C8, F_CC, F_D0, F_D4, F_D8, F_DC, F_N };
static uint32_t cs_fr[CS_DEPTH][F_N] __attribute__((aligned(16)));
static unsigned cs_dep;
#define CS_FA(k) ((uint32_t)(uintptr_t)&F[k])

uint32_t __wrap_func_0028A0A0(CS_ARGS) {
    if (cs_dep >= CS_DEPTH) return __real_func_0028A0A0(CS_PASS);
    uint32_t *F = cs_fr[cs_dep++];
    const uint32_t s5 = a0, s4 = a1, s6 = a2, s1 = a0 + 0x28;
    uint32_t v0 = 0, s3 = 0, s7 = 0x7FFF, s2 = 0, ct0 = t0, ct1 = t1, v1;
    F[F_BC] = a3; F[F_C0] = t0; F[F_C4] = s4;
    for (;;) {
        v1 = CS_R32(s5 + 0x74);
        const uint32_t s0 = 1u << s2, ks = s1 + (s2 << 2);
        if (v1 & s0) {
            CS_R32(ks) = CS_R32(CS_R32(s5 + 0x78) + (s2 << 2));
            CS_R32(s5 + 0x7C) = CS_R32(s5 + 0x7C) | s0;
            if (s6) {
                if (!(CS_R32(s6) & s0)) { v1 = CS_R32(s5 + 0x7C); goto chk; }
                s3++;
            }
        } else if (s6 && (CS_R32(s6) & s0)) {
            if (CS_R32(s5 + 0x7C) & s0) s3++;
            else {
                F[F_DC] = 1;
                const uint32_t trk = CS_R32(s6 + 4) + s3 * 12u, tb = F[F_BC];
                const uint32_t ref = tb ? CS_R32(CS_R32(tb) + (s3 << 2)) : 0;
                ct0 = CS_FA(F_DC); ct1 = CS_FA(F_C0);
                v0 = func_0028B220(CS_FA(F_D8), trk, ref, s2, ct0, ct1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
                CS_R32(ks) = F[F_D8];
                if (!F[F_DC]) CS_R32(s5 + 0x7C) = CS_R32(s5 + 0x7C) | s0;
                s3++;
            }
        } else if (!(CS_R32(s5 + 0x7C) & s0)) {
            const uint32_t id = CS_R32(s4 + 0x2C);
            v0 = func_00288DA0();
            if (id == v0) CS_R32(ks) = CS_R32(CS_R32(s4 + 0x30) + (s2 << 2));
            else {
                v0 = func_00288E60(CS_FA(F_D4), s2, id, CS_R32(s4 + 0x30));
                CS_R32(ks) = F[F_D4];
            }
            const int k1 = s2 == 1;
            v0 = func_0028B990(CS_FA(k1 ? F_D0 : F_CC), s2, CS_FA(F_C0), s4 + 0x60, ct0, ct1, t2, t3,
                               CS_F32(ks), CS_F32(s4 + (k1 ? 0x68 : 0x6C)));
            CS_R32(ks) = F[k1 ? F_D0 : F_CC];
            CS_R32(s5 + 0x7C) = CS_R32(s5 + 0x7C) | s0;
        }
        v1 = CS_R32(s5 + 0x7C);
    chk:
        s7 &= ~s0;
        if (s7 == (v1 & 0x7FFF & s7)) break;
        if (++s2 >= 15) break;
    }
    const uint32_t w = CS_R32(s5 + 0x7C);
    if (!(w & 0x200000) && (w & 0x3E) == 0x3E) CS_R32(s5 + 0x7C) = w | 0x200000;
    const uint32_t w2 = CS_R32(s5 + 0x7C);
    if ((w2 & 0x7FFF) == 0x7FFF) CS_R32(s5 + 0x7C) = w2 | 0x80000;
    cs_dep--;
    return v0;
}

static inline void cs_set(uint32_t o, uint32_t off, uint32_t v) {   /* func_0028C990 / 0028C9C0 / 0028C9F0 */
    if (CS_R32(o + off) != v) { CS_R32(o + off) = v; CS_R32(o + 8) = 1; }
}
uint32_t __wrap_func_0028C620(CS_ARGS) {
    const uint32_t s0 = a0, s1 = a1;
    uint32_t o = func_0028C810();
    for (uint32_t i = 0; i < 3; i++) {   /* func_0028CD70 (o, attr + 0x58) */
        const uint32_t v = CS_R32(s1 + 0x58 + 4 * i);
        if (CS_R32(o + 0x34 + 4 * i) != v) { CS_R32(o + 0x34 + 4 * i) = v; CS_R32(o + 8) = 1; }
    }
    if (CS_R32(s1 + 0x94)) {
        o = func_0028C810();
        cs_set(o, 0x20, (CS_R32(s0 + 0x38) >> 12) & 3);
        o = func_0028C810();
        const uint32_t x = (CS_R32(s0 + 0x38) >> 16) & 3, y = (CS_R32(s0 + 0x38) >> 18) & 3;   /* func_0028C950 */
        if (CS_R32(o + 0x18) != x || CS_R32(o + 0x1C) != y) { CS_R32(o + 0x18) = x; CS_R32(o + 0x1C) = y; CS_R32(o + 8) = 1; }
    }
    const uint32_t m = CS_R8(s0 + 0x38);
    if (m == 1) cs_set(func_0028C810(), 0x24, 0);
    else if (m == 0) cs_set(func_0028C810(), 0x24, 1);
    const uint32_t b = (CS_R32(s0 + 0x38) >> 8) & 3;
    o = func_0028C810();
    cs_set(o, 0x28, b == 3 || b == 1 ? 0 : 1);
    return o;
}

/* one global pair against node words +off / +off+4 (bits copied, compared as floats) */
#define CS_PAIR(xb, yb, off, V0) { float x_, y_; memcpy(&x_, &(xb), 4); memcpy(&y_, &(yb), 4); \
    if (!(x_ == CS_F32(s5 + (off)) && y_ == CS_F32(s5 + (off) + 4))) { \
        CS_R32(s5 + (off)) = (xb); CS_R32(s5 + (off) + 4) = (yb); V0 = (s1 | 8) & ~1u; s1 = ((s1 | 8) & ~1u) | 2; } }
uint32_t __wrap_func_002896A0(CS_ARGS) {
    const uint32_t s5 = a0, s4 = a1, s3 = a2, fp = a3, s6 = t0, s2 = t1;
    float f21 = f12;
    if (f21 < 0.0f) f21 = 0.0f;
    const float f20 = f21 - CS_F32(s5 + 0xC);
    uint32_t s1 = 0, v0 = CS_R32(s5 + 0x3C), u;
    if (v0 != s3) s1 = 2;
    else if ((v0 = CS_R32(s5 + 0x40)) != s6) s1 = 2;
    else if (f20 == 0.0f && !(v0 = CS_R32(s5 + 0x38))) s1 = 1;
    CS_R32(s5 + 0x38) = 0;
    {   uint32_t xb = CS_R32(0x008813C0u), yb = CS_R32(0x008813C4u), t_;
        CS_PAIR(xb, yb, 0x18, v0)
        xb = CS_R32(0x008813E0u); yb = CS_R32(0x008813E4u);
        CS_PAIR(xb, yb, 0x20, v0)
        xb = CS_R32(0x00871410u); yb = CS_R32(0x00871414u);
        CS_PAIR(xb, yb, 0x30, v0)
        const float x = CS_F32(0x008813D0u) * CS_F32(0x008813C0u), y = CS_F32(0x008813D4u) * CS_F32(0x008813C4u);
        memcpy(&xb, &x, 4); memcpy(&yb, &y, 4);
        CS_PAIR(xb, yb, 0x28, t_)
        (void)t_;
    }
    /* parent link: a cast of another scene (+0x84 = its entry) or a new parent = everything below is redrawn */
    const uint32_t all = s2 && (CS_R32(s5 + 0x14) != s2 || CS_R32(s2 + 0x84)) ? 0x78000u : 0;
    if (CS_R32(s5 + 0x14) != s2 || all || (s2 && (CS_R32(s2 + 0x7C) & 0x8000))) s1 |= 4;
    if (f20 * CS_F32(s5 + 0x10) < 0.0f) s1 |= 2;
    memcpy(&u, &f21, 4); CS_R32(s5 + 0xC) = u;
    CS_R32(s5 + 0x3C) = s3;
    CS_R32(s5 + 0x40) = s6;
    if (!(f20 == 0.0f)) { memcpy(&u, &f20, 4); CS_R32(s5 + 0x10) = u; }
    CS_R32(s5 + 0x14) = s2;
    if (!(s1 & 4)) {
        if (s1 & 1) return v0;
        if (!(s1 & 2) && CS_R32(s5 + 8)) return v0;
    }
    uint32_t saved = 0;
    if (s2) { saved = CS_R32(s2 + 0x7C); v0 = func_0028D560(s2); if (all) CS_R32(s2 + 0x7C) = CS_R32(s2 + 0x7C) | all; }
    CS_R32(s5 + 8) = 1;
    for (int32_t s0 = 0; s0 < (int32_t)CS_R32(s4 + 0x24); s0++) {
        const uint32_t o16 = (uint32_t)s0 << 4;
        uint32_t x2 = 0, x3 = 0;
        if (s3) { x3 = fp ? CS_R32(CS_R32(fp + 4) + ((uint32_t)s0 << 2)) : 0; x2 = CS_R32(s3 + 4) + ((uint32_t)s0 << 3); }
        v0 = func_00289B00(CS_R32(s5 + 4) + o16, CS_R32(s4 + 0x28) + o16, x2, x3, s6, s2, s4, s1, f21, f20, f14, f15,
                           f16, f17, f18, f19);
        if (!CS_R32(CS_R32(s5 + 4) + o16 + 8)) CS_R32(s5 + 8) = 0;
    }
    if (s2) { CS_R32(s2 + 0x7C) = saved; func_0028D5D0(); v0 = saved; }
    return v0;
}

uint32_t CsdmScene_GetOrCreateMotionPattern(uint32_t);
static inline uint32_t cs_pattern(uint32_t scene) {
    const uint32_t r = CS_R32(scene + 0xAC);
    return r ? r : CsdmScene_GetOrCreateMotionPattern(scene);
}
static inline uint32_t cs_bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static inline uint32_t cs_put(uint32_t r, uint32_t off, uint32_t v, uint32_t off2, uint32_t v2, uint32_t bits) {
    const uint32_t n = CS_R32(r + 0xC);
    if (CS_R32(n + off) == v && CS_R32(n + off2) == v2) return r;
    CS_R32(n + off) = v; CS_R32(n + off2) = v2;
    CS_R32(n + 0x7C) = CS_R32(n + 0x7C) & ~(bits | 0x80000u);
    return r;
}
uint32_t __wrap_func_00287DA0(uint32_t a0, uint32_t a1) { return cs_put(cs_pattern(a0), 0x28, a1, 0x28, a1, 1u); }
uint32_t __wrap_func_00287F60(uint32_t a0, uint32_t a1) {
    const uint32_t r = cs_pattern(a0), v = CS_R32(a1);
    return cs_put(r, 0x44, v, 0x44, v, 0x80u);
}
uint32_t __wrap_func_00287EE0(uint32_t a0, float x, float y) {
    return cs_put(cs_pattern(a0), 0x38, cs_bits(x), 0x3C, cs_bits(y), 0x30u);
}
uint32_t __wrap_func_00287E30(uint32_t a0, float x, float y) {   /* func_0028F5D0: layout units, minus the origin */
    x = x * CS_F32(0x008813C8u); y = y * CS_F32(0x008813CCu);
    x = x - CS_F32(0x008813D0u); y = y - CS_F32(0x008813D4u);
    return cs_put(cs_pattern(a0), 0x2C, cs_bits(x), 0x30, cs_bits(y), 6u);
}
