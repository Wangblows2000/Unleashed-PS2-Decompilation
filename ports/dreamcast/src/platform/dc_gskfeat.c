/* Native, exact replacement of the Havok GSK closest-feature search 0x61EFE0 (ld --wrap, Makefile GAME_WRAPS): the same
 * memory writes, the same calls in the same order, the same v0. Host test tests/asm_c/test_gskfeat.sh against bin2asm +
 * mips2c of the original and of its callees (0x61E250, 0x61E550, 0x61E8A0, 0x634760, called here as well).
 *
 * func_0061EFE0(s, a, b, t, out): s = simplex state: +0 / +4 points of a / b, +8 / +0xC their maximum, +0x10 fixed size,
 *   +0x14 changed, +0x20 a's points, +0xA0 b's points, +0xE0 b's points in b's space (4 of 16 bytes each), +0x120 normal,
 *   +0x130 edge-edge work, +0x170 size of b at the last normal, +0x174 the feature code of 0x61E8A0. t = b's transform
 *   (3 columns, translation), out = plane. Shapes: vtable +0x38 support point (shape, direction, point).
 *   The translation keeps every address in a 768-byte frame (6.2 KB of code, 75 % of the code cache per call); this one
 *   shares the edge, face and support steps between the two bodies.
 * Float ops in the translation's order (product rounded, then the sum; -ffp-contract=off for this object). */
#include <stdint.h>
#include <string.h>
#include <math.h>

