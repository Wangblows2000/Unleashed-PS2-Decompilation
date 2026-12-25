/* func_006331D0 (capsule's two points, triangle's three, func_00634C50's five numbers of the triangle, one / two contacts, out, the radii,
 * tolerance) -- (bin2asm, no decomp source): contacts of a capsule and a triangle, both in world space. out: three times {point, normal,
 * distance}; "none" = 0x7F7FFFEE. The five numbers: 1 / length of the edges 1-2, 2-0, 0-1, 1 / |normal|, |normal|.
 * Each end's distances to the three edge planes (d[0..2], < 0 inside) and to the face (d[3]) decide: nothing near; the segment goes through
 * the face; an end over the face; else the edges the segment is outside of. The original works out all planes first; here one after the other,
 * and both ends beyond one of them end it.
 * Verification: tests/asm_c/test_capsule.sh (translation of the original against this, host). */
#include "capsule.h"
extern "C" void func_00632370(u32, u32, u32, f32, f32);   /* capsule against capsule, up to two contacts */
struct ct {
    const f32 *p, *t; f32 *o;       /* o: this end's place in out */
    f32 rb, rs;                     /* the triangle's radius, the sum of both */
    f32 n[3], m[3][3], dir[4];      /* the face's normal, the edges' planes, the segment */
    u32 in[2];                      /* a bit per plane an end is inside of: 8, 4, 2, face 1 */
};
static const signed char ct_from[3] = {4, 8, 0}, ct_to[3] = {8, 0, 4};   /* the edges (0x827950): floats into the triangle */
/* the edges end j is outside of (one: those not both ends are inside of) */
static __attribute__((noinline)) void ct_edges(const ct *c, int j, int one) {
    const u32 skip = one ? c->in[0] & c->in[1] : c->in[j];
    f32 *o = c->o;
    for (int i = 0; i < 3; i++) {
        if (skip & (8u >> i)) continue;
        CAP_BUF f32 r[12], e[4];
        const f32 *q = c->t + ct_from[i], *s = c->t + ct_to[i], *d = c->dir;
        for (int k = 0; k < 4; k++) e[k] = s[k] - q[k];
        const u32 ends = func_00634760(P(c->p), P(d), P(q), P(e), P(r));
        const f32 lim = c->rs + o[7];
        if (!(r[8] < lim * lim)) continue;
        if (!one && (ends & (1u << j))) continue;   /* the other end's */
        f32 x = r[4], y = r[5], z = r[6], w = r[7], dx = x, dy = y, dz = z;
        const int small = ends && r[8] <= 0x1p-46f;
        if (small) { dx = c->m[i][0]; dy = c->m[i][1]; dz = c->m[i][2]; }
        if (!ends || small) {
            x = d[1] * e[2] - d[2] * e[1]; y = d[2] * e[0] - d[0] * e[2]; z = d[0] * e[1] - d[1] * e[0]; w = 0.0f;
            if (small && cap_sq(x, y, z) <= 0x1p-46f) { x = dx; y = dy; z = dz; }
        }
        const f32 l = cap_sq(x, y, z), k = l == 0.0f ? 0.0f : cap_rsqrt(l);
        x *= k; y *= k; z *= k; w *= k;
        f32 g = x * dx + y * dy + z * dz;
        if (g < 0.0f) { g = -g; x = -x; y = -y; z = -z; w = -w; }
        const f32 b = c->rb - g;
        o[0] = r[0] + b * x; o[1] = r[1] + b * y; o[2] = r[2] + b * z; o[3] = r[3] + b * w;
        o[4] = x; o[5] = y; o[6] = z; o[7] = g - c->rs;
    }
}
/* the segment goes through the face: the way out of least depth, out through an end or over an edge */
static __attribute__((noinline)) void ct_through(const ct *c, const f32 (*d)[4]) {
    f32 *o = c->o + 8;
    const f32 *n = c->n, *p = c->p, rb = c->rb, rs = c->rs;
    f32 best = cap_f(CAP_FAR | 0x80000000u);
    o[7] = best;
    for (int j = 0; j < 2; j++) {
        if ((c->in[j] & 14) != 14) continue;
        const f32 h = d[j][3], g = -__builtin_fabsf(h) - rs;
        if (g <= best) continue;
        const int up = c->in[j] & 1;
        const f32 b = (up ? rb : -rb) - h, *q = p + 4 * j;
        for (int k = 0; k < 3; k++) { o[4 + k] = up ? n[k] : -n[k]; o[k] = q[k] + b * n[k]; }
        o[3] = q[3] + 0.0f;
        o[7] = best = g;
    }
    const f32 h = d[0][3], e3 = d[1][3] - h;
    for (int i = 0; i < 3; i++) {
        const f32 a = d[0][i], ei = d[1][i] - a, q = cap_div(1.0f, e3 * e3 + ei * ei), lim = rs + best, v = ei * h - e3 * a, g2 = q * (v * v);
        if (!(g2 < lim * lim)) continue;
        const f32 t = (ei * a + e3 * h) * -q;
        if (t <= -1e-4f || !(t < cap_f(0x3F800347u))) continue;
        const f32 s = e3 < 0.0f ? -e3 : e3, b = e3 < 0.0f ? ei : -ei, *m = c->m[i];
        f32 x = m[0] * s + b * n[0], y = m[1] * s + b * n[1], z = m[2] * s + b * n[2];
        const f32 l = cap_sq(x, y, z), k = l == 0.0f ? 0.0f : cap_rsqrt(l), g = -ee_root(g2), f = rb - g, u = 1.0f - t;
        x *= k; y *= k; z *= k;
        o[4] = x; o[5] = y; o[6] = z;
        o[0] = u * p[0] + t * p[4] + f * x; o[1] = u * p[1] + t * p[5] + f * y; o[2] = u * p[2] + t * p[6] + f * z;
        o[3] = u * p[3] + t * p[7] + 0.0f;
        o[7] = best = g - rs;
    }
}
extern "C" void func_006331D0(u32 p_, u32 t_, u32 k_, u32 two, u32 o_, f32 ra, f32 rb, f32 tol) {   /* argmask: 5 3 0 - */
    CAP_BUF ct c;
    const f32 *p = FP(p_), *t = FP(t_), *q = FP(k_);
    f32 *o = FP(o_), d[2][4];
    c.p = p; c.t = t; c.o = o;
    o[7] = o[15] = o[23] = cap_f(CAP_FAR);
    const f32 rs = ra + rb, lim = rs + tol;
    c.rb = rb; c.rs = rs;
    f32 e[3][3];   /* the edges 1-2, 2-0, 0-1 */
    for (int k = 0; k < 3; k++) { e[0][k] = t[8 + k] - t[4 + k]; e[1][k] = t[k] - t[8 + k]; e[2][k] = t[4 + k] - t[k]; }
    const f32 nx = (e[0][1] * e[1][2] - e[0][2] * e[1][1]) * q[3], ny = (e[0][2] * e[1][0] - e[0][0] * e[1][2]) * q[3],
              nz = (e[0][0] * e[1][1] - e[0][1] * e[1][0]) * q[3];
    const f32 ax = p[0] - t[0], ay = p[1] - t[1], az = p[2] - t[2], bx = p[4] - t[0], by = p[5] - t[1], bz = p[6] - t[2];
    const f32 a3 = ax * nx + ay * ny + az * nz + 0.0f, b3 = bx * nx + by * ny + bz * nz + 0.0f;
    if ((lim < a3 && lim < b3) || (a3 < -lim && b3 < -lim)) return;
    c.n[0] = nx; c.n[1] = ny; c.n[2] = nz; d[0][3] = a3; d[1][3] = b3;
    u32 ia = a3 < 0.0f, ib = b3 < 0.0f;
    f32 h = -q[0] * q[4];
    for (int i = 0; i < 3; i++) {
        const f32 k = q[i], x = e[i][0] * k, y = e[i][1] * k, z = e[i][2] * k;
        const f32 mx = y * nz - z * ny, my = z * nx - x * nz, mz = x * ny - y * nx;
        const f32 a = h + (ax * mx + ay * my + az * mz), b = h + (bx * mx + by * my + bz * mz);
        if (lim < a && lim < b) return;
        c.m[i][0] = mx; c.m[i][1] = my; c.m[i][2] = mz; d[0][i] = a; d[1][i] = b;
        if (a < 0.0f) ia |= 8u >> i;
        if (b < 0.0f) ib |= 8u >> i;
        h = 0.0f;
    }
    c.in[0] = ia; c.in[1] = ib;
    if ((ia ^ ib) & 1) {   /* the ends on two sides: does the segment meet the face? */
        const f32 s = cap_div(a3, a3 - b3), u = 1.0f - s;
        if (u * d[0][0] + s * d[1][0] < 0.0f && u * d[0][1] + s * d[1][1] < 0.0f && u * d[0][2] + s * d[1][2] < 0.0f) { ct_through(&c, d); return; }
    }
    for (int k = 0; k < 4; k++) c.dir[k] = p[4 + k] - p[k];
    if (((ia | ib) & 14) == 14) {
        for (int j = 0; j < 2; j++, c.o += 8) {
            if ((c.in[j] & 14) != 14) { ct_edges(&c, j, 0); continue; }
            const f32 g = d[j][3], *s = p + 4 * j;
            const int up = !(c.in[j] & 1);
            const f32 b = (up ? rb : -rb) - g;
            f32 *w = c.o;
            for (int k = 0; k < 3; k++) { w[k] = s[k] + b * c.n[k]; w[4 + k] = up ? c.n[k] : -c.n[k]; }
            w[3] = s[3] + 0.0f;
            w[7] = (up ? g : -g) - rs;
        }
    } else if (!two) ct_edges(&c, 0, 1);
    else {   /* the nearest edge's contacts */
        CAP_BUF f32 v[8] __attribute__((aligned(16))); f32 keep[8];   /* 0x632370 reads v with lq: the address is rounded down to 16 */
        keep[7] = cap_f(CAP_FAR);
        o[7] = o[15] = o[23] = tol;
        for (int i = 0; i < 3; i++) {
            if ((ia | ib) & (8u >> i)) continue;
            memcpy(v, t + ct_from[i], 16); memcpy(v + 4, t + ct_to[i], 16);
            func_00632370(p_, P(v), o_, ra, rb);
            if (o[7] <= keep[7]) memcpy(keep, o, 32); else memcpy(o, keep, 32);
        }
    }
}
