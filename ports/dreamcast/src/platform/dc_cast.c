/* Native, exact replacements of the narrow-phase drivers of the physics (ld --wrap, Makefile GAME_WRAPS); host test
 * tests/asm_c/test_cast.sh against bin2asm + mips2c of the originals.
 * 0x5826C0 (body a, body b, input, collector, start collector): linear cast of one shape pair: the closest points now, then
 *   steps along the path until the distance is small enough.
 * Body: +0 shape, +4 key, +8 motion (columns, translation at +0x30), +0xC parent. Contact: position, normal, distance.
 * Float ops in the translation's order (-ffp-contract=off for this object). */
#include <stdint.h>
#include <string.h>
#include <math.h>

void *mips_resolve(uint32_t);
uint32_t func_00630FE0(uint32_t, uint32_t, uint32_t, uint32_t);
typedef uint32_t __attribute__((may_alias)) kc_w;
typedef uint32_t (*kc_fn)(uint32_t, uint32_t, uint32_t, uint32_t);
#define A32(p) ((uint32_t)(uintptr_t)(p))
#define PF(a) ((const float *)(uintptr_t)(a))
#define W(a) (*(const uint32_t *)(uintptr_t)(a))
/* a computed call: a word >= 0x40000000 is the linked function itself (src/game/asm_c/ic.h) */
static inline __attribute__((always_inline)) void *kc_to(uint32_t a) {
    return __builtin_expect((int32_t)(a << 1 | a) < 0, 1) ? (void *)(uintptr_t)a : mips_resolve(a);
}
#define VF(o, slot) ((kc_fn)kc_to(W(W(o) + (slot))))
#ifdef __sh__
#define KC_BUF
#else
#define KC_BUF static   /* 32-bit addresses in the host test */
#endif
#define KC_BIG 0x7F7FFFEEu
typedef struct { float pos[4], n[4]; uint32_t a, b; } kc_ev;                       /* n[3]: the distance */
typedef struct { uint32_t vt, early; uint8_t hit, r_[7]; float pos[4], n[4]; } kc_near;   /* the nearest contact */
typedef struct { uint32_t shape, key, motion, parent; uint32_t m[44]; } kc_body;
typedef struct { uint32_t disp; float tol; uint32_t w[18]; } kc_in;

static inline __attribute__((always_inline)) float kc_div(float a, float b) {   /* mips2c dc_ee_divf */
    uint32_t ua, ub; float q;
    memcpy(&ub, &b, 4);
    if (!(ub & 0x7F800000u)) { memcpy(&ua, &a, 4); ua = ((ua ^ ub) & 0x80000000u) | 0x7F7FFFFFu; memcpy(&q, &ua, 4); return q; }
    q = a / b; memcpy(&ua, &q, 4);
    if ((ua & 0x7F800000u) == 0x7F800000u) { ua = (ua & 0x80000000u) | 0x7F7FFFFFu; memcpy(&q, &ua, 4); }
    return q;
}
static inline __attribute__((always_inline)) void kc_clear(kc_near *c) {
    const uint32_t big = KC_BIG;
    c->early = big; c->hit = 0; memcpy(&c->n[3], &big, 4);
}
static void kc_words(void *d_, uint32_t s, int n) {
    kc_w *d = d_; const kc_w *q = (const kc_w *)(uintptr_t)s;
    do *d++ = *q++; while (--n);
}