void *mips_resolve(uint32_t);
extern volatile uint32_t dc_mips_argsp;
uint32_t func_0061E250(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0061E550(uint32_t, uint32_t, float);
uint32_t func_0061E8A0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_00620D10(uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float);
uint32_t func_00634760(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef uint32_t (*gk_fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                          float, float, float, float, float, float, float, float);

#define A32(p) ((uint32_t)(uintptr_t)(p))
#define PF(a) ((float *)(uintptr_t)(a))
#define PI(a) ((int32_t *)(uintptr_t)(a))
#define PB(a) ((const int8_t *)(uintptr_t)(a))
#define N1 (PI(s)[0])
#define N2 (PI(s)[1])
#define PA(i) PF(s + 0x20 + 16 * (uint32_t)(i))   /* point i of a */
#define PW(i) PF(s + 0xA0 + 16 * (uint32_t)(i))   /* point i of b, world */
#define PL(i) PF(s + 0xE0 + 16 * (uint32_t)(i))   /* the same in b's space */
#define NV PF(s + 0x120)
#ifdef __sh__
#define GK_BUF
#else
#define GK_BUF static   /* 32-bit addresses in the host test */
#endif

typedef uint32_t __attribute__((may_alias)) gk_w;
static inline __attribute__((always_inline)) void cp4(float *d_, const float *q_) {   /* words: shorter than four FMOV pairs */
    gk_w *d = (gk_w *)d_; const gk_w *q = (const gk_w *)q_;
    const uint32_t x = q[0], y = q[1], z = q[2], w = q[3];
    d[0] = x; d[1] = y; d[2] = z; d[3] = w;
}
static __attribute__((noinline)) void sub4(float *d, const float *p, const float *q) {
    d[0] = p[0] - q[0]; d[1] = p[1] - q[1]; d[2] = p[2] - q[2]; d[3] = p[3] - q[3];
}
/* (p - o) . q */
static inline __attribute__((always_inline)) float pdot(const float *p, const float *o, const float *q) {
    return ((p[0] - o[0]) * q[0] + (p[1] - o[1]) * q[1]) + (p[2] - o[2]) * q[2];
}
static void cpw(uint32_t s, int32_t d, int32_t q) { cp4(PW(d), PW(q)); cp4(PL(d), PL(q)); }   /* a point of b, both spaces */

/* point p against the edge e0-e1: 1 = the normal is written (p over the edge's inside), else the nearer end: 0 = e0, 2 = e1.
 * sg: the order of the last cross product (its two products swap places) */
static __attribute__((noinline)) int gk_edge(uint32_t s, const float *e0, const float *e1, const float *p, int sg) {
    const float dx = e1[0] - e0[0], dy = e1[1] - e0[1], dz = e1[2] - e0[2];
    const float ax = e0[0] - p[0], ay = e0[1] - p[1], az = e0[2] - p[2], bx = e1[0] - p[0], by = e1[1] - p[1], bz = e1[2] - p[2];
    const int na = (ax * dx + ay * dy) + az * dz < 0.0f, nb = (bx * dx + by * dy) + bz * dz < 0.0f;
    if (na == nb) return nb ? 2 : 0;
    const float cx = by * az - bz * ay, cy = bz * ax - bx * az, cz = bx * ay - by * ax;
    float *n = NV;
    if (sg) { n[0] = cy * dz - cz * dy; n[1] = cz * dx - cx * dz; n[2] = cx * dy - cy * dx; }
    else { n[0] = dy * cz - dz * cy; n[1] = dz * cx - dx * cz; n[2] = dx * cy - dy * cx; }
    n[3] = 0.0f;
    return 1;
}
/* the third point of a face replaces the point the closest feature lost; body b (w = 1) or a. e = the point - o.
 * 1 = again with the smaller simplex */
static __attribute__((noinline)) void gk_face(uint32_t s, int w, int32_t v) {
    const int8_t *tb = PB(0x00827950u + (uint32_t)v);
    int32_t i = tb[0], j = tb[2];
    const float *o = w ? PW(v) : PA(v), *p = w ? PA(0) : PW(0), *pi = w ? PW(i) : PA(i), *pj = w ? PW(j) : PA(j);
    const float ex = p[0] - o[0], ey = p[1] - o[1], ez = p[2] - o[2];
    const float jx = pj[0] - o[0], jy = pj[1] - o[1], jz = pj[2] - o[2];
    const int ni = (ex * (pi[0] - o[0]) + ey * (pi[1] - o[1])) + ez * (pi[2] - o[2]) < 0.0f;
    PI(s)[w] = 2;
    if (w) cpw(s, ni ? i : j, 2); else cp4(PA(ni ? i : j), PA(2));
    if (!ni || !((ex * jx + ey * jy) + ez * jz < 0.0f)) return;
    if (j == 2) j = i;
    PI(s)[w] = 1;
    if (w) cpw(s, j, 1); else cp4(PA(j), PA(1));
}
/* the new point p[n] along q must clear p[0] (and p[1], with n = 3 p[2] too) by more than lim: 1 = it is taken */
static __attribute__((noinline)) int gk_far(const float *p, int32_t n, const float *q, float lim) {
    const float *a = p + 4 * n;
    float d = pdot(a, p, q);
    if (d * fabsf(d) <= lim) return 0;
    if (n == 3) { d = pdot(a, p + 8, q); if (d * fabsf(d) < lim) return 0; }
    if (n == 3 || n == 2) { d = pdot(a, p + 4, q); if (d * fabsf(d) < lim) return 0; }
    return 1;
}
static inline __attribute__((always_inline)) void gk_support(uint32_t o, const float *q, const float *out) {
    const uint32_t f = *(const volatile uint32_t *)(uintptr_t)(*(const volatile uint32_t *)(uintptr_t)o + 0x38);
    dc_mips_argsp = A32(q);
    ((gk_fn)mips_resolve(f))(o, A32(q), A32(out), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
static __attribute__((noinline)) int gk_try_a(uint32_t s, uint32_t a, float lim) {
    GK_BUF float q[4] __attribute__((aligned(16)));
    if (N1 == PI(s)[2] || PI(s + 0x174)[0] == 8) return 0;
    const float *n = NV;
    q[0] = -n[0]; q[1] = -n[1]; q[2] = -n[2]; q[3] = -n[3];
    gk_support(a, q, PA(N1));
    const int32_t k = N1;
    if (!gk_far(PA(0), k, q, lim)) return 0;
    N1 = k + 1; PI(s)[5] = 1;
    return 1;
}
static __attribute__((noinline)) int gk_try_b(uint32_t s, uint32_t b, const float *t, float lim) {
    GK_BUF float q[4] __attribute__((aligned(16)));
    if (N2 == PI(s)[3] || PI(s + 0x174)[0] == -8) return 0;
    const float *n = NV, x = n[0], y = n[1], z = n[2];
    for (int i = 0; i < 3; i++) q[i] = (x * t[4 * i] + y * t[4 * i + 1]) + z * t[4 * i + 2];
    q[3] = 0.0f;
    gk_support(b, q, PL(N2));
    const int32_t k = N2;
    if (!gk_far(PL(0), k, q, lim)) return 0;
    const float *l = PL(k), lx = l[0], ly = l[1], lz = l[2];
    float *w = PW(k);
    for (int i = 0; i < 3; i++) w[i] = t[12 + i] + ((lx * t[i] + ly * t[4 + i]) + lz * t[8 + i]);
    w[3] = 0.0f;
    N2 = k + 1; PI(s)[5] = 1;
    return 1;
}
static __attribute__((noinline)) int gk_edges(uint32_t s) {   /* edge of a, edge of b: 1 = the normal is written */
    GK_BUF float p[8] __attribute__((aligned(16)));   /* p, q */
    float *q = p + 4, *n = NV;
    sub4(p, PA(1), PA(0)); sub4(q, PW(1), PW(0));
    const uint32_t r = func_00634760(s + 0x20, A32(p), s + 0xA0, A32(q), s + 0x130);
    if (!r) {
        const float nx = p[1] * q[2] - p[2] * q[1], ny = p[2] * q[0] - p[0] * q[2], nz = p[0] * q[1] - p[1] * q[0];
        n[0] = nx; n[1] = ny; n[2] = nz; n[3] = 0.0f;
        if (pdot(PA(0), PW(0), n) < 0.0f) { n[0] = -nx; n[1] = -ny; n[2] = -nz; n[3] = -0.0f; }
        return 1;
    }
    if (r & 1) { cp4(PA(0), PA(1)); N1 = 1; } else if (r & 2) N1 = 1;
    if (r & 4) { cpw(s, 0, 1); N2 = 1; } else if (r & 8) N2 = 1;
    return 0;
}
/* reduce the simplex to its closest feature: 0 = the normal is written, 1 = no feature separates the bodies */
static __attribute__((noinline)) int gk_feature(uint32_t s) {
    for (;;) {
        uint32_t r;
        int k, v;
        switch ((uint32_t)N1 << 3 | (uint32_t)N2) {
        case 0x09: sub4(NV, PA(0), PW(0)); return 0;
        case 0x0C:
            v = (int32_t)func_0061E550(s + 0x20, s + 0xA0, 1.0f);
            if (v < 0) return 1;
            N2 -= 1; cpw(s, v, 3);
            /* fall through */
        case 0x0B:
            r = func_0061E250(s, s + 0x20, s + 0xA0, 8);
            if (r == 14) return 0;
            v = PB(0x00827940u + r)[0];
            if (v >= 0) { gk_face(s, 1, v); continue; }
            k = v + 8; if (k >= 4) k = 1;
            N2 -= 1; cpw(s, k, 2);
            /* fall through */
        case 0x0A:
            k = gk_edge(s, PW(0), PW(1), PA(0), 0);
            if (k == 1) return 0;
            if (k) cpw(s, 0, 1);
            N2 -= 1; sub4(NV, PA(0), PW(0));
            return 0;
        case 0x21:
            v = (int32_t)func_0061E550(s + 0xA0, s + 0x20, -1.0f);
            if (v < 0) return 1;
            N1 -= 1; cp4(PA(v), PA(3));
            /* fall through */
        case 0x19:
            r = func_0061E250(s, s + 0xA0, s + 0x20, (uint32_t)-8);
            if (r == 14) return 0;
            v = PB(0x00827940u + r)[0];
            if (v >= 0) { gk_face(s, 0, v); continue; }
            k = v + 8; if (k >= 4) k = 1;
            N1 -= 1; cp4(PA(k), PA(2));
            /* fall through */
        case 0x11:
            k = gk_edge(s, PA(0), PA(1), PW(0), 1);
            if (k == 1) return 0;
            if (k) { cp4(PA(0), PA(1)); cp4(PF(s + 0x60), PF(s + 0x70)); }
            N1 -= 1; sub4(NV, PA(0), PW(0));
            return 0;
        case 0x13: r = func_0061E8A0(s, s + 0x20, s + 0xA0, s, s + 4, PI(s + 0x170)[0] == 2, 8); goto ef;
        case 0x1A: r = func_0061E8A0(s, s + 0xA0, s + 0x20, s + 4, s, PI(s + 0x170)[0] == 2, (uint32_t)-8);
        ef:
            if (r == 1) return 1;
            if (r != 2) return 0;
            /* fall through */
        case 0x12:
            if (gk_edges(s)) return 0;
            continue;
        default: return 1;
        }
    }
}

uint32_t __wrap_func_0061EFE0(uint32_t s, uint32_t a, uint32_t b, uint32_t t_, uint32_t out) {
    const float *t = PF(t_);
    {   /* b's points into the world: from the last one down, one at least */
        float m[16];
        const float *q = PF(t_ & ~15u);
        for (int i = 0; i < 16; i++) m[i] = q[i];
        int32_t i = N2 - 1;
        do {
            const float *l = PL(i), x = l[0], y = l[1], z = l[2];
            float *w = PW(i);
            w[0] = m[12] + ((x * m[0] + y * m[4]) + z * m[8]);
            w[1] = m[13] + ((x * m[1] + y * m[5]) + z * m[9]);
            w[2] = m[14] + ((x * m[2] + y * m[6]) + z * m[10]);
            w[3] = 0.0f;
        } while (--i >= 0);
    }
    float *n = NV, tol = 0x1.b7cdfep-34f;   /* 0x2EDBE6FF */
    for (uint32_t it = 1;; it++) {
        tol = tol * 2.0f;
        const int32_t was = N1 + N2;
        PI(s + 0x174)[0] = 0;
        const int bad = gk_feature(s);
        if (!bad) PI(s + 0x170)[0] = N2;
        PI(s)[5] |= N1 + N2 - was;
        const float nn = (n[0] * n[0] + n[1] * n[1]) + n[2] * n[2], d = pdot(PA(0), PW(0), n), lim = tol * nn;
        if (bad || d * fabsf(d) <= lim || nn < tol) {
            if (!PI(s)[4]) { func_00620D10(s, a, b, t_, 0, 0, 0, 0, 0, 0, 0, 0); break; }
            if (N1 + N2 >= 5) { const int k = N2 < N1; N1 = k ? 3 : 1; N2 = k ? 1 : 3; }
            return 4;
        }
        /* a new support point: a first in odd rounds, b first in even ones */
        if (it & 1) { if (gk_try_a(s, a, lim) || gk_try_b(s, b, t, lim)) continue; }
        else if (gk_try_b(s, b, t, lim) || gk_try_a(s, a, lim)) continue;
        break;
    }
    const float *p = PA(0), *q = PW(0);
    const float ex = p[0] - q[0], ey = p[1] - q[1], ez = p[2] - q[2];
    const float nn = (n[0] * n[0] + n[1] * n[1]) + n[2] * n[2];
    float k = 0.0f;
    if (!(nn == 0.0f)) {   /* mips2c dc_ee_rsqrtf(1, nn) */
        uint32_t u;
        memcpy(&u, &nn, 4);
        if (!(u & 0x7F800000u)) u = 0x7F7FFFFFu;
        else {
            const float r = 1.0f / sqrtf(fabsf(nn));
            memcpy(&u, &r, 4);
            if ((u & 0x7F800000u) == 0x7F800000u) u = (u & 0x80000000u) | 0x7F7FFFFFu;
        }
        memcpy(&k, &u, 4);
    }
    n[0] *= k; n[1] *= k; n[2] *= k; n[3] *= k;
    cp4(PF(out), n);
    n[3] = PF(out)[3] = (ex * n[0] + ey * n[1]) + ez * n[2];
    return 0;
}
