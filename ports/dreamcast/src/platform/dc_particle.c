/* Native, exact replacements of the effect particles' draw preparation (ld --wrap, Makefile GAME_WRAPS): the same packets and the
 * same drawing state as the translated originals.  Host test tests/asm_c/test_particle.sh.  Plain C, no KOS headers.
 *
 * func_00101890 (ctx, node, model, material): every particle e = node+0x12C [0xC0 B], node+0x128 of them, as a quad that faces the
 *   camera: M = push (top) * e's matrix, moved by node+0x20, the camera's rotation 0x87F750 * that, its 3x3 then replaced by
 *   scale (lengths of the top's rows 0 and 1) * rotation z (node+0x74 -> +8, e+0x60) * scale (e+0x50 + [node+0x64] * e+0x40); colour e+0x80
 *   + node+0x90 * e+0x70, texture offset e+0xA0 + node+0xC0 * e+0x90; then func_00101120; pop.  Of the two products only row 3 and the
 *   w column are left, so only those are computed: the same products and sums in the same order.
 * func_00101120 (ctx, model, material, colour, offset, int, flag): colour clamped to 0..1, then the model's draw with a copy of the top.
 *   A quad model (func_000FFD20 -> NeParticle_Model_vfunc05: model+0x10 0, +0x18 vertices, +0x14 layout 1..4 = position and
 *   texture / position and colour / position, texture, offset / position, colour, offset) is done here: matrix packet (func_00525F00),
 *   program start (func_005371F0), vertex packet (func_00537F00).
 * Left out: the matrix stack's memory above its top (a push writes it whole before anything reads it) and the VU0
 * registers (each macro routine of the game loads what it reads: Matrix4_Multiply left vf1-vf8, vf10-vf13 here).
 * A particle of size 0 makes no packet: its corners fall on one line, nothing is drawn.
 * Anything else (mesh model, another class, full stack, lit drawing 0x873DC0 1 / 3) goes to the original. */
#include <stdint.h>
#include <string.h>

#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define H(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define F(a) (*(volatile float *)(uintptr_t)(a))
#define IS(word, fn, ps2) ((word) == (uint32_t)(uintptr_t)(fn) || (word) == (ps2))   /* linked address (make_psdata.py --fnptr) */
#define STACK 0x00872D78u   /* matrix stack {cap, count, -, top} */
#define CAMROT 0x0087F750u
#define PROJ 0x0089C6E0u    /* camera * projection */
#define CTX 0x00873F48u     /* packet builder context */
#define PENDING 0x00873DCCu
#define LIGHT 0x00873DC0u
#define SENT 0x00873DC8u

