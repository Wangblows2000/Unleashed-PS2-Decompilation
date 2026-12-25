/* Native, exact replacements of the narrow-phase drivers of the physics (ld --wrap, Makefile GAME_WRAPS); host test
 * tests/asm_c/test_cast.sh against bin2asm + mips2c of the originals.
 * 0x5826C0 (body a, body b, input, collector, start collector): linear cast of one shape pair: the closest points now, then
 *   steps along the path until the distance is small enough.
 * 0x568BE0 (body a, body b, input, collector): closest points of a convex shape and a triangle.
 * 0x55C830 (body a, body b, input, collector, start collector): linear cast against a shape with many children: the children in
 *   the box of the whole path, each one through the filter and the pair's own cast.
 * 0x58E520 (mesh, index, buffer): one triangle of a mesh as a triangle shape.
 * Body: +0 shape, +4 key, +8 motion (columns, translation at +0x30), +0xC parent. Contact: position, normal, distance.
 * The originals write their timers only into a monitor stream with room; the game has none (as in 0x636AB0).
 * Float ops in the translation's order (-ffp-contract=off for this object). */
#include <stdint.h>
#include <string.h>
#include <math.h>

void *mips_resolve(uint32_t);
void mips_trap_insn(const char *, const char *);
uint32_t func_0054D210(uint32_t, uint32_t, uint32_t);
uint32_t func_006220A0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_00622470(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_00552AF0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_005DA130(uint32_t, uint32_t);
uint32_t func_00630FE0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0061EFE0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef uint32_t __attribute__((may_alias)) kc_w;
typedef uint32_t (*kc_fn)(uint32_t, uint32_t, uint32_t, uint32_t);
#define A32(p) ((uint32_t)(uintptr_t)(p))
#define PF(a) ((const float *)(uintptr_t)(a))
#define W(a) (*(const uint32_t *)(uintptr_t)(a))
#define VF(o, slot) ((kc_fn)mips_resolve(W(W(o) + (slot))))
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
    const kc_fn fn = (kc_fn)mips_resolve(W(row * 20 + disp + 2472));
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

uint32_t __wrap_func_0055C830(uint32_t a, uint32_t b, uint32_t in, uint32_t coll, uint32_t start) {
    KC_BUF float m[16] __attribute__((aligned(16)));
    KC_BUF float box[8] __attribute__((aligned(16)));
    KC_BUF uint32_t buf[128] __attribute__((aligned(16)));   /* the child's shape */
    KC_BUF struct { uint32_t p, n, cap, in[128]; } keys;     /* hkInplaceArray */
    KC_BUF uint32_t body[4] __attribute__((aligned(16)));
    KC_BUF volatile int8_t ok;
    const uint32_t mon = W(0x00872F68u), sa = W(a), sb = W(b);
    if (W(mon + 4) < W(mon + 0xC)) mips_trap_insn("mfc0", "func_0055C830");
    func_0054D210(A32(m), W(b + 8), W(a + 8));
    ((uint32_t (*)(uint32_t, uint32_t, uint32_t, float))mips_resolve(W(W(sa) + 0x24)))(sa, A32(m), A32(box), PF(in)[1]);
    {   /* the path in b's space (0x54F7E0) stretches the box */
        const float *t = PF(W(b + 8)), *q = PF(in + 0x50), x = q[0], y = q[1], z = q[2];
        for (int i = 0; i < 4; i++, t += 4) {
            const float v = i == 3 ? 0.0f : (x * t[0] + y * t[1]) + z * t[2];
            box[i] = box[i] + (0.0f < v ? 0.0f : v);
            box[4 + i] = box[4 + i] + (0.0f <= v ? v : 0.0f);
        }
    }
    keys.p = A32(keys.in); keys.n = 0; keys.cap = 0x80000080u;
    VF(sb, 0x30)(sb, A32(box), A32(&keys), 0);
    const uint32_t row = W(sa + 0xC) << 5, *k = (const uint32_t *)(uintptr_t)keys.p, *const e = k + keys.n;
    body[2] = W(b + 8); body[3] = b;
    const uint32_t cont = VF(sb, 0x1C)(sb, 0, 0, 0);
    for (; k != e; k++) {
        const uint32_t flt = W(in + 8);
        ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))mips_resolve(W(W(flt) + 8)))(A32(&ok), flt, in, a, b, cont, *k);
        if (!ok) continue;
        const uint32_t ch = VF(cont, 0x1C)(cont, *k, A32(buf), 0), disp = W(in);
        body[0] = ch; body[1] = *k;
        const uint32_t j = *(const uint8_t *)(uintptr_t)(W(ch + 0xC) + row + disp + 416);
        ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))mips_resolve(W(j * 20 + disp + 2476)))(a, A32(body), in, coll, start);
    }
    if (!(keys.cap & 0x80000000u)) func_00552AF0(W(0x00872F58u), keys.p, (keys.cap & 0x3FFFFFFFu) << 2, 22);
    return 0;
}

