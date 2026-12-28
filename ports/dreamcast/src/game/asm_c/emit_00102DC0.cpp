/* func_00102DC0 (emission self, parameters p, a2, a3): sets up one emission: the particles' random start values, the emission's
 * two rotation / direction vectors, then keyframe tables (up to 20 keys of 64 bytes): colour per texture stage and once for the
 * whole (curve4), angles per stage, texture position. Called for ~0.6 emissions an update; the original is 2,000 instructions
 * of straight code, mostly cache misses, so this one is written for size: the repeated sections are loops over tables.
 * The two calls through the sine table pointers (gp - 0x7554 / - 0x7550) are pure and made once per argument, like the
 * tangent; tangent and cosine of the tracks' angles are kept (bend). The result is not used. Test: tests/asm_c/test_other.sh. */
#include "vec3.h"
#include "ic.h"
typedef uint8_t u8;
typedef int32_t s32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
#define I(a) ((f32)(s32)W(a))
#define NOI __attribute__((noinline))
#define K_ANG F(0x008700B8u)   /* 2 pi / 65536 */
#define K_30TH F(0x00870A2Cu)
#define K_30 F(0x00870A28u)
#define K_01 F(0x0087008Cu)
extern "C" {
u32 func_00108500(u32 n), func_000FF060(void), func_000FF050(void), func_000FEE10(u32 m), func_001020D0(u32 s, u32 p, u32 a2),
    func_001025C0(u32 s, u32 p, u32 a2, u32 a3);
f32 func_0067B358(f32 x), func_0067B090(f32 x);
}

#define STATE ((uint64_t *)(uintptr_t)(W(0x0077F760u) + 0xA8))
static NOI u32 rnd(void) {   /* 0x680488 & 0x7FFF */
    uint64_t *s = STATE;
    const uint64_t v = *s * 0x5851F42D4C957F2Dull + 1;
    *s = v;
    return (u32)(v >> 32) & 0x7FFFu;
}
V_INL u32 ee_mod(u32 a, u32 b) { return b ? a % b : a; }   /* divu by 0: the remainder is a */
static NOI f32 unit(void) { return 0x1p-15f * (f32)(s32)rnd(); }
static NOI f32 between(u32 a, u32 b) { const f32 lo = F(a), d = F(b) - lo; return (0.0f + lo) + d * unit(); }
static NOI f32 deg(f32 v) { return ee_div(65536.0f * v, 360.0f); }
typedef f32 (*trig_t)(u32);
static NOI f32 trig(u32 slot, u32 a) { static dc_ic_t ic[2]; return ((trig_t)mips_ic(&ic[slot == 0x00870A20u], W(slot)))(a); }
#define COS(a) trig(0x00870A1Cu, a)
#define SIN(a) trig(0x00870A20u, a)
/* Tangent and cosine of a track's angle (whole numbers, the emitters' parameters: most are 0, all come again at every emission). Both are pure, so the last
 * values are kept. */
struct Bend { u32 a, made; f32 tan, cos; };
static NOI const Bend &bend(u32 at) {
    static Bend kept[32];
    const u32 a = W(at);
    Bend &b = kept[(a ^ a >> 5 ^ a >> 10) & 31];
    if (b.a != a || !b.made) { b.tan = func_0067B358(K_ANG * (f32)(s32)a); b.cos = COS(a); b.a = a; b.made = 1; }
    return b;
}
V_INL f32 per_acc(f32 a, f32 x) { return ee_div(a, 0.5f * (x * (1.0f + x))); }

/* the time of the next key over n channels: the smallest of time[c][idx[c]], 1 at most */
static NOI f32 next_key(const s32 *idx, u32 count, u32 time, int n) {
    f32 t = 1.0f;
    for (int c = 0; c < n; c++, count += 4, time += 40)
        if (idx[c] < (s32)W(count)) { const f32 k = F(time + 4 * idx[c]); if (!(t <= k)) t = k; }
    return t;
}