uint32_t __wrap_func_005826C0(uint32_t a, uint32_t b, uint32_t in, uint32_t coll, uint32_t start) {
    KC_BUF kc_near c __attribute__((aligned(16)));
    KC_BUF kc_in i2 __attribute__((aligned(16)));
    KC_BUF kc_ev ev __attribute__((aligned(16)));
    const uint32_t disp = W(in);
    c.vt = 0x0085F0F0u; kc_clear(&c);
    kc_words(&i2, in, 5);
    kc_words(&i2.w[6], in + 0x20, 12);
    i2.tol = PF(in)[25] + i2.tol;
    const uint32_t row = *(const uint8_t *)(uintptr_t)(W(W(b) + 0xC) + (W(W(a) + 0xC) << 5) + disp + 416);
    const kc_fn fn = (kc_fn)kc_to(W(row * 20 + disp + 2472));
    fn(a, b, A32(&i2), A32(&c));
    if (!c.hit) return 0;
    kc_words(&ev, A32(c.pos), 8);
    ev.a = a; ev.b = b;
    if (c.n[3] < PF(in)[1] && start) VF(start, 0xC)(start, A32(&ev), 0, 0);
    const float *path = PF(in + 0x50), dist = c.n[3];
    float proj = (c.n[0] * path[0] + c.n[1] * path[1]) + c.n[2] * path[2];
    const float end = dist + proj;
    if (!(end <= 0.0f)) return 0;
    if (!(proj + PF(in)[24] < 0.0f)) return 0;
    if (dist <= PF(W(in + 0x68))[0]) {   /* they touch at the start */
        if (!(dist <= 0.0f) && !(dist <= (dist - end) * PF(coll)[1])) return 0;
        ev.n[3] = 0.0f;
        VF(coll, 0xC)(coll, A32(&ev), 0, 0);
        return 0;
    }
    KC_BUF kc_body body __attribute__((aligned(16)));
    float t = kc_div(dist, dist - end);
    c.early = KC_BIG;
    kc_words(body.m, W(a + 8), 44);
    body.shape = W(a); body.key = 0xFFFFFFFFu; body.motion = A32(body.m); body.parent = a;
    for (int32_t n = (int32_t)W(W(in + 0x68) + 4) - 1; n >= 0; n--) {
        kc_clear(&c);
        const float *o = PF(W(a + 8) + 0x30);
        float *m = (float *)(void *)(body.m + 12);
        const float x = o[0] + t * path[0], y = o[1] + t * path[1], z = o[2] + t * path[2], w = o[3] + t * path[3];
        m[0] = x; m[1] = y; m[2] = z; m[3] = w;
        fn(A32(&body), b, A32(&i2), A32(&c));
        if (!c.hit) return 0;
        kc_words(&ev, A32(c.pos), 7);
        ev.n[3] = t;
        proj = (c.n[0] * path[0] + c.n[1] * path[1]) + c.n[2] * path[2];
        if (!(proj < 0.0f)) return 0;
        const float v = -proj, d = c.n[3];
        if (!(d + v * t <= v)) return 0;
        t = t + kc_div(d, v);
        if (!(t <= PF(coll)[1])) return 0;
        if (d <= PF(W(in + 0x68))[0]) break;
    }
    VF(coll, 0xC)(coll, A32(&ev), 0, 0);
    return 0;
}

/* 0x54A410 / 0x54A4D0: enter / leave of the world's lock (one thread: its number is always 1): +0 owner (-15 free, -47 no
 * lock), +4 depth, +6 a bit for each entry */
uint32_t __wrap_func_0054A410(uint32_t l) {
    int32_t *o = (int32_t *)(uintptr_t)l;
    int16_t *h = (int16_t *)(uintptr_t)l;
    if (*o == -47) return 0;
    h[3] = (int16_t)(h[3] << 1 | 1);
    h[2]++;
    if (*o == -15) *o = 1;
    return 1;
}
uint32_t __wrap_func_0054A4D0(uint32_t l) {
    int32_t *o = (int32_t *)(uintptr_t)l;
    int16_t *h = (int16_t *)(uintptr_t)l;
    if (*o == -47) return 0;
    h[3] = (int16_t)((uint16_t)h[3] >> 1);
    if (!--h[2]) *o = -15;
    return 0;
}
/* 0x59AF10 (capsule, codes, n, out): the points of the capsule's surface that 0x59AC20 numbered: bits 0-3 the step on the
 * quarter circle, 4 which axis leads, 5 / 6 the signs, 7 the end; the number in the fourth word */