uint32_t __wrap_func_00568BE0(uint32_t a, uint32_t b, uint32_t in, uint32_t coll) {
    KC_BUF struct { int32_t na, nb, ma, mb, fixed, changed, r_[2]; float va[16], a2[16], wb[16], vb[16], n[4], e[4], x_[16]; } s __attribute__((aligned(16)));
    KC_BUF float m[16] __attribute__((aligned(16)));
    KC_BUF float pl[4] __attribute__((aligned(16)));
    KC_BUF union { uint8_t b[12]; uint16_t h[6]; } c __attribute__((aligned(4)));
    const uint32_t mon = W(0x00872F68u);
    if (W(mon + 4) < W(mon + 0xC)) mips_trap_insn("mfc0", "func_00568BE0");
    func_0054D210(A32(m), W(a + 8), W(b + 8));
    const uint32_t sa = W(a), sb = W(b);
    (W(sb + 0xC) == 5 ? func_006220A0 : func_00622470)(A32(&c), sa, sb, A32(m));
    s.na = c.b[8]; s.nb = c.b[9]; s.ma = c.b[10] & 15; s.mb = c.b[10] >> 4; s.fixed = 0; s.changed = 0;
    VF(sa, 0x3C)(sa, A32(&c), (uint32_t)s.na, A32(s.va));
    VF(sb, 0x3C)(sb, A32(&c.h[s.na]), (uint32_t)s.nb, A32(s.vb));
    if (func_0061EFE0(A32(&s), sa, sb, A32(m), A32(pl))) return 0;
    const float nx = pl[0], ny = pl[1], nz = pl[2], ra = PF(sa)[4];   /* 0x620900 */
    float px, py, pz;
    if (s.na == 1) { px = s.va[0]; py = s.va[1]; pz = s.va[2]; }
    else if (s.nb == 1) { px = s.wb[0] + pl[3] * nx; py = s.wb[1] + pl[3] * ny; pz = s.wb[2] + pl[3] * nz; }
    else { px = s.e[0]; py = s.e[1]; pz = s.e[2]; }
    const float d = (pl[3] - ra) - PF(sb)[4];
    if (!(d < PF(in)[1])) return 0;
    KC_BUF kc_ev ev __attribute__((aligned(16)));
    const float *ma = PF(W(a + 8)), *mb = PF(W(b + 8));
    const float k = -ra, h = -d;
    px = (px + k * nx) + h * nx; py = (py + k * ny) + h * ny; pz = (pz + k * nz) + h * nz;
    px = px - m[12]; py = py - m[13]; pz = pz - m[14];
    const float lx = (px * m[0] + py * m[1]) + pz * m[2], ly = (px * m[4] + py * m[5]) + pz * m[6], lz = (px * m[8] + py * m[9]) + pz * m[10];
    for (int i = 0; i < 3; i++) {
        ev.pos[i] = mb[12 + i] + ((lx * mb[i] + ly * mb[4 + i]) + lz * mb[8 + i]);
        ev.n[i] = (nx * ma[i] + ny * ma[4 + i]) + nz * ma[8 + i];
    }
    ev.pos[3] = 0.0f; ev.n[3] = d; ev.a = a; ev.b = b;
    VF(coll, 0xC)(coll, A32(&ev), 0, 0);
    return 0;
}