struct Chan { f32 v, slope_f, acc_f, slope_s, acc_s; };   /* value; slope and acceleration per frame and per 1/60 s */
static NOI void load_key(Chan *c, u32 k, f32 frames) {   /* k: start speed; + 0xA0 angle, + 0x140 distance */
    const Bend &b = bend(k + 0xA0);
    const f32 t = b.tan, v = F(k) * b.cos, a = F(k + 0x140);
    c->slope_f = ee_div(t, frames);
    c->slope_s = ee_div(t, 60.0f);
    c->acc_f = per_acc(a, frames * v);
    c->acc_s = per_acc(a, 60.0f * v);
}
/* four channels; key[c][10] at k (speed), - 0x10 + 4 c start value, + 0x1E0 times, + 0x280 counts; range: random addition */
static NOI void curve4(u32 k, u32 range, u32 out_v, u32 out_s, u32 tab, f32 frames) {
    Chan ch[4];
    s32 idx[4];
    for (int c = 0; c < 4; c++) {
        idx[c] = 1;
        load_key(&ch[c], k + 40 * c, frames);
        ch[c].v = F(k - 0x10 + 4 * c) + between(range + 4 * c, range + 0x10 + 4 * c);
        F(out_v + 4 * c) = ch[c].v;
        F(out_s + 4 * c) = ch[c].slope_f;
    }
    f32 t = 0.0f;
    for (int m = 0;; m++, tab += 0x40) {
        for (int c = 0; c < 4; c++) { F(tab + 0x10 + 4 * c) = ch[c].v; F(tab + 0x20 + 4 * c) = ch[c].slope_f; F(tab + 0x30 + 4 * c) = ch[c].acc_f; }
        if (!(t < 1.0f)) return;
        const f32 was = t;
        t = next_key(idx, k + 0x280, k + 0x1E0, 4);
        W(tab) = (u32)(s32)(t * frames);
        if (m == 19) return;
        const f32 d = t - was, s = 60.0f * d, h = 0.5f * (s * (1.0f + s)), df = frames * d;
        for (int c = 0; c < 4; c++) {
            Chan *q = &ch[c];
            q->v = q->v + (q->acc_s * h + s * q->slope_s);
            q->slope_f = (0.0f + q->slope_f) + df * q->acc_f;
            q->slope_s = (0.0f + q->slope_s) + s * q->acc_s;
            const s32 i = idx[c];
            if (i < (s32)W(k + 0x280 + 4 * c) && !(t < F(k + 0x1E0 + 40 * c + 4 * i))) { load_key(q, k + 40 * c + 4 * i, frames); idx[c] = i + 1; }
        }
    }
}
static NOI f32 turn(u32 a, f32 frames) { return ee_div(65536.0f * K_30TH * bend(a).tan, frames); }
static NOI void curve_angle(u32 s, u32 p, u32 k, f32 frames) {   /* three angles of stage k */
    const f32 on = W(p + 0x8C0) ? 1.0f : 0.0f;
    const u32 out_a = W(s + 0x74) + 16 * k, out_v = W(s + 0x78) + 16 * k;
    u32 tab = W(W(s + 0x80) + 4 * k);
    f32 v[3], r[3];
    s32 idx[3];
    for (int c = 0; c < 3; c++) {
        idx[c] = 1;
        f32 lo = I(p + 0x2F8 + 4 * c), d = I(p + 0x304 + 4 * c) - lo;
        const f32 a = (f32)(s32)deg((0.0f + lo) + d * unit());
        v[c] = a * K_30TH + 65536.0f * K_30TH * F(p + 0x8C8 + 4 * c);
        r[c] = turn(p + 0x94C + 40 * c, frames);
        lo = I(p + 0x2E0 + 4 * c); d = I(p + 0x2EC + 4 * c) - lo;
        F(out_a + 4 * c) = (f32)(s32)deg((0.0f + lo) + d * unit());
        F(out_v + 4 * c) = on * v[c];
    }
    f32 t = 0.0f;
    for (int m = 0;; m++, tab += 0x40) {
        for (int c = 0; c < 3; c++) { F(tab + 0x20 + 4 * c) = on * v[c]; F(tab + 0x30 + 4 * c) = on * r[c]; }
        if (!(t < 1.0f)) return;
        const f32 was = t;
        t = next_key(idx, p + 0xA3C, p + 0x9C4, 3);
        W(tab) = (u32)(s32)(t * frames);
        if (m == 19) return;
        const f32 df = frames * (t - was);
        for (int c = 0; c < 3; c++) {
            v[c] = (0.0f + v[c]) + df * r[c];
            const s32 i = idx[c];
            if (i < (s32)W(p + 0xA3C + 4 * c) && !(t < F(p + 0x9C4 + 40 * c + 4 * i))) { r[c] = turn(p + 0x94C + 40 * c + 4 * i, frames); idx[c] = i + 1; }
        }
    }
}
static NOI u32 particles(u32 s, u32 p, u32 a2, u32 a3) {   /* the start values of all particles; the first one's angle offset */
    static const struct { uint16_t src; u8 dst; } R[8] = {{0x1B0, 0x70}, {0x1C0, 0x74}, {0x1D0, 0x78}, {0x1E0, 0x7C}, {0x1F0, 0x40}, {0x200, 0x48}, {0x220, 0x90}, {0x230, 0x94}};
    u32 first = 0;
    for (s32 i = 0; i < (s32)W(s + 0x128); i++) {
        u32 turn0 = 0;
        func_000FF060();
        const u32 mode = W(p + 0x164);
        if (mode == 1) turn0 = func_001020D0(s, p, a2);
        else if (mode == 0) func_001025C0(s, p, a2, a3);
        const u32 q = W(s + 0x12C) + (u32)i * 0xC0u;
        func_000FEE10(q);
        func_000FF050();
        if (i == 0) first = turn0;
        u32 r[21], j = 1;                                         /* a particle's numbers in their order; the first one is not used */
        {
            uint64_t v = *STATE;
            for (int k = 0; k < 21; k++) { v = v * 0x5851F42D4C957F2Dull + 1; r[k] = (u32)(v >> 32) & 0x7FFFu; }
            *STATE = v;
        }
#define UNIT (0x1p-15f * (f32)(s32)r[j++])
        for (int k = 0; k < 8; k++) {
            const u32 a = p + R[k].src, d = q + R[k].dst;
            if (k == 6) {
                const u32 lo = (u32)(s32)deg(I(p + 0x210)), hi = (u32)(s32)deg(I(p + 0x214));
                W(q + 0x60) = lo + (((u32)((s32)(hi - lo) >> 4) * r[j++]) >> 11);
            }
            const f32 lo = F(a), wide = F(a + 4) - lo, start = (0.0f + lo) + wide * UNIT;
            F(d) = start;
            if (k == 4) F(q + 0x44) = start;
            const f32 w = F(a + 12) - F(a + 8);   /* the lower limit is not added here: so in the original */
            const f32 step = w * UNIT;
            F(d + 0x10) = step;
            if (k == 4) F(q + 0x54) = step;
        }
#undef UNIT
        W(q + 0xB0) = ((W(p + 0x244) - W(p + 0x240)) * r[18]) >> 15;
        const u32 e = ((W(p + 0x24C) - W(p + 0x248)) * r[19]) >> 15;
        W(q + 0x64) = ee_mod(e + r[20], W(s + 0x11C));
    }
    return first;
}
static NOI f32 spread(u32 a) {   /* value a + 4 with a random deviation of a %, per 1/2 (30 * 31) */
    const f32 w = K_01 * I(a + 4), k = K_30;
    const f32 f = ((0.0f + 1.0f) + 2.0f * (w * unit())) - w;
    return ee_div(F(a) * f, 0.5f * (k * (1.0f + k)));
}
static NOI void texture_grid(u32 s, u32 p) {   /* fixed frames of a sheet of 2^u x 2^v */
    const f32 nu = (f32)(s32)(1u << (W(p + 0x32C) & 31)), nv = (f32)(s32)(1u << (W(p + 0x330) & 31));
    const f32 nn = (f32)(s32)((1u << (W(p + 0x330) & 31)) * (1u << (W(p + 0x32C) & 31)));
    f32 su, sv, du = 0.0f, dv = 0.0f;   /* su: along u */
    if (W(p + 0x334) == 0) { su = ee_div(1.0f, nu); sv = ee_div(1.0f, nn); } else { sv = ee_div(1.0f, nv); su = ee_div(1.0f, nn); }
    const f32 rate = F(p + 0xBDC);
    if (!(rate < K_01)) { const f32 k = ee_div(K_30, rate); dv = ee_div(sv, k); du = ee_div(su, k); }
    const u32 lo = W(p + 0x324);
    const f32 n = (f32)(s32)(lo + (((W(p + 0x328) + 1 - lo) * rnd()) >> 15));
    F(s + 0xE0) = nu; F(s + 0xE4) = nv;
    F(s + 0xF0) = ee_div(1.0f, nu); F(s + 0xF4) = ee_div(1.0f, nv);
    F(s + 0x100) = su * n; F(s + 0x104) = sv * n;
    F(s + 0xC0) = F(s + 0xF0) * func_0067B090(F(s + 0x100) * F(s + 0xE0));
    F(s + 0xC4) = F(s + 0xF4) * func_0067B090(F(s + 0x104) * F(s + 0xE4));
    F(s + 0xD0) = du; F(s + 0xD4) = dv;
    const u32 t = W(s + 0x110);
    W(t) = W(s + 0x10); F(t + 0x20) = du; F(t + 0x24) = dv; W(t + 0x30) = 0; W(t + 0x34) = 0;
}
static NOI void texture_scroll(u32 s, u32 p) {
    F(s + 0xC0) = F(p + 0xA60) + between(p + 0x314, p + 0x31C);
    F(s + 0xC4) = F(p + 0xA64) + between(p + 0x318, p + 0x320);
    const u32 t = W(s + 0x110);
    f32 at = 0.0f;
    for (s32 i = 0; i < (s32)W(p + 0xBD8); i++) {
        const f32 was = at, frames = I(s + 0x10);
        at = i + 1 == (s32)W(p + 0xBD8) ? 1.0f : F(p + 0xBB4 + 4 * i);
        const f32 n = frames * (at - was), h = 0.5f * (n * (1.0f + n));
        const u32 q = t + 0x40 * i, k = p + 0xA70 + 16 * i;
        W(q) = (u32)(s32)(at * frames);
        F(q + 0x20) = ee_div(F(k), n); F(q + 0x24) = ee_div(F(k + 4), n);
        F(q + 0x30) = ee_div(F(k + 0xA0), h); F(q + 0x34) = ee_div(F(k + 0xA4), h);
    }
    W(s + 0xD0) = W(t + 0x20); W(s + 0xD4) = W(t + 0x24);
}

