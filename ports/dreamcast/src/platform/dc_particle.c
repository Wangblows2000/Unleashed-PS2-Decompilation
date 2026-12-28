/* Native, exact replacements of the effect particles' draw preparation (ld --wrap, Makefile GAME_WRAPS): the same packets and the
 * same drawing state as the translated originals.  Host tests tests/asm_c/test_particle.sh, test_partupd.sh.  Plain C, no KOS headers.
 *
 * func_00101890 (ctx, node, model, material): every particle e = node+0x12C [0xC0 B], node+0x128 of them, as a quad that faces the
 *   camera: M = push (top) * e's matrix, moved by node+0x20, the camera's rotation 0x87F750 * that, its 3x3 then replaced by
 *   scale (lengths of the top's rows 0 and 1) * rotation z (node+0x74 -> +8, e+0x60) * scale (e+0x50 + [node+0x64] * e+0x40); colour e+0x80
 *   + node+0x90 * e+0x70, texture offset e+0xA0 + node+0xC0 * e+0x90; then func_00101120; pop.  Of the two products only row 3 and the
 *   w column are left, so only those are computed: the same products and sums in the same order.  The quads (layout 4) go in one
 *   DMA tag (DC_QUADS, dc_quad.h): the model's corners once, then a matrix, a colour and an offset each.  The tag stays open for the effect's
 *   next node while that is of the same emitter: the game sets material and model at the first node of an emitter and sends nothing between
 *   two (func_00101E20).  Most nodes have one quad or two: 0x4E 47 nodes of 12 emitters an update, Moray 36 of 5.
 * func_00101610 (the same four): the same without a turn, with a size across and one up: node+0x60 bit 0 / 1: across / up is e+0x50 + [node+0x64] * e+0x40,
 *   else e+0x54 + [node+0x64][1] * e+0x44 / e+0x58 + [node+0x64][2] * e+0x48.
 * func_00101AB0 (the same four): particles that lie in space (rings of light, debris): M = CAMROT * (top * e's matrix, moved by node+0x20, * the part's
 *   matrix node+0x124 [e+0x64]), colour and offset as above, then func_00101120.  PROJ * CAMROT * top is made once a node and moved part once
 *   while e+0x64 stays: two products a quad with FTRV (dc_mat4.h) in place of five; their last bits differ from the original's (picture only).
 * func_00101120 (ctx, model, material, colour, offset, int, flag): colour clamped to 0..1, then the model's draw with a copy of the top.
 *   A quad model (func_000FFD20 -> func_000FF6E0 (NeParticle_Model vfunc05): model+0x10 0, +0x18 vertices, +0x14 layout 1..4 = position and
 *   texture / position and colour / position, texture, offset / position, colour, offset) is done here: matrix packet (func_00525F00),
 *   program start (func_005371F0), vertex packet (func_00537F00).
 * Matrices given to dc_mat4_x are 16 byte aligned.
 * Left out: the matrix stack's memory above its top (a push writes it whole before anything reads it) and the VU0
 * registers (each macro routine of the game loads what it reads: tools/vu0_live.py).
 * No packet for a quad of size 0 (its corners fall on one line) and for one with all corners at or behind the eye's plane (w <= 0: the
 *   clipper cuts at a positive near distance and drops it whole).  Egg Base, running: 7 of 8 quads are behind the camera.
 * func_001054A0 (effect, a1, a2, updates a second): one step of all of an effect's particle nodes (linear motion with acceleration, the key
 *   frame tracks of size, turn, colour and texture offset, matrices of layout 2, age and removal), then the new nodes of its emitters.
 *   The game's own functions make a node (00104DB0, 00104E30, 00102DC0: random numbers in the same order) and delete it.
 *   The steps of a node and the rest of its set-up wait until the effect is drawn (LATE, func_00101E20): an effect outside the view, or one
 *   the graphics policy leaves out, needs only the ages and numbers of its nodes.  Adabat night at 9 s: 24 effects updated, 6 drawn.
 * Anything else (mesh model, another class, full stack, lit drawing 0x873DC0 1 / 3) goes to the original. */
