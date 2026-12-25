/* func_00566950 (body a: capsule, body b: triangle, input, collector) -- (bin2asm, no decomp source): the closest contact of a capsule and a
 * triangle (func_006331D0) below the input's +4 goes to the collector as {point, normal, distance, a, b}. Most triangles lie beyond their own
 * face's plane: this is looked at before the edges' lengths and planes. The two debug timer entries (0x872F68, never with room) are left out.
 * Verification: tests/asm_c/test_capsule.sh (translation of the original against this, host). */
#include "capsule.h"
extern "C" void func_006331D0(u32, u32, u32, u32, u32, f32, f32, f32);
extern "C" void func_00566950(u32 a, u32 b, u32 in, u32 out) {   /* argmask: 4 0 0 - */
    static dc_ic_t ic;
    CAP_BUF struct { f32 o[24], p[8], t[12], k[5]; } w __attribute__((aligned(16)));
    const u32 sa = W(a), sb = W(b);
    const f32 *v = FP(sb + 0x20), ra = F(sa + 0x10), rb = F(sb + 0x10), tol = F(in + 4), lim = ra + rb + tol;
    cap_xform(w.p, FP(sa + 0x20), FP(W(a + 8)), 2);
    cap_xform(w.t, v, FP(W(b + 8)), 3);
    /* func_00634C50's numbers, from the local corners */
    const f32 ax = v[8] - v[4], ay = v[9] - v[5], az = v[10] - v[6], bx = v[0] - v[8], by = v[1] - v[9], bz = v[2] - v[10];
    const f32 l = cap_sq(ay * bz - az * by, az * bx - ax * bz, ax * by - ay * bx), k3 = cap_rsqrt(l);
    {
        const f32 *t = w.t, *p = w.p;
        const f32 ex = t[8] - t[4], ey = t[9] - t[5], ez = t[10] - t[6], fx = t[0] - t[8], fy = t[1] - t[9], fz = t[2] - t[10];
        const f32 nx = (ey * fz - ez * fy) * k3, ny = (ez * fx - ex * fz) * k3, nz = (ex * fy - ey * fx) * k3;
        const f32 g = (p[0] - t[0]) * nx + (p[1] - t[1]) * ny + (p[2] - t[2]) * nz, h = (p[4] - t[0]) * nx + (p[5] - t[1]) * ny + (p[6] - t[2]) * nz;
        if ((lim < g && lim < h) || (g < -lim && h < -lim)) return;
    }
    w.k[0] = cap_rsqrt(cap_sq(ax, ay, az)); w.k[1] = cap_rsqrt(cap_sq(bx, by, bz));
    w.k[2] = cap_rsqrt(cap_sq(v[4] - v[0], v[5] - v[1], v[6] - v[2])); w.k[3] = k3; w.k[4] = k3 * l;
    func_006331D0(P(w.p), P(w.t), P(w.k), 0, P(w.o), ra, rb, tol);
    f32 *c = w.o[7] < w.o[15] ? w.o : w.o + 8;
    if (!(c[7] < tol)) return;
    ((u32 *)c)[8] = a; ((u32 *)c)[9] = b;
    ((u32 (*)(u32, u32))mips_ic(&ic, W(W(out) + 0xC)))(out, P(c));
}