uint32_t __wrap_func_0059AF10(uint32_t s_, uint32_t codes, uint32_t n_, uint32_t out) {
    const float *s = PF(s_);
    const uint16_t *c_ = (const uint16_t *)(uintptr_t)codes;
    float *o = (float *)(uintptr_t)out;
    for (int32_t n = (int32_t)n_ - 1; n >= 0; n--, o += 4) {
        const uint32_t c = *c_++;
        float u = ((float)(int32_t)(c & 15) + 0.5f) * PF(0x00772350u)[0], v = sqrtf(fabsf(1.0f - u * u));
        if (!(c & 0x10)) { const float w = u; u = v; v = w; }
        if (!(c & 0x40)) u = -u;
        if (!(c & 0x20)) v = -v;
        const float *e = s + (c & 0x80 ? 8 : 12), r = s[5];
        for (int i = 0; i < 3; i++) o[i] = e[i] + (v * s[16 + i] + u * s[20 + i]) * r;
        ((kc_w *)o)[3] = c;
    }
    return 0;
}
/* 0x595A50 (capsule, matrix, box, tolerance): the box around a capsule */
uint32_t __wrap_func_00595A50(uint32_t s_, uint32_t m_, uint32_t box, float tol) {
    const float *p = PF(s_ + 0x20), *m = PF(m_), r = tol + PF(s_)[4];
    const float ax = p[0], ay = p[1], az = p[2], bx = p[4], by = p[5], bz = p[6];
    float *o = (float *)(uintptr_t)box;
    for (int i = 0; i < 3; i++, m++, o++) {
        const float t = m[12], a = t + ((ax * m[0] + ay * m[4]) + az * m[8]), b = t + ((bx * m[0] + by * m[4]) + bz * m[8]);
        o[0] = (a < b ? a : b) - r;
        o[4] = (a <= b ? b : a) + r;
    }
    o[0] = 0.0f - r; o[4] = 0.0f + r;
    return 0;
}

/* 0x594AF0 (box shape, matrix, box, tolerance): the box around a turned box */
uint32_t __wrap_func_00594AF0(uint32_t s_, uint32_t m_, uint32_t box, float tol) {
    const float *h = PF(s_ + 0x20), *m = PF(m_), r = tol + PF(s_)[4], x = h[0], y = h[1], z = h[2];
    float *o = (float *)(uintptr_t)box;
    for (int i = 0; i < 4; i++, m++, o++) {
        const float e = (fabsf(x * m[0]) + fabsf(y * m[4])) + (fabsf(z * m[8]) + r), t = m[12];
        o[0] = -e + t;
        o[4] = e + t;
    }
    return 0;
}

/* Box queries on a MOPP tree. Code: +0x10 offset, +0x1C scale, +0x20 bytes. 0x631CE0 (machine, code, box, array): the box in
 * the tree's units, then the walk 0x630FE0. 0x592350 (tree shape, box, array): the box is cut to
 * the tree's own first (its twin 0x5924C0: src/game/asm_c/hk_moppbox_005924C0.cpp). */
uint32_t __wrap_func_00631CE0(uint32_t vm, uint32_t code, uint32_t box, uint32_t arr) {
    KC_BUF int32_t q[14] __attribute__((aligned(16)));
    int32_t *v = (int32_t *)(uintptr_t)vm;
    const float *c = PF(code + 0x10), *b = PF(box), k = c[3];
    const uint32_t bytes = W(code + 0x20);
    v[12] = (int32_t)code; v[0] = (int32_t)arr;
    for (int i = 0; i < 3; i++) {
        const float o = c[i];
        const int32_t lo = (int32_t)(k * (b[i] - o)) - 1, hi = (int32_t)(k * (b[4 + i] - o)) + 1;
        v[8 + i] = lo; v[4 + i] = hi;
        q[4 + i] = lo >> 16; q[i] = (hi >> 16) + 1;
    }
    q[8] = 0; q[9] = 0; q[10] = 0; q[11] = 0; q[12] = 0; q[13] = 0;
    v[13] = *(const uint8_t *)(uintptr_t)bytes == 13 ? -1 : 0;
    return func_00630FE0(vm, A32(q), bytes, 0);
}
uint32_t __wrap_func_00592350(uint32_t s, uint32_t box, uint32_t arr) {
    const float *c = PF(s + 0x20), *b = PF(box);
    KC_BUF int32_t vm[16] __attribute__((aligned(16)));
    KC_BUF float cut[8] __attribute__((aligned(16)));
    const float e = kc_div(16777216.0f, c[3]);
    for (int i = 0; i < 3; i++) {
        const float lo = c[i], hi = lo + e, l = b[i], h = b[4 + i];
        cut[i] = lo <= l ? l : lo;
        cut[4 + i] = hi < h ? hi : h;
    }
    return __wrap_func_00631CE0(A32(vm), W(s + 0x10), A32(cut), arr);
}

