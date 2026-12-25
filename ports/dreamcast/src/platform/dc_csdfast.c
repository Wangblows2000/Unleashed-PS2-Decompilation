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
 *   func_0028B990 (out, k, &{t0, anim}, anim+0x60; value, anim+0x68 (k 1) / +0x6C), done; it changes the value only of k 1 / 2 of a
 *   text or picture cast (anim+0 >= 2): not called for the others (hw-opb2). The loop stops once every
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
    const uint32_t n = a0, an = a1, ov = CS_R32(n + 0x74), mask = a2 ? CS_R32(a2) : 0;
    uint32_t done = CS_R32(n + 0x7C), left = ~done & 0x7FFF, v0 = 0, trk = a2 && mask ? CS_R32(a2 + 4) : 0, ti = 0, ks = n + 0x28;
    uint32_t src = 0, own = 0, ct0 = t0, ct1 = t1;   /* src: the cast's own values, read once */
    F[F_BC] = a3; F[F_C0] = t0; F[F_C4] = an;
    for (uint32_t k = 0, b = 1;; k++, b <<= 1, ks += 4) {   /* ends with the last channel that is not done; channel 0 is always looked at */
        if (ov & b) {
            CS_R32(ks) = CS_R32(CS_R32(n + 0x78) + (k << 2));
            done |= b;
        } else if (!(done & b)) {
            if (mask & b) {
                const uint32_t ref = a3 ? CS_R32(CS_R32(a3) + (ti << 2)) : 0;
                F[F_DC] = 1; ct0 = CS_FA(F_DC); ct1 = CS_FA(F_C0);
                v0 = func_0028B220(CS_FA(F_D8), trk, ref, k, ct0, ct1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
                CS_R32(ks) = F[F_D8];
                if (!F[F_DC]) done |= b;
            } else {
                if (!src) {
                    const uint32_t id = CS_R32(an + 0x2C);
                    own = v0 = func_00288DA0();
                    if (id == v0) src = CS_R32(an + 0x30);
                    else { v0 = func_00288E60(CS_FA(F_D4), k, id, CS_R32(an + 0x30)); CS_R32(ks) = F[F_D4]; }
                }
                if (src) { v0 = own; CS_R32(ks) = CS_R32(src + (k << 2)); }
                if ((b & 6) && (int32_t)CS_R32(an) >= 2) {   /* else 0028B990 gives the value back as it is, v0 untouched */
                    v0 = func_0028B990(CS_FA(F_CC), k, CS_FA(F_C0), an + 0x60, ct0, ct1, t2, t3, CS_F32(ks), CS_F32(an + 0x64 + (k << 2)));
                    CS_R32(ks) = F[F_CC];
                }
                done |= b;
            }
        }
        if (mask & b) { ti++; trk += 12; }
        left &= ~b;
        if (!left) break;
    }
    if (!(done & 0x200000) && (done & 0x3E) == 0x3E) done |= 0x200000;
    if ((done & 0x7FFF) == 0x7FFF) done |= 0x80000;
    CS_R32(n + 0x7C) = done;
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

/* func_00280F70 (pattern object): a scene's own node before its casts, ~60 calls an update, nearly always finished (+0x7C bit
 * 0x80000) under the same screen scales as last time (node+0x8C -> the six floats it was made with: the pairs 0x8813C0, 0x8813E0
 * and 0x8813D0 * 0x8813C0): then only the redraw bits are cleared. Everything else: the original. */
uint32_t __real_func_00280F70(uint32_t);
uint32_t __wrap_func_00280F70(uint32_t a0) {
    const uint32_t n = CS_R32(a0 + 0xC), k = CS_R32(n + 0x8C), w = CS_R32(n + 0x7C) & 0xFFF87FFFu;
    if (!k || !(w & 0x80000)) return __real_func_00280F70(a0);
    const float x = CS_F32(0x008813C0u), y = CS_F32(0x008813C4u);
    if (!(CS_F32(k) == x && CS_F32(k + 4) == y && CS_F32(k + 8) == CS_F32(0x008813E0u) && CS_F32(k + 12) == CS_F32(0x008813E4u)
          && CS_F32(k + 16) == CS_F32(0x008813D0u) * x && CS_F32(k + 20) == CS_F32(0x008813D4u) * y)) return __real_func_00280F70(a0);
    CS_R32(n + 0x7C) = w;
    return 0;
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

/* func_0028A380 (node, anim, parent, ctx): draw one cast (decomp src/gameplay/s12j_func_0028A380.cpp), called by the cast walk
 * gf_csd_cast for every marked cast. Bits of node+0x7C: 0x10000 place: the node's 2 x 3 matrix {a, b, tx, c, d, ty} (+0),
 * its scale chain (+0x18) and rotation chain (+0x1C) from those of the node below it on the node stack (0028D690 /
 * 0028DA40 / 0028D8F0 / 0028D7C0 by layout bits 0x300, inheritance bits 2 and 0xC00), turned by +0x34 degrees (0028DB90)
 * and scaled by +0x38 / +0x3C (0028DD60), then every vertex +0x8C through it into +0x90 (0028AA10, unit scale 0028BCD0); 0x20000
 * the hide word +0x20; 0x40000 the colour +0x24 (byte product with the parent's / 255) and the vertex tint 0028A8B0.
 * ~25 calls a cast in the original, the matrix words read and written back at each. Here the three matrices stay in
 * registers and are written once: float operations and their order as the translation's (madd = product, then sum),
 * divisions as its dc_ee_divf. As the original, 0028AA10 leaves the source y divided and multiplied by the aspect.
 * The translated function does it when the node is not the stack's top, sits on itself, or lacks a chain matrix. */
#define CSD_S 0x00873168u   /* node below the top of the CSD node stack (vector at 0x873164, dc_gamefast.c gf_csd_push) */
#define CSD_D 0x0087316Cu   /* top */
uint32_t __real_func_0028A380(uint32_t, uint32_t, uint32_t, uint32_t);
void func_0028A8B0(uint32_t);
float func_0067AFC8(float), func_0067B2A0(float);   /* cosf, sinf of the game's libm */
static inline float cs_flt(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static inline float cs_div(float a, float b) {   /* mips2c dc_ee_divf */
    const uint32_t ub = cs_bits(b);
    if (!(ub & 0x7F800000u)) return cs_flt(((cs_bits(a) ^ ub) & 0x80000000u) | 0x7F7FFFFFu);
    const float q = a / b;
    const uint32_t u = cs_bits(q);
    return (u & 0x7F800000u) == 0x7F800000u ? cs_flt((u & 0x80000000u) | 0x7F7FFFFFu) : q;
}
/* func_0028BCD0 for kinds >= 2 (others: 1): how much the drawn size differs from the cast's own (text and picture casts with a set size) */
static __attribute__((noinline)) void cs_unit(uint32_t an, uint32_t ctx, float *sx, float *sy) {
    const int32_t kind = (int32_t)CS_R32(an);
    const float w = __builtin_fabsf(CS_F32(an + 0x1C) - CS_F32(an + 0xC)), h = __builtin_fabsf(CS_F32(an + 0x18) - CS_F32(an + 0x10));
    const float gx = CS_F32(0x00871410u), gy = CS_F32(0x00871414u);
    const int32_t iw = (int32_t)CS_R32(an + 0x50), ih = (int32_t)CS_R32(an + 0x54);
    if (!(CS_R32(an + 0x58) & 4)) {
        *sx = cs_div(cs_div((float)iw, gx), w);
        *sy = cs_div(cs_div((float)ih, gy), h);
        return;
    }
    switch (CS_R32(an + (kind < 3 ? 0x5C : 0x70))) {
    case 0: {
        const float r = __builtin_sqrtf(__builtin_fabsf(cs_div(gx * gy, cs_div((float)(int32_t)((uint32_t)iw * (uint32_t)ih), w * h))));
        *sx = cs_div(r, cs_div(gx, cs_div((float)iw, w)));
        *sy = cs_div(r, cs_div(gy, cs_div((float)ih, h)));
        break;
    }
    case 1: *sy = cs_div(cs_div(gx, CS_F32(ctx + 0x40)), gy); break;
    case 2: *sx = cs_div(CS_F32(ctx + 0x40) * gy, gx); break;
    }
}
typedef struct { float a, b, tx, c, d, ty; } __attribute__((may_alias)) cs_m23;
#define CS_M(p) ((cs_m23 *)(uintptr_t)(p))
static __attribute__((noinline)) void cs_place(uint32_t n, uint32_t an, uint32_t ctx, uint32_t s) {
    const uint32_t fl = CS_R32(an + 0x34);
    cs_m23 *const nm = CS_M(n), *const na = CS_M(CS_R32(n + 0x18)), *const nb = CS_M(CS_R32(n + 0x1C));
    const cs_m23 *const sm = CS_M(s), *const sa = CS_M(CS_R32(s + 0x18)), *const sb = CS_M(CS_R32(s + 0x1C));
    const float asp = (int32_t)CS_R32(ctx) > 0 ? CS_F32(ctx + 0x40) : CS_F32(0x00870058u), unit = CS_F32(0x008813F8u);
    const float x = CS_F32(n + 0x2C) * CS_F32(0x008813C0u), y = CS_F32(n + 0x30) * CS_F32(0x008813C4u) * cs_div(unit, asp);
    float tx = x, ty = y;
    switch (fl & 0x300) {
    case 0x300: tx = sm->tx + (sm->b * y + sm->a * x); ty = sm->ty + (sm->d * y + sm->c * x);
                nb->tx = sb->tx; nb->ty = sb->ty; na->tx = sa->tx; na->ty = sa->ty; break;
    case 0x200: ty = (0.0f + sm->ty) + sm->d * y; break;
    case 0x100: tx = (0.0f + sm->tx) + sm->a * x; break;
    }
    nm->tx = tx; nm->ty = ty;
    float ma, mb, mc, md, aa = sa->a, ab = sa->b, ac = sa->c, ad = sa->d, ba = sb->a, bb = sb->b, bc = sb->c, bd = sb->d, kx = 1.0f, ky = 1.0f;
    const int own = !(fl & 2);   /* no rotation from below */
    int rescale = 0;
    if (own) { ma = aa; mb = ab; mc = ac; md = ad; ba = bd = 1.0f; bb = bc = 0.0f; }
    else { ma = sm->a; mb = sm->b; mc = sm->c; md = sm->d; }
    switch (fl & 0xC00) {
    case 0x400:
        if (own) { mb = mc = ab = ac = 0.0f; md = ad = 1.0f; }
        else { ma = ba; mb = bb; mc = bc; md = bd; ad = 1.0f; kx = aa; rescale = 1; }
        break;
    case 0x800:
        if (own) { mb = mc = ab = ac = 0.0f; ma = aa = 1.0f; }
        else { ma = ba; mb = bb; mc = bc; md = bd; aa = 1.0f; ky = ad; rescale = 1; }
        break;
    case 0:
        if (own) { ma = md = 1.0f; mb = mc = 0.0f; } else { ma = ba; mb = bb; mc = bc; md = bd; }
        aa = ad = 1.0f; ab = ac = 0.0f;
        break;
    }
    CS_R32(CSD_S) = n;   /* func_0028D670 */
    const float rot = CS_F32(0x00870060u) * CS_F32(n + 0x34);
    const float co = func_0067AFC8(rot), si = func_0067B2A0(rot), ns = -1.0f * si;
    float t = mb;
    mb = t * co + ma * si; ma = t * ns + ma * co;
    t = md;
    md = t * co + mc * si; mc = t * ns + mc * co;
    t = bb;
    bb = (0.0f + t * co) + ba * si; ba = (0.0f + t * ns) + ba * co;
    t = bd;
    bd = (0.0f + t * co) + bc * si; bc = (0.0f + t * ns) + bc * co;
    nb->a = ba; nb->b = bb; nb->c = bc; nb->d = bd;
    const float sx = CS_F32(n + 0x38), sy = CS_F32(n + 0x3C);
    ma *= sx; mb *= sy; mc *= sx; md *= sy;
    aa *= sx; ab *= sy; ac *= sx; ad *= sy;
    if (rescale) {
        ma *= kx; mb *= ky; mc *= kx; md *= ky;
        aa *= kx; ab *= ky; ac *= kx; ad *= ky;
    }
    nm->a = ma; nm->b = mb; nm->c = mc; nm->d = md;
    na->a = aa; na->b = ab; na->c = ac; na->d = ad;
    /* func_0028AA10: the vertices */
    const float q = cs_div(asp, unit);
    const float ox = CS_F32(0x008813D0u) * CS_F32(0x008813C0u), oy = CS_F32(0x008813D4u) * CS_F32(0x008813C4u);
    float ux = 1.0f, uy = 1.0f;
    if ((int32_t)CS_R32(an) >= 2) cs_unit(an, ctx, &ux, &uy);
    const uint32_t st = CS_R32(n + 0x94) ? 20u : 12u;
    uint32_t v = CS_R32(n + 0x8C), o = CS_R32(n + 0x90);
    for (int32_t k = (int32_t)CS_R32(n + 0x88) * 4; k > 0; k--, v += st, o += st) {
        const float vx = CS_F32(v), vy = cs_div(CS_F32(v + 4), q);
        const float px = tx + (mb * vy + ma * vx), py = ty + (md * vy + mc * vx);
        CS_F32(v + 4) = vy * q;
        CS_F32(o) = ((px - tx) * ux + tx) + ox;
        CS_F32(o + 4) = ((py - ty) * uy + ty) * q + oy;
    }
}
uint32_t __wrap_func_0028A380(uint32_t n, uint32_t an, uint32_t par, uint32_t ctx) {
    const uint32_t w = CS_R32(n + 0x7C), fl = CS_R32(an + 0x34);
    if (w & 0x10000) {
        const uint32_t vec = CS_R32(CSD_S - 4), top = CS_R32(CS_R32(vec + 8) + (CS_R32(vec + 4) << 2) - 4), s = CS_R32(CSD_S);
        if (top != n || CS_R32(CSD_D) != n || s == n || !CS_R32(n + 0x18) || !CS_R32(n + 0x1C)) return __real_func_0028A380(n, an, par, ctx);
        cs_place(n, an, ctx, s);
    }
    if (w & 0x20000) {
        const uint32_t h = CS_R32(n + 0x28);
        CS_R32(n + 0x20) = par && (fl & 0x10) ? h | CS_R32(par + 0x20) : h;
    }
    if (w & 0x40000) {
        uint32_t c = CS_R32(n + 0x44);
        if (par && (fl & 8)) {
            const uint32_t p = CS_R32(par + 0x24);
            uint32_t r = 0;
            for (uint32_t k = 0; k < 32; k += 8) r |= (((c >> k & 0xFF) * (p >> k & 0xFF) * 0x8081u) >> 23) << k;   /* / 255, exact below 65536 */
            c = r;
        }
        CS_R32(n + 0x24) = c;
        func_0028A8B0(n);
    }
    return 0;   /* unused: gf_csd_cast's caller drops it (the node stack pop follows) */
}