static NOI void head(u32 s, u32 p) {   /* kind, number of particles and their memory */
    W(s + 0xC) = 0; W(s + 4) = W(p + 0x278); W(s + 8) = W(p + 0x27C);
    const u32 lo = W(p + 0x168), n = lo + (((W(p + 0x16C) - lo) * rnd()) >> 15);
    W(s + 0x128) = n;
    W(s + 0x12C) = func_00108500(n * 0xC0u);
    W(s + 0x11C) = W(s + 4) == 2 ? W(p + 0x338) : 1u;
}
static NOI u32 life(u32 p) {
    const f32 w = K_01 * I(p + 0x26C), l = ((0.0f + 1.0f) + 2.0f * (w * unit())) - w;
    return (u32)(s32)(K_30 * (F(p + 0x268) * l));
}
static NOI void rest(u32 s, u32 p, u32 a2, u32 a3) {
    const u32 first = particles(s, p, a2, a3);

    const f32 len = K_30TH * ((0.0f + F(p + 0x354)) + F(p + 0x358) * unit());
    const f32 side = spread(p + 0x360), up = spread(p + 0x368);
    W(s + 0x10) = life(p);
    W(s + 0x20) = W(s + 0x24) = W(s + 0x28) = 0;
    const u32 half = (u32)(s32)deg(I(p + 0x270));
    const u32 a = W(p + 0x35C) + first + (((half << 1) * (rnd() >> 4) - (half << 11)) >> 11);
    const f32 co = COS(a), si = SIN(a);
    W(s + 0x30) = 0; F(s + 0x34) = len * si; F(s + 0x38) = len * co;
    W(s + 0x40) = 0; F(s + 0x44) = (0.0f + up) + side * si; F(s + 0x48) = side * co;
    W(s + 0x50) = 0; F(s + 0x54) = up; W(s + 0x58) = 0;
    W(s + 0x60) = W(p + 0x2B0);

    const f32 frames = I(s + 0x10);
    for (u32 k = 0; (s32)k < (s32)W(s + 0x11C); k++) {
        curve4(p + 0x630, p + 0x2C0, W(s + 0x64) + 16 * k, W(s + 0x68) + 16 * k, W(W(s + 0x70) + 4 * k), frames);
        W(W(s + 0x6C) + 4 * k) = 0;
        curve_angle(s, p, k, frames);
        W(W(s + 0x7C) + 4 * k) = 0;
    }
    W(s + 0x84) = W(p + 0x280); W(s + 0x88) = W(p + 0x284);
    curve4(p + 0x388, p + 0x290, s + 0x90, s + 0xA0, W(s + 0xB4), frames);
    W(s + 0xB0) = 0;
    if (W(p + 0x310)) { W(s + 0x114) = 1; texture_grid(s, p); }
    else { W(s + 0x114) = 0; texture_scroll(s, p); }
    W(s + 0x118) = 0;
    W(s + 0x134) = W(p + 4); W(s + 0x138) = W(p + 8);
}
extern "C" u32 func_00102DC0(u32 s, u32 p, u32 a2, u32 a3) { head(s, p); rest(s, p, a2, a3); return 0; }