uint32_t __wrap_func_0058E520(uint32_t mesh, uint32_t i, uint32_t out) {
    uint32_t *o = (uint32_t *)(uintptr_t)out;
    const uint32_t *t = (const uint32_t *)(uintptr_t)(W(mesh + 0x24) + 16 * i);
    const uint32_t v = W(mesh + 0x18);
    if (o) {
        o[0] = 0x0085FA00u; ((uint16_t *)o)[3] = 1; o[2] = 0; o[3] = 5;
        o[4] = W(mesh + 0x3C);
        o[5] = (t[3] & 0xFFFFu) | (uint32_t)*(const uint8_t *)(uintptr_t)(mesh + 0x40) << 16;
        o[20] = 0; o[21] = 0; o[22] = 0; o[23] = 0;
    }
    for (int k = 0; k < 3; k++) {
        const uint32_t *p = (const uint32_t *)(uintptr_t)(v + 16 * t[k]);
        const uint32_t x = p[0], y = p[1], z = p[2], w = p[3];
        o[8] = x; o[9] = y; o[10] = z; o[11] = w;
        o += 4;
    }
    return out;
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
 * the tree's units, then the walk 0x630FE0. 0x592350 (tree shape, box, array) and 0x5924C0 (tree shape, box, keys, room; gives
 * their number): the box is cut to the tree's own first. */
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
static __attribute__((noinline)) uint32_t kc_tree(const float *c, const float *b, uint32_t code, uint32_t arr) {
    KC_BUF int32_t vm[16] __attribute__((aligned(16)));
    KC_BUF float cut[8] __attribute__((aligned(16)));
    const float e = kc_div(16777216.0f, c[3]);
    for (int i = 0; i < 3; i++) {
        const float lo = c[i], hi = lo + e, l = b[i], h = b[4 + i];
        cut[i] = lo <= l ? l : lo;
        cut[4 + i] = hi < h ? hi : h;
    }
    return __wrap_func_00631CE0(A32(vm), code, A32(cut), arr);
}
uint32_t __wrap_func_00592350(uint32_t s, uint32_t box, uint32_t arr) { return kc_tree(PF(s + 0x20), PF(box), W(s + 0x10), arr); }
uint32_t __wrap_func_005924C0(uint32_t s, uint32_t box, uint32_t keys, uint32_t room) {
    KC_BUF uint32_t code[12] __attribute__((aligned(16)));
    KC_BUF volatile uint32_t arr[3];
    kc_words(code + 4, s + 0x20, 4);
    code[8] = W(s + 0x14); code[9] = code[10] = W(s + 0x18);
    arr[0] = keys; arr[1] = 0; arr[2] = room | 0x80000000u;
    kc_tree(PF(s + 0x20), PF(box), A32(code), A32(arr));
    const uint32_t n = arr[1], cap = arr[2];
    if (!(cap & 0x80000000u)) func_00552AF0(W(0x00872F58u), arr[0], (cap & 0x3FFFFFFFu) << 2, 22);
    return n;
}

/* Phantom of the player's proxy: +8 world, +0x10 its body, +0x80 / +0x84 listeners, +0x150 / +0x154 the bodies in its box
 * (agent, body). 0x5D9080 (phantom, from, to, collector, start collector): cast to a point (to: +0x10 / +0x14 tolerances);
 * 0x5D97D0 (phantom, body): a body has left the box; 0x5DAAB0 (-, pair): tells the phantoms of a pair. */
uint32_t __wrap_func_005D9080(uint32_t ph, uint32_t from, uint32_t to, uint32_t coll, uint32_t start) {
    KC_BUF float box[8] __attribute__((aligned(16)));
    KC_BUF union { uint32_t w[28]; float f[28]; } in __attribute__((aligned(16)));
    float d[4];
    kc_words((void *)(uintptr_t)(ph + 0xD0), from, 4);
    const uint32_t body = W(ph + 0x10);
    ((uint32_t (*)(uint32_t, uint32_t, uint32_t, float))mips_resolve(W(W(body) + 0x24)))
        (body, ph + 0xA0, A32(box), 0.5f * PF(W(W(ph + 8) + 0x6C))[1] + PF(to)[5]);
    for (int i = 0; i < 4; i++) {
        const float v = PF(to)[i] - PF(from)[i];
        d[i] = v;
        box[i] = box[i] + (0.0f < v ? 0.0f : v);
        box[4 + i] = box[4 + i] + (0.0f <= v ? v : 0.0f);
    }
    func_005DA130(ph, A32(box));
    const uint32_t cfg = W(W(ph + 8) + 0x6C);
    in.w[0] = W(cfg); in.w[2] = W(cfg + 8); in.w[3] = W(cfg + 12); in.w[4] = W(cfg + 16);
    kc_words(in.w + 8, cfg + 32, 12);
    in.w[26] = W(cfg + 108);
    in.f[20] = d[0]; in.f[21] = d[1]; in.f[22] = d[2]; in.f[23] = d[3];
    in.f[25] = sqrtf(fabsf((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]));
    in.w[1] = W(to + 20); in.w[24] = W(to + 16);
    for (int32_t n = (int32_t)W(ph + 0x154) - 1; n >= 0; n--) {
        const uint32_t e = W(ph + 0x150) + 8 * (uint32_t)n, ag = W(e);
        ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))mips_resolve(W(W(ag) + 0x1C)))
            (ag, ph + 0x10, W(e + 4), A32(&in), coll, start);
    }
    return 0;
}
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
