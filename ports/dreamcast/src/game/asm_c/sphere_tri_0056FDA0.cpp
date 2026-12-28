/* func_0056FDA0 (body a: sphere, body b: triangle, input, collector) -- (bin2asm, no decomp source): closest contact of a sphere (its body's place,
 * radius + 0x10) and a triangle below the input's +4: {point, normal, distance, a, b} to the collector. In one piece with func_00634B70 (the
 * triangle's products), func_00634D30 (nearest point: face, edge or corner, by the tables 0x827940 and 0x827950) and func_00634A20 (point on an
 * edge). The two debug timer entries (0x872F68, never with room) are left out.
 * Verification: tests/asm_c/test_capsule.sh (translation of the original against this, host). */
#include "capsule.h"
struct st_near { f32 n[4], dist; };
/* from the edge a-b's nearest point to p; the square of its length */
CAP_INL f32 st_edge(f32 *d, const f32 *p, const f32 *a, const f32 *b) {
    const f32 x = b[0] - a[0], y = b[1] - a[1], z = b[2] - a[2];
    const f32 t = x * (p[0] - a[0]) + y * (p[1] - a[1]) + z * (p[2] - a[2]), l = cap_sq(x, y, z);
    if (t <= 0.0f) { d[0] = p[0] - a[0]; d[1] = p[1] - a[1]; d[2] = p[2] - a[2]; }
    else {
        const f32 k = t < l ? cap_div(t, l) : 1.0f;
        d[0] = p[0] - (a[0] + k * x); d[1] = p[1] - (a[1] + k * y); d[2] = p[2] - (a[2] + k * z);
    }
    return cap_sq(d[0], d[1], d[2]);
}
extern "C" void func_0056FDA0(u32 a, u32 b, u32 in, u32 out) {   /* argmask: 4 0 0 - */
    static dc_ic_t ic;
    CAP_BUF struct { f32 t[12], p[4], n[4]; u32 ab[2]; } w __attribute__((aligned(16)));
    const u32 sb = W(b);
    const f32 *v = FP(sb + 0x20), *p = FP(W(a + 8) + 0x30), ra = F(W(a) + 0x10), rb = F(sb + 0x10), sum = ra + rb, lim = sum + F(in + 4);
    f32 k0, k1, k2, k3, det;
    {
        const f32 ex = v[0] - v[4], ey = v[1] - v[5], ez = v[2] - v[6], gx = v[8] - v[4], gy = v[9] - v[5], gz = v[10] - v[6];
        const f32 ee = cap_sq(ex, ey, ez), gg = cap_sq(gx, gy, gz), eg = gx * ex + gy * ey + gz * ez;
        det = cap_div(1.0f, ee * gg - eg * eg);
        k0 = ee * det; k1 = gg * det; k2 = eg * det;
        k3 = cap_div(1.0f, ee_root(cap_sq(ey * gz - ez * gy, ez * gx - ex * gz, ex * gy - ey * gx)));
    }
    cap_xform(w.t, v, FP(W(b + 8)), 3);
    const f32 *t = w.t;
    f32 *n = w.n, dist;
    {
        const f32 ex = t[0] - t[4], ey = t[1] - t[5], ez = t[2] - t[6], gx = t[8] - t[4], gy = t[9] - t[5], gz = t[10] - t[6];
        const f32 dx = t[4] - p[0], dy = t[5] - p[1], dz = t[6] - p[2];
        const f32 de = dx * ex + dy * ey + dz * ez, dg = dx * gx + dy * gy + dz * gz;
        const f32 s = dg * k2 - k1 * de, r = de * k2 - k0 * dg;
        const u32 at = (0.0f < 0.001f + s) << 2 | (0.0f < 0x1.00418ap+0f - s - r) << 1 | (0.0f < 0.001f + r);
        if (at == 7) {
            n[0] = (ey * gz - ez * gy) * k3; n[1] = (ez * gx - ex * gz) * k3; n[2] = (ex * gy - ey * gx) * k3; n[3] = 0.0f;
            dist = n[0] * dx + n[1] * dy + n[2] * dz;
            if (dist <= 0.0f) dist = -dist;
            else for (int i = 0; i < 4; i++) n[i] = -n[i];
        } else {
            static const int8_t part[8] = { -1, 2, 1, -8, 0, -7, -6, 0 };   /* 0x827940: a corner, or 8 less: an edge (-1: none of the three, corner 0) */
            static const uint8_t next[10] = { 2, 0, 1, 2 };                  /* 0x827950 */
            const int k = part[at];
            f32 d[2][3], q;
            if (k < 0) {
                dist = ee_root(st_edge(d[0], p, t + 4 * next[k + 10], t + 4 * next[k + 8]));
                q = cap_div(1.0f, dist);
                n[0] = d[0][0] * q; n[1] = d[0][1] * q; n[2] = d[0][2] * q;
            } else {
                const f32 l0 = st_edge(d[0], p, t + 4 * k, t + 4 * next[k + 2]), l1 = st_edge(d[1], p, t + 4 * next[k], t + 4 * k);
                const int m = !(l0 < l1);
                const f32 l = m ? l1 : l0;
                q = cap_rsqrt(l); dist = l * q;
                n[0] = q * d[m][0]; n[1] = q * d[m][1]; n[2] = q * d[m][2];
            }
            n[3] = p[3] * q;
        }
    }
    if (!(dist < lim)) return;
    const f32 f = rb - dist;
    for (int i = 0; i < 4; i++) w.p[i] = p[i] + f * n[i];
    n[3] = dist - sum; w.ab[0] = a; w.ab[1] = b;
    ((u32 (*)(u32, u32))mips_ic(&ic, W(W(out) + 0xC)))(out, P(w.p));
}