#include <stdint.h>
#include <string.h>
#include "dc_quad.h"
#include "dc_mat4.h"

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
uint32_t func_000FF6E0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_00537B60(uint32_t, uint32_t);
uint32_t __real_func_00101890(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __real_func_00101AB0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __real_func_00101610(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __real_func_00101120(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_000D6BD0(uint32_t), func_000D6C10(uint32_t), func_00104DB0(uint32_t), func_001053F0(uint32_t, uint32_t);
uint32_t func_005187D0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t), __wrap_func_00518850(uint32_t, uint32_t, float, float, float);
float func_0067B090(float);   /* floor */
void *mips_resolve(uint32_t);
typedef uint32_t (*pt_fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float);
extern uint32_t func_00104E30(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float);
uint32_t dc_emit_late(uint32_t, uint32_t, uint32_t, uint32_t);   /* func_00102DC0 in two steps: src/game/asm_c/emit_00102DC0.cpp */
void dc_emit_now(uint32_t, uint32_t);
uint32_t __real_func_00101E20(uint32_t);
#define REST 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0   /* a2.. of the 16 argument call */

static inline uint32_t pt_open(uint32_t c, uint32_t g, uint32_t kind) {   /* func_00537960 */
    const uint32_t v = W(c + 0x2C);
    W(c + 0x30) = v; W(g + 0x10) = kind; W(c + 0x44) = 1;
    return (v & 0x0FFFFFFFu) | 0x30000000u;
}
static inline float pt_floor(float v) {
    union { float f; int32_t i; } u = { v };
    return (uint32_t)u.i < 0x4B000000u ? (float)(int32_t)v : func_0067B090(v);   /* 0 .. 2^23: the whole part */
}
static inline float pt_unit(float v) { return !(v <= 1.0f) ? 1.0f : v < 0.0f ? 0.0f : v; }
static inline int pt_quad(uint32_t model) {   /* a model whose draw is ours */
    if (!model || W(model + 0x10) || !W(model + 0x18) || W(model + 0x14) - 1u > 3u) return 0;
    const uint32_t light = W(LIGHT), vt = W(model + 0x24);
    return light != 1 && light != 3 && IS(W(vt + 0x28), func_000FFD20, 0x000FFD20u) && IS(W(vt + 0x1C), func_000FF6E0, 0x000FF6E0u);
}
static inline int pt_behind(uint32_t model, const float *m) {   /* all 4 corners at w <= 0 */
    const float *P = (const float *)(uintptr_t)PROJ, *v = (const float *)(uintptr_t)W(model + 0x18);
    const uint32_t type = W(model + 0x14), step = type == 2 ? 4 : type == 3 ? 8 : 6;
    float w[4];
    for (int j = 0; j < 4; j++) w[j] = ((P[3] * m[4 * j] + P[7] * m[4 * j + 1]) + P[11] * m[4 * j + 2]) + P[15] * m[4 * j + 3];
    for (int i = 0; i < 4; i++, v += step) if (!(((v[0] * w[0] + v[1] * w[1]) + v[2] * w[2]) + w[3] <= 0.0f)) return 0;
    return 1;
}
static pt_many_t run;        /* the open tag, its model */
static uint32_t run_model, run_fx;   /* run_fx: func_00101E20 walks an effect's nodes; from anywhere else a node is drawn by itself */
static inline void pt_from(uint32_t model) { if (run.n && run_model != model) pt_many_close(&run); run_model = model; }
static inline void pt_to(uint32_t node) {   /* node is done: does the next one go on in the tag? */
    if (!run.n) return;
    const uint32_t next = W(node + 0x13C);
    if (run_fx && next && W(next + 0x140) == node && W(next + 0x130) == W(node + 0x130) && W(next + 4) - 2u <= 2u) return;   /* (kinds 2, 3, 4: 101AB0, 101890, 101610) */
    pt_many_close(&run);
}
/* colour already in 0..1 */
static inline void pt_begin(void) {
    if (W(PENDING)) { __wrap_func_00537B60(W(CTX), W(PENDING)); W(PENDING) = 0; }
    W(SENT) = 1;
}
static inline __attribute__((always_inline)) void pt_mat(uint32_t d, const float *m, const int whole) {   /* whole: m has PROJ in it */
    if (!whole) { dc_mat4_x(d, PROJ, (uint32_t)(uintptr_t)m); return; }
    const uint32_t *s = (const uint32_t *)(const void *)m;
    for (uint32_t i = 0; i < 64; i += 16, s += 4) { W(d + i) = s[0]; W(d + i + 4) = s[1]; W(d + i + 8) = s[2]; W(d + i + 12) = s[3]; }
}
static __attribute__((noinline)) void pt_draw(uint32_t model, const float *col, float du, float dv, const float *m, const int whole) {
    pt_begin();
    const uint32_t g = W(CTX), c = g + ((uint32_t)H(g + 4) << 6);
    uint32_t d = pt_open(c, g, 1);                       /* matrix to VU address 0x1FC */
    W(d) = 0x01000404u; W(d + 4) = 0; W(d + 8) = 0; W(d + 0xC) = 0x6C0401FCu;
    W(g + 0x14) = d + 16;
    pt_mat(d + 16, m, whole);
    const uint32_t type = W(model + 0x14), three = type >= 3, one = type == 4;   /* one: dc_quad.c's packet, all three in one tag */
    d += 80;
    if (!one) { __wrap_func_00537B60(g, d); d = pt_open(c, g, 9); }                        /* func_00537EA0 */
    W(d) = 0x03000000u; W(d + 4) = 0x02000200u; W(d + 8) = 0x14000000u; W(d + 0xC) = 0;
    d += 16;
    if (!one) { __wrap_func_00537B60(g, d); d = pt_open(c, g, 1); }
    /* func_00537F00 (4 vertices, 2 or 3 quadwords each, strip); its buffer side is the packet's open word: always 1 here, 0 after */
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

/* the node's packet, open while its quads are written */
enum { MANY = 48 };                                  /* quads a tag at most (the buffer's unit is the original's: three packets a quad) */
static void pt_many_open(pt_many_t *q, uint32_t model) {
    const uint32_t g = W(CTX), c = g + ((uint32_t)H(g + 4) << 6), d = pt_open(c, g, 1), s = W(model + 0x18), uv = W(model + 0x1C);
    q->head = d; q->at = d + 4 * DC_QUADS_HEAD; q->n = 0;
    W(d) = DC_QUADS; W(d + 8) = 0; W(d + 0xC) = 0;
    for (uint32_t i = 0; i < 4; i++) {
        for (uint32_t k = 0; k < 12; k += 4) W(d + 16 + 12 * i + k) = W(s + 0x18 * i + k);
        W(d + 64 + 4 * i) = W(uv + 4 * i); W(d + 80 + 4 * i) = W(uv + 16 + 4 * i);
    }
}
void pt_many_close(pt_many_t *q) {
    if (!q->n) return;
    const uint32_t g = W(CTX), c = g + ((uint32_t)H(g + 4) << 6);
    W(q->head + 4) = q->n; q->n = 0;
    W(c + 0x44) = 0; W(c + 0x48) = 0x11000000u;
    __wrap_func_00537B60(g, q->at);
}
uint32_t pt_many_slot(pt_many_t *q, uint32_t model) {   /* the next quad's words: matrix, colour, offset (dc_quad.h) */
    if (!q->n) pt_many_open(q, model);
    W(W(CTX) + 0x14) = q->at;                        /* the matrix sent last */
    return q->at;
}
void pt_many_put(pt_many_t *q) {                     /* they are written */
    q->at += 4 * DC_QUADS_EACH;
    if (++q->n == MANY) pt_many_close(q);
}
static void pt_many_add(pt_many_t *q, uint32_t model, const float *col, float du, float dv, const float *m, const int whole) {
    const uint32_t d = pt_many_slot(q, model);
    pt_mat(d, m, whole);
    W(d + 0x40) = (uint32_t)(int32_t)(128.0f * col[0]) | (uint32_t)(int32_t)(128.0f * col[1]) << 8 | (uint32_t)(int32_t)(128.0f * col[2]) << 16 | (uint32_t)(int32_t)(128.0f * col[3]) << 24;
    F(d + 0x44) = du; F(d + 0x48) = dv; W(d + 0x4C) = 0;
    pt_many_put(q);
}

uint32_t __wrap_func_00101120(uint32_t a0, uint32_t model, uint32_t mat, uint32_t col, uint32_t ofs, uint32_t t1, uint32_t t2, uint32_t t3) {
    if (!pt_quad(model)) return __real_func_00101120(a0, model, mat, col, ofs, t1, t2, t3);
    float c[4];
    for (int i = 0; i < 4; i++) { const float v = F(col + 4 * i); c[i] = pt_unit(v); if (!(v <= 1.0f) || v < 0.0f) F(col + 4 * i) = c[i]; }
    const float *m = (const float *)(uintptr_t)W(W(STACK) + 0xC);
    if (pt_behind(model, m)) pt_begin(); else pt_draw(model, c, F(ofs), F(ofs + 4), m, 0);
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

/* colour and offset of particle E of node P, then its quad */
static inline __attribute__((always_inline)) void pt_look(const float *P, const float *E, uint32_t model, const uint32_t type, const uint32_t cnt, const uint32_t fl, const float *m, const int whole) {
    const float zero = 0.0f;
    float c[4], du = 0.0f, dv = 0.0f;
    if (!(type & 1)) {
        for (int k = 0; k < 4; k++) c[k] = (zero + E[0x20 + k]) + P[0x24 + k] * E[0x1C + k];
        if (cnt) { const float v = c[cnt - 1]; for (int k = 0; k < 4; k++) if (fl >> k & 1) c[k] = v; }
        for (int k = 0; k < 4; k++) c[k] = pt_unit(c[k]);
    }
    if (type >= 3) { du = (zero + E[0x28]) + P[0x30] * E[0x24]; dv = (zero + E[0x29]) + P[0x31] * E[0x25]; }
    if (type == 4) { if (!run.n) pt_begin(); pt_many_add(&run, model, c, du, dv, m, whole); }
    else pt_draw(model, c, du, dv, m, whole);
}
static inline __attribute__((always_inline)) uint32_t pt_facing(uint32_t a0, uint32_t node, uint32_t model, uint32_t mat, const int flat) {   /* flat: 0x101610 */
    const int32_t n = (int32_t)W(node + 0x128);
    if (n <= 0) { pt_to(node); return 0; }
    const uint32_t cnt = W(node + 0x84), fl = W(node + 0x88), stk = W(STACK), top = W(stk + 0xC);
    uint32_t e = W(node + 0x12C);
    if (!pt_quad(model) || W(stk + 4) >= W(stk) || cnt > 4 || ((top | e) & 15)) { pt_many_close(&run); return flat ? __real_func_00101610(a0, node, model, mat) : __real_func_00101890(a0, node, model, mat); }
    pt_from(model);
    const float *S = (const float *)(uintptr_t)top, *K = (const float *)(uintptr_t)CAMROT, *P = (const float *)(uintptr_t)node;
    const float sx = pt_len(S), sy = pt_len(S + 4), *const Z = (const float *)(uintptr_t)W(node + 0x64), size = Z[0], tx = P[8], ty = P[9], tz = P[10];
    const float turn = flat ? 0.0f : F(W(node + 0x74) + 8), zero = 0.0f;
    const uint32_t same = flat ? W(node + 0x60) : 0;
    const uint32_t type = W(model + 0x14);
    float room[19], *const m = (float *)(((uintptr_t)room + 15) & ~(uintptr_t)15);   /* dc_mat4_x rounds its addresses down to 16, the SH-4 stack is less aligned */
    m[8] = m[9] = 0.0f; m[10] = 1.0f;
    for (int32_t i = 0; i < n; i++, e += 0xC0) {
        const float *E = (const float *)(uintptr_t)e;
        float s = (zero + E[0x14]) + size * E[0x10], up = s;
        if (flat) {
            if (!(same & 2)) up = (zero + E[0x16]) + Z[2] * E[0x12];
            if (!(same & 1)) s = (zero + E[0x15]) + Z[1] * E[0x11];
        }
        if (s == 0.0f && up == 0.0f) { if (!run.n) pt_begin(); continue; }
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
        if (flat) { m[0] = sx * s; m[1] = m[2] = (zero * sx) * s; m[4] = m[6] = (zero * sy) * up; m[5] = sy * up; }
        else {   /* scale, turn, scale: the products with the identity's zeros stay (signs of zero) */
            float si, co;
            pt_sincos((int32_t)turn + (int32_t)W(e + 0x60), &si, &co);
            const float zx = zero * sx, zy = zero * sy;
            m[0] = (sx * co + zy * si) * s; m[1] = (zx * co + sy * si) * s; m[2] = (zx * co + zy * si) * s;
            m[4] = (zy * co - sx * si) * s; m[5] = (sy * co - zx * si) * s; m[6] = (zy * co - zx * si) * s;
        }
        if (pt_behind(model, m)) { if (!run.n) pt_begin(); continue; }
        pt_look(P, E, model, type, cnt, fl, m, 0);
    }
    pt_to(node);
    return 0;
}

static inline int pt_gone(uint32_t model, const float *m) {   /* pt_behind for a matrix with PROJ in it */
    const float *v = (const float *)(uintptr_t)W(model + 0x18);
    const uint32_t type = W(model + 0x14), step = type == 2 ? 4 : type == 3 ? 8 : 6;
    for (int i = 0; i < 4; i++, v += step) if (!(((v[0] * m[3] + v[1] * m[7]) + v[2] * m[11]) + m[15] <= 0.0f)) return 0;
    return 1;
}
uint32_t __wrap_func_00101890(uint32_t a0, uint32_t node, uint32_t model, uint32_t mat) { return pt_facing(a0, node, model, mat, 0); }
uint32_t __wrap_func_00101610(uint32_t a0, uint32_t node, uint32_t model, uint32_t mat) { return pt_facing(a0, node, model, mat, 1); }
uint32_t __wrap_func_00101AB0(uint32_t a0, uint32_t node, uint32_t model, uint32_t mat) {
    const int32_t n = (int32_t)W(node + 0x128);
    if (n <= 0) { pt_to(node); return 0; }
    const uint32_t cnt = W(node + 0x84), fl = W(node + 0x88), stk = W(STACK), top = W(stk + 0xC), parts = W(node + 0x124);
    uint32_t e = W(node + 0x12C), at = ~0u;
    if (!pt_quad(model) || W(stk + 4) >= W(stk) || cnt > 4 || ((top | e | parts) & 15)) { pt_many_close(&run); return __real_func_00101AB0(a0, node, model, mat); }
    pt_from(model);
    const float *P = (const float *)(uintptr_t)node;
    const uint32_t type = W(model + 0x14);
    float room[51], *const A = (float *)(((uintptr_t)room + 15) & ~(uintptr_t)15), *const N = A + 16, *const m = A + 32;
#define AD(x) ((uint32_t)(uintptr_t)(x))
    dc_mat4_x(AD(A), PROJ, CAMROT); dc_mat4_x(AD(A), AD(A), top);
    for (int32_t i = 0; i < n; i++, e += 0xC0) {
        const float *E = (const float *)(uintptr_t)e;
        const uint32_t part = W(e + 0x64);
        __builtin_prefetch(E + 0x30); __builtin_prefetch(E + 0x38); __builtin_prefetch(E + 0x40); __builtin_prefetch(E + 0x48); __builtin_prefetch(E + 0x50); __builtin_prefetch(E + 0x58);
        if (part != at) {   /* the move by node+0x20 in front of the part's matrix */
            const float *q = (const float *)(uintptr_t)(parts + (part << 6));
            at = part;
            for (int j = 0; j < 16; j += 4) { const float w = q[j + 3]; N[j] = q[j] + P[8] * w; N[j + 1] = q[j + 1] + P[9] * w; N[j + 2] = q[j + 2] + P[10] * w; N[j + 3] = w; }
        }
        dc_mat4_x(AD(m), e, AD(N)); dc_mat4_x(AD(m), AD(A), AD(m));
        __asm__ __volatile__("" : : : "memory");   /* written behind the compiler's back */
        if (pt_gone(model, m)) { if (!run.n) pt_begin(); continue; }
        pt_look(P, E, model, type, cnt, fl, m, 1);
    }
#undef AD
    pt_to(node);
    return 0;
}

/* ---- update ---- */
#define SI(a) (*(volatile int32_t *)(uintptr_t)(a))
#define FP(a) ((float *)(uintptr_t)(a))
static inline float pt_div(float a, float b) {   /* EE: a zero divisor gives the largest number (dc_ee_divf) */
    if (__builtin_expect(b == 0.0f, 0)) return __builtin_signbit(a) != __builtin_signbit(b) ? -__FLT_MAX__ : __FLT_MAX__;
    return a / b;
}
static inline void pt_delete(uint32_t n) { ((pt_fn)mips_resolve(W(W(n) + 8)))(n, 1, REST); }
/* a track of keys {time, -, -, -, value V4, step V4, step of the step V4}; k = the current key */
static inline const float *pt_key(uint32_t keys, uint32_t k) { return FP(keys + (k << 6)); }

/* A node is 11 lines, its arrays and keys ~8 more, and most of them have left the cache since the last update: a step waited as long as it calculated (Phoenix: 241
 * steps, 0.66 of 1.37 ms). So each line is asked for some work ahead of its use, the first ones of the next node of the list while this one is finished. */
#define PT_AHEAD(a) __builtin_prefetch((const void *)(uintptr_t)(a))
static void pt_step(uint32_t n, const int32_t age) {
    float *p = FP(n);
    PT_AHEAD(n + 0x40);
    const int32_t parts = SI(n + 0x11C);
    p[8] += p[12]; p[9] += p[13]; p[10] += p[14];
    p[12] += p[16]; p[13] += p[17];
    const float vz = p[14] + p[18];
    PT_AHEAD(n + 0x60);
    p[14] = vz;
    if (vz < 0.0f) { p[14] = 0.0f; p[16] = p[20]; p[17] = p[21]; p[18] = p[22]; }
    if (parts > 0) {
        float *size = FP(W(n + 0x64)), *dsize = FP(W(n + 0x68)), *rot = FP(W(n + 0x74)), *drot = FP(W(n + 0x78));
        uint32_t *si = (uint32_t *)(uintptr_t)W(n + 0x6C), *ri = (uint32_t *)(uintptr_t)W(n + 0x7C);
        const uint32_t *sk = (const uint32_t *)(uintptr_t)W(n + 0x70), *rk = (const uint32_t *)(uintptr_t)W(n + 0x80);
        for (int32_t i = 0; i < parts; i++, size += 4, dsize += 4, rot += 4, drot += 4) {
            const float *k = pt_key(sk[i], si[i]);
            PT_AHEAD(dsize);
            if (age < *(const int32_t *)k) for (int c = 0; c < 4; c++) { size[c] += dsize[c]; dsize[c] += k[12 + c]; }
            else { si[i]++; k += 16; for (int c = 0; c < 4; c++) { size[c] = k[4 + c]; dsize[c] = k[8 + c]; } }
            k = pt_key(rk[i], ri[i]);
            PT_AHEAD(drot);
            if (!(age < *(const int32_t *)k)) { ri[i]++; k += 16; }
            for (int c = 0; c < 3; c++) { rot[c] += drot[c]; drot[c] += k[12 + c]; }
        }
    }
    const int two = W(n + 4) == 2;
    PT_AHEAD(n + 0xA0);
    if (two || FP(W(n + 0x124))[0] != 1.0f) {
        for (int32_t i = 0; i < (two ? parts : 1); i++) {
            const uint32_t m = W(n + 0x124) + 64 * i;
            float *f = FP(m);
            for (int c = 0; c < 16; c++) f[c] = c % 5 ? 0.0f : 1.0f;
            if (!two) break;
            const float *r = FP(W(n + 0x74) + 16 * i), *s = FP(W(n + 0x64) + 16 * i);
            const uint32_t fl = W(n + 0x60);
            func_005187D0(m, m, (uint32_t)(int32_t)r[0], (uint32_t)(int32_t)r[1], (uint32_t)(int32_t)r[2]);
            __wrap_func_00518850(m, m, s[fl & 1 ? 0 : 1], s[fl & 2 ? 0 : 2], s[fl & 4 ? 0 : 3]);
        }
    }
    const float *k = pt_key(W(n + 0xB4), W(n + 0xB0));
    const uint32_t nx = W(n + 0x13C) ?: n;   /* (never address 0: that is the ROM, a slow read) */
    PT_AHEAD(n + 0xC0);
    if (age < *(const int32_t *)k) for (int c = 0; c < 4; c++) { p[0x24 + c] += p[0x28 + c]; p[0x28 + c] += k[12 + c]; }
    else { W(n + 0xB0) = W(n + 0xB0) + 1; k += 16; for (int c = 0; c < 4; c++) { p[0x24 + c] = k[4 + c]; p[0x28 + c] = k[8 + c]; } }
    PT_AHEAD(nx + 0x100);
    if (W(n + 0x114)) {   /* texture frames: floor of a running phase */
        for (int c = 0; c < 3; c++) p[0x40 + c] += p[0x34 + c];
        p[0x30] = p[0x3C] * pt_floor(p[0x40] * p[0x38]);
        p[0x31] = p[0x3D] * pt_floor(p[0x41] * p[0x39]);
    } else {
        k = pt_key(W(n + 0x110), W(n + 0x118));
        PT_AHEAD(n + 0xE0);
        if (!(age < *(const int32_t *)k)) { W(n + 0x118) = W(n + 0x118) + 1; k += 16; p[0x34] = k[8]; p[0x35] = k[9]; }
        for (int c = 0; c < 3; c++) { p[0x30 + c] += p[0x34 + c]; p[0x34 + c] += k[12 + c]; }
    }
    PT_AHEAD(nx + 0x20);
}

/* node+0x5C, a word the game does not use: the steps the node is behind; top bit: the rest of its set-up as well */
#define LATE(n) W((n) + 0x5C)
#define UNBORN 0x80000000u
static void pt_settle(uint32_t fx, uint32_t n) {
    const uint32_t late = LATE(n);
    if (!late) return;
    LATE(n) = 0;
    const int32_t now = SI(n + 0xC);
    if (late & UNBORN) dc_emit_now(n, W(fx + 0x10) + W(n + 0x144) * 0xBE0u);
    for (int32_t age = now - (int32_t)(late & ~UNBORN); age < now; age++) pt_step(n, age);
}
uint32_t __wrap_func_00101E20(uint32_t fx) {   /* the draw of an effect */
    for (uint32_t n = W(fx + 0x14); n; n = W(n + 0x13C)) pt_settle(fx, n);
    run_fx = fx;
    const uint32_t r = __real_func_00101E20(fx);
    run_fx = 0;
    return r;
}

uint32_t __wrap_func_001054A0(uint32_t fx, uint32_t a1, uint32_t a2, uint32_t rate) {
    int32_t count = 0;
    uint32_t alive = 0, active = 0;
    const float r = (float)(int32_t)rate;
    W(0x00870A24u) = rate; F(0x00870A28u) = r; F(0x00870A2Cu) = pt_div(1.0f, r);
    for (uint32_t n = W(fx + 0x14), next; n; n = next, count++) {
        next = W(n + 0x13C);
        PT_AHEAD((next ?: n) + 0x120);
        const int32_t life = SI(n + 0x10);
        if (life) LATE(n) = LATE(n) + 1;
        const int32_t age = SI(n + 0xC) + 1;
        SI(n + 0xC) = age;
        if (age < life) continue;
        const uint32_t heads = W(fx + 0x18), prev = W(n + 0x140), nx = W(n + 0x13C);   /* out of the list and of its emitter's head */
        if (heads) {
            const uint32_t e = W(n + 0x144), h = heads + 4 * e;
            if (W(h) == n) W(h) = prev && W(prev + 0x144) == e ? prev : 0;
        }
        if (nx) W(nx + 0x140) = prev;
        if (prev) W(prev + 0x13C) = W(n + 0x13C); else W(fx + 0x14) = nx;
        pt_delete(n);
    }
    if (!(W(fx + 0x1C) & 8)) for (int32_t i = 0; i < SI(fx + 0xC); i++) {
        const uint32_t off = (uint32_t)i * 0xBE0u;
        uint32_t e = W(fx + 0x10);
        if (!e) break;
        e += off;
        const int32_t t = SI(fx + 4), end = SI(e + 0x10), start = SI(e + 0xC);
        if (t < end) alive = 1;
        if ((t < start || t >= end) && SI(fx + 8) >= 0) continue;
        active = 1;
        float f = F(e + 0x264);
        const int32_t keys = SI(e + 0x18), per = SI(e + 0x14);
        if (keys > 0) {
            int32_t u = per ? (t - start) % per : t - start;
            for (int32_t k = 0; k < keys; k++) {
                const uint32_t q = e + 16 * k;
                const int32_t len = SI(q + 0x1C);
                if (u < len) {
                    const float a = (float)u, b = (float)(int32_t)((uint32_t)u * (uint32_t)(u + 1));
                    f = f * (((0.0f + F(q + 0x20)) + a * F(q + 0x24)) + 0.5f * (F(q + 0x28) * b));
                    break;
                }
                u -= len;
            }
        }
        const int32_t whole = (int32_t)f;
        int32_t born = (int32_t)pt_div(f, (float)(int32_t)rate);
        if (!born && whole > 0) { const int32_t q = (int32_t)rate / whole; if ((q ? t % q : t) == 0) born = 1; }
        if (!born && !(W(fx + 0x1C) & 0x80)) born = 1;
        if (born <= 0) continue;                      /* (before the count below: it reads every node of the effect) */
        int32_t have = 0;
        for (uint32_t n = W(fx + 0x14), id = W(e); n; n = W(n + 0x13C)) have += W(n + 0x130) == id;
        int32_t left = SI(e + 0x274) - have;
        if (left <= 0) continue;
        for (int32_t k = 0; k < born; k++) {
            uint32_t n = func_000D6BD0(0x150);
            if (n) n = func_00104DB0(n);
            if (!n) continue;
            func_00104E30(n, W(fx + 0x10) + off, REST);
            if (!W(n + 0x148)) { pt_delete(n); continue; }
            W(fx + 0x1C) = W(fx + 0x1C) | 0x80;
            W(n + 0x130) = W(W(fx + 0x10) + off);
            LATE(n) = dc_emit_late(n, W(fx + 0x10) + off, a1, a2) ? UNBORN : 0;
            W(n + 0x144) = i;
            func_001053F0(fx, n);
            count++;
            if (--left <= 0) break;
        }
    }
    const int32_t t = SI(fx + 4) + 1, last = SI(fx + 8);
    SI(fx + 4) = t;
    if (last >= 0 && t >= last) {
        if (W(fx + 0x10)) for (uint32_t n = W(fx + 0x14); n; n = W(n + 0x13C)) if (LATE(n) & UNBORN) pt_settle(fx, n);   /* needs the emitters */
        if (W(fx + 0x10)) func_000D6C10(W(fx + 0x10));
        if (W(fx + 0x18)) func_000D6C10(W(fx + 0x18));
        W(fx + 0x10) = 0; W(fx + 0x18) = 0; W(fx + 0xC) = 0;
    }
    return alive || active || count > 0;
}