uint32_t func_000FFD20(uint32_t);
uint32_t NeParticle_Model_vfunc05(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_00537B60(uint32_t, uint32_t);
uint32_t __real_func_00101890(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __real_func_00101120(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void dc_ds_mul(uint32_t d, uint32_t a, uint32_t b);   /* dc_drawsub.c: Matrix4_Multiply without the VU0 file, d apart from a and b */

static inline uint32_t pt_open(uint32_t c, uint32_t g, uint32_t kind) {   /* func_00537960 */
    const uint32_t v = W(c + 0x2C);
    W(c + 0x30) = v; W(g + 0x10) = kind; W(c + 0x44) = 1;
    return (v & 0x0FFFFFFFu) | 0x30000000u;
}
static inline float pt_unit(float v) { return !(v <= 1.0f) ? 1.0f : v < 0.0f ? 0.0f : v; }
static inline int pt_quad(uint32_t model) {   /* a model whose draw is ours */
    if (!model || W(model + 0x10) || !W(model + 0x18) || W(model + 0x14) - 1u > 3u) return 0;
    const uint32_t light = W(LIGHT), vt = W(model + 0x24);
    return light != 1 && light != 3 && IS(W(vt + 0x28), func_000FFD20, 0x000FFD20u) && IS(W(vt + 0x1C), NeParticle_Model_vfunc05, 0x000FF6E0u);
}
/* colour already in 0..1 */
static inline void pt_begin(void) {
    if (W(PENDING)) { __wrap_func_00537B60(W(CTX), W(PENDING)); W(PENDING) = 0; }
    W(SENT) = 1;
}
static void pt_draw(uint32_t model, const float *col, float du, float dv, const float *m) {
    pt_begin();
    const uint32_t g = W(CTX), c = g + ((uint32_t)H(g + 4) << 6);
    uint32_t d = pt_open(c, g, 1);                       /* matrix to VU address 0x1FC */
    W(d) = 0x01000404u; W(d + 4) = 0; W(d + 8) = 0; W(d + 0xC) = 0x6C0401FCu;
    W(g + 0x14) = d + 16;
    dc_ds_mul(d + 16, PROJ, (uint32_t)(uintptr_t)m);
    __wrap_func_00537B60(g, d + 80);
    d = pt_open(c, g, 9);                                /* func_00537EA0 */
    W(d) = 0x03000000u; W(d + 4) = 0x02000200u; W(d + 8) = 0x14000000u; W(d + 0xC) = 0;
    __wrap_func_00537B60(g, d + 16);
    d = pt_open(c, g, 1);
    /* func_00537F00 (4 vertices, 2 or 3 quadwords each, strip); its buffer side is the packet's open word: always 1 here, 0 after */
    const uint32_t type = W(model + 0x14), three = type >= 3;
    W(d) = 0x01000404u; W(d + 4) = 0; W(d + 8) = 0; W(d + 0xC) = 0x200u | (three ? 14u : 10u) << 16 | 0x6C000000u;
    W(d + 0x10) = 4; W(d + 0x14) = 0; W(d + 0x18) = 0; W(d + 0x1C) = 832;
    W(d + 0x20) = 0x8004; W(d + 0x24) = 0x30024000u; W(d + 0x28) = 0x412; W(d + 0x2C) = 0;
    W(c + 0x44) = 0; W(c + 0x48) = 0x11000000u;
    d += 0x30;
    uint32_t s = W(model + 0x18);
    const uint32_t uv = W(model + 0x1C), step = three ? 0x30 : 0x20, sstep = type == 1 ? 0x18 : type == 2 ? 0x10 : type == 3 ? 0x20 : 0x18;
    uint32_t k[4] = { 0, 0, 0, 0 };
    if (!(type & 1)) for (int i = 0; i < 4; i++) k[i] = (uint32_t)(int32_t)(128.0f * col[i]);
    for (uint32_t i = 0; i < 4; i++, s += sstep, d += step) {
        W(d) = W(s); W(d + 4) = W(s + 4); W(d + 8) = W(s + 8);
        if (type & 1) { W(d + 0x10) = W(s + 0xC); W(d + 0x14) = W(s + 0x10); W(d + 0x18) = W(s + 0x14); }
        else { W(d + 0x10) = k[0]; W(d + 0x14) = k[1]; W(d + 0x18) = k[2]; W(d + 0x1C) = k[3]; }
        if (three) { F(d + 0x20) = du + F(uv + 4 * i); F(d + 0x24) = F(uv + 16 + 4 * i) + dv; }
    }
    W(d) = 0x17000000u; W(d + 4) = 0; W(d + 8) = 0; W(d + 0xC) = 0;
    __wrap_func_00537B60(g, d + 16);
}

uint32_t __wrap_func_00101120(uint32_t a0, uint32_t model, uint32_t mat, uint32_t col, uint32_t ofs, uint32_t t1, uint32_t t2, uint32_t t3) {
    if (!pt_quad(model)) return __real_func_00101120(a0, model, mat, col, ofs, t1, t2, t3);
    float c[4];
    for (int i = 0; i < 4; i++) { const float v = F(col + 4 * i); c[i] = pt_unit(v); if (!(v <= 1.0f) || v < 0.0f) F(col + 4 * i) = c[i]; }
    pt_draw(model, c, F(ofs), F(ofs + 4), (const float *)(uintptr_t)W(W(STACK) + 0xC));
    return 0;
}

/* func_005189D0: sine and cosine of a (65536 = a turn) from the quarter table 0x816C10, 4 bits interpolated by the fractions at 0x768BB0 */
static inline void pt_sincos(int32_t a, float *s, float *c) {
    const float *T = (const float *)(uintptr_t)0x00816C10u;
    const uint32_t frac = a & 15, q = (uint32_t)a >> 4 & 0xC00, i = (uint32_t)a >> 4 & 0x3FF;
    float sv = T[i], cv = T[0x400 - i];
    if (frac) { const float t = F(0x00768BB0u + 4 * frac); sv = sv + t * (T[i + 1] - sv); cv = cv + t * (T[0x3FF - i] - cv); }
    switch (q) {
    case 0:     *s = sv;  *c = cv;  break;
    case 0x400: *s = cv;  *c = -sv; break;
    case 0x800: *s = -sv; *c = -cv; break;
    default:    *s = -cv; *c = sv;
    }
}
static inline float pt_len(const float *r) { return __builtin_sqrtf(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]); }

uint32_t __wrap_func_00101890(uint32_t a0, uint32_t node, uint32_t model, uint32_t mat) {
    const int32_t n = (int32_t)W(node + 0x128);
    if (n <= 0) return 0;
    const uint32_t cnt = W(node + 0x84), fl = W(node + 0x88), stk = W(STACK), top = W(stk + 0xC);
    uint32_t e = W(node + 0x12C);
    if (!pt_quad(model) || W(stk + 4) >= W(stk) || cnt > 4 || ((top | e) & 15)) return __real_func_00101890(a0, node, model, mat);
    const float *S = (const float *)(uintptr_t)top, *K = (const float *)(uintptr_t)CAMROT, *P = (const float *)(uintptr_t)node;
    const float sx = pt_len(S), sy = pt_len(S + 4), size = F(W(node + 0x64)), tx = P[8], ty = P[9], tz = P[10];
    const float turn = F(W(node + 0x74) + 8), zero = 0.0f;
    const uint32_t type = W(model + 0x14);
    float m[16];
    m[8] = m[9] = 0.0f; m[10] = 1.0f;
    for (int32_t i = 0; i < n; i++, e += 0xC0) {
        const float *E = (const float *)(uintptr_t)e;
        const float s = (zero + E[0x14]) + size * E[0x10];
        if (s == 0.0f) { pt_begin(); continue; }
        __builtin_prefetch(E + 0x30); __builtin_prefetch(E + 0x38); __builtin_prefetch(E + 0x40); __builtin_prefetch(E + 0x48);
        float r3[3], w0 = 0.0f, w1 = 0.0f, w2 = 0.0f;
        for (int l = 0; l < 4; l++) {   /* column l of top * e's matrix, row 3 moved; w column of K * that */
            const float a = S[l], b = S[4 + l], c = S[8 + l], d = S[12 + l], k = K[4 * l + 3];
            const float r0 = ((a * E[0] + b * E[1]) + c * E[2]) + d * E[3], r1 = ((a * E[4] + b * E[5]) + c * E[6]) + d * E[7],
                        r2 = ((a * E[8] + b * E[9]) + c * E[10]) + d * E[11];
            if (l < 3) r3[l] = ((r0 * tx + r1 * ty) + r2 * tz) + (((a * E[12] + b * E[13]) + c * E[14]) + d * E[15]);
            if (!l) { w0 = k * r0; w1 = k * r1; w2 = k * r2; } else { w0 += k * r0; w1 += k * r1; w2 += k * r2; }
        }
        m[3] = w0; m[7] = w1; m[11] = w2;
        for (int l = 0; l < 4; l++) m[12 + l] = ((K[l] * r3[0] + K[4 + l] * r3[1]) + K[8 + l] * r3[2]) + K[12 + l];   /* its row 3, whose w is 1 */
        {   /* scale, turn, scale: the products with the identity's zeros stay (signs of zero) */
            float si, co;
            pt_sincos((int32_t)turn + (int32_t)W(e + 0x60), &si, &co);
            const float zx = zero * sx, zy = zero * sy;
            m[0] = (sx * co + zy * si) * s; m[1] = (zx * co + sy * si) * s; m[2] = (zx * co + zy * si) * s;
            m[4] = (zy * co - sx * si) * s; m[5] = (sy * co - zx * si) * s; m[6] = (zy * co - zx * si) * s;
        }
        float c[4], du = 0.0f, dv = 0.0f;
        if (!(type & 1)) {
            for (int k = 0; k < 4; k++) c[k] = (zero + E[0x20 + k]) + P[0x24 + k] * E[0x1C + k];
            if (cnt) { const float v = c[cnt - 1]; for (int k = 0; k < 4; k++) if (fl >> k & 1) c[k] = v; }
            for (int k = 0; k < 4; k++) c[k] = pt_unit(c[k]);
        }
        if (type >= 3) { du = (zero + E[0x28]) + P[0x30] * E[0x24]; dv = (zero + E[0x29]) + P[0x31] * E[0x25]; }
        pt_draw(model, c, du, dv, m);
    }
    return 0;
}