/* The set-up in two steps (src/platform/dc_particle.c): most emissions are never drawn, their effect is outside the view or not drawn at all.
 * dc_emit_late: what the update needs (kind, number, memory, lifetime) and the random numbers of the whole set-up taken from the
 * generator, whose state is moved on by their count; what the rest reads is kept in the still empty memory of the particles. 0: all is
 * done at once (no particle, so no memory to keep it in). dc_emit_now: the rest, with that generator state, matrix and rate. */
#define TOP W(W(0x00872D78u) + 0xC)   /* top of the effects' matrix stack */
struct Kept { u32 m[16]; f32 a2[3], a3[3]; uint64_t rnd; u32 rate[3]; };   /* <= 0xC0 */
static uint64_t skip(uint64_t v, u32 n) {   /* n steps of rnd's generator: v = v * a + c for 1, 2, 4, .. steps */
    uint64_t a = 0x5851F42D4C957F2Dull, c = 1;
    for (; n; n >>= 1) { if (n & 1) v = v * a + c; c = c * a + c; a = a * a; }
    return v;
}
extern "C" u32 dc_emit_late(u32 s, u32 p, u32 a2, u32 a3) {
    head(s, p);
    const u32 n = W(s + 0x128), q = W(s + 0x12C), mode = W(p + 0x164);
    if ((s32)n <= 0 || !q) { rest(s, p, a2, a3); return 0; }
    Kept *k = (Kept *)(uintptr_t)q;
    const uint64_t v = *STATE;
    k->rnd = v;
    for (int i = 0; i < 16; i++) k->m[i] = W(TOP + 4 * i);
    for (int i = 0; i < 3; i++) { k->a2[i] = F(a2 + 4 * i); k->a3[i] = F(a3 + 4 * i); k->rate[i] = W(0x00870A24u + 4 * i); }
    /* numbers taken: 21 a particle, and by its position 0x1020D0: 7 (6 on a circle), 0x1025C0: 9 (8); 3 before the lifetime, 1 after it;
     * 10 a stage, 4 for the colour, the texture's 1 or 2 */
    const u32 one = W(p + 0x170) ? 1 : 0, each = 21 + (mode == 1 ? 6 + one : mode == 0 ? 8 + one : 0);
    *STATE = skip(v, n * each + 3);
    W(s + 0x10) = life(p);
    const s32 parts = (s32)W(s + 0x11C);
    *STATE = skip(*STATE, 1 + (parts > 0 ? 10 * (u32)parts : 0) + 4 + (W(p + 0x310) ? 1 : 2));
    return 1;
}
extern "C" void dc_emit_now(u32 s, u32 p) {
#ifdef __sh__
    Kept k;
#else
    static Kept k;   /* host test: an address below 4 GB */
#endif
    k = *(const Kept *)(uintptr_t)W(s + 0x12C);
    for (u32 i = 0; i < sizeof k; i += 4) W(W(s + 0x12C) + i) = 0;   /* the set-up leaves gaps, and a track without keys reads on into the first particle */
    const uint64_t v = *STATE;
    const u32 top = TOP;
    u32 m[16], r[3];
    for (int i = 0; i < 16; i++) { m[i] = W(top + 4 * i); W(top + 4 * i) = k.m[i]; }
    for (int i = 0; i < 3; i++) { r[i] = W(0x00870A24u + 4 * i); W(0x00870A24u + 4 * i) = k.rate[i]; }
    *STATE = k.rnd;
    rest(s, p, (u32)(uintptr_t)k.a2, (u32)(uintptr_t)k.a3);
    *STATE = v;
    for (int i = 0; i < 16; i++) W(top + 4 * i) = m[i];
    for (int i = 0; i < 3; i++) W(0x00870A24u + 4 * i) = r[i];
}