/* Phantom of the player's proxy: +0x80 / +0x84 listeners, +0x150 / +0x154 the bodies in its box (agent, body). 0x5D97D0 (phantom, body): a body has left the box; 0x5DAAB0 (-, pair): tells the phantoms of a pair. */
uint32_t __wrap_func_005D97D0(uint32_t ph, uint32_t body) {
    if (!W(body)) return 0;
    int32_t i = (int32_t)W(ph + 0x154) - 1;
    for (uint32_t e = W(ph + 0x150) + 8 * (uint32_t)i; i >= 0 && W(e + 4) != body; i--) e -= 8;
    KC_BUF struct { uint32_t ph, body; uint8_t was, r_[3]; } ev;
    ev.ph = ph; ev.body = body; ev.was = i >= 0;
    for (int32_t n = (int32_t)W(ph + 0x84) - 1; n >= 0; n--) {
        const uint32_t l = W(W(ph + 0x80) + 4 * (uint32_t)n);
        if (l) VF(l, 0xC)(l, A32(&ev), 0, 0);
    }
    if (i < 0) return 0;
    const uint32_t ag = W(W(ph + 0x150) + 8 * (uint32_t)i);
    if (ag) {
        KC_BUF struct { uint32_t vt; uint16_t size, refs; uint32_t r_[10]; } gone __attribute__((aligned(16)));
        gone.vt = 0x0085FEA0u; gone.refs = 1;
        VF(ag, 0x24)(ag, A32(&gone), 0, 0);
    }
    const uint32_t n = W(ph + 0x154) - 1, a = W(ph + 0x150);
    *(uint32_t *)(uintptr_t)(ph + 0x154) = n;
    kc_words((void *)(uintptr_t)(a + 8 * (uint32_t)i), a + 8 * n, 2);
    return 0;
}
#define S8(a) ((uint32_t)(int32_t)*(const int8_t *)(uintptr_t)(a))
uint32_t __wrap_func_005DAAB0(uint32_t me, uint32_t pair) {
    (void)me;
    for (uint32_t k = 0; k < 8; k += 4) {
        const uint32_t p = W(pair + k);
        if (S8(p + 4) != 2) continue;
        const uint32_t o = W(pair + 4 - k), b = p + S8(p + 5), t = b + S8(b + 16);
        VF(t, 0x2C)(t, o + S8(o + 5), 0, 0);
    }
    return 0;
}

/* Transforms: 0x54F760 / 0x54F7E0 (out, matrix, vector) turn by the matrix / its transpose; 0x1F1450 (out, m) copies a game
 * matrix with 0 0 0 1 as its fourth components; 0x1F9C50 (out, m, i) takes row i as a vector object; 0x54EDA0 (matrix, state)
 * sets a body's motion state: matrix, both rotations, both centres of mass, no change of angle. */
uint32_t __wrap_func_0054F760(uint32_t out, uint32_t m_, uint32_t v_) {
    const float *m = PF(m_), *v = PF(v_), x = v[0], y = v[1], z = v[2];
    float *o = (float *)(uintptr_t)out;
    for (int i = 0; i < 3; i++, m++) *o++ = (x * m[0] + y * m[4]) + z * m[8];
    *(kc_w *)o = 0;
    return 0;
}
uint32_t __wrap_func_0054F7E0(uint32_t out, uint32_t m_, uint32_t v_) {
    const float *m = PF(m_), *v = PF(v_), x = v[0], y = v[1], z = v[2];
    float *o = (float *)(uintptr_t)out;
    for (int i = 0; i < 3; i++, m += 4) *o++ = (x * m[0] + y * m[1]) + z * m[2];
    *(kc_w *)o = 0;
    return 0;
}
uint32_t __wrap_func_001F1450(uint32_t out, uint32_t m) {
    kc_w *d = (kc_w *)(uintptr_t)out;
    const kc_w *s = (const kc_w *)(uintptr_t)m;
    for (int i = 0; i < 4; i++, d += 4, s += 4) {
        const uint32_t x = s[0], y = s[1], z = s[2];
        d[0] = x; d[1] = y; d[2] = z; d[3] = i == 3 ? 0x3F800000u : 0;
    }
    return out + 48;
}
uint32_t __wrap_func_001F9C50(uint32_t out, uint32_t m, uint32_t i) {
    kc_w *d = (kc_w *)(uintptr_t)out;
    const kc_w *s = (const kc_w *)(uintptr_t)(m + (i << 4));
    const uint32_t x = s[0], y = s[1], z = s[2];
    d[0] = x; d[1] = y; d[2] = z; d[3] = 0x0084A2C0u;
    return 0;
}
uint32_t func_0054DAB0(uint32_t, uint32_t);
uint32_t __wrap_func_0054EDA0(uint32_t m_, uint32_t st) {
    KC_BUF float q[4] __attribute__((aligned(16)));
    const float *m = PF(m_);
    float *s = (float *)(uintptr_t)st;
    s[36] = 0.0f; s[37] = 0.0f; s[38] = 0.0f; s[39] = 0.0f;
    func_0054DAB0(A32(q), m_);
    kc_words(s, m_, 16);
    kc_words(s + 24, A32(q), 4);
    kc_words(s + 28, A32(q), 4);
    const float x = s[32], y = s[33], z = s[34];
    for (int i = 0; i < 3; i++) {
        const float c = m[12 + i] + ((x * m[i] + y * m[4 + i]) + z * m[8 + i]);
        s[16 + i] = c; s[20 + i] = c;
    }
    s[23] = 0.0f;
    return 0;
}
/* 0x59E640 (triangle, codes, n, out): corners by number: 0-2, 3-5 with the extrusion (+0x50); the number in the fourth word */
uint32_t __wrap_func_0059E640(uint32_t t_, uint32_t codes, uint32_t n_, uint32_t out) {
    const float *x = PF(t_ + 0x50);
    const uint16_t *c_ = (const uint16_t *)(uintptr_t)codes;
    float *o = (float *)(uintptr_t)out;
    for (int32_t n = (int32_t)n_ - 1; n >= 0; n--, o += 4) {
        const uint32_t c = *c_++;
        const float *p = PF(t_ + 0x20 + 16 * W(0x008A47E0u + 4 * c)), k = PF(0x007726D0u)[c];
        const float a = p[0] + k * x[0], b = p[1] + k * x[1], d = p[2] + k * x[2];
        o[0] = a; o[1] = b; o[2] = d;
        ((kc_w *)o)[3] = c;
    }
    return 0;
}
/* 0x1EFF10 (-> +0x20 list, x): is x in the list (+0x74 entries of 16 bytes, +0x78 their number) */
uint32_t __wrap_func_001EFF10(uint32_t o, uint32_t x) {
    const uint32_t l = W(o + 0x20);
    const uint32_t *e = (const uint32_t *)(uintptr_t)W(l + 0x74);
    for (int32_t n = (int32_t)W(l + 0x78); n > 0; n--, e += 4) if (*e == x) return 1;
    return 0;
}
