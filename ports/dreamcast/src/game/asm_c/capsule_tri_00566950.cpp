/* func_00566950 (body a: capsule, body b: triangle, input, collector) -- (bin2asm, no decomp source): the closest contact of a capsule and a
 * triangle (func_006331D0) below the input's +4 goes to the collector as {point, normal, distance, a, b}. Most triangles lie beyond their own
 * face's plane: this is looked at before the edges' lengths and planes. The two debug timer entries (0x872F68, never with room) are left out.
 * A proxy casts from one place two or three times an update (the way wanted, the way the solver left), against the same few triangles, and
 * a proxy that rests does it again in the next update: the last answers are kept (cap_memo). The answer does not depend on the tolerance
 * except by the early ways out, which only leave out what lies beyond it.
 * Verification: tests/asm_c/test_capsule.sh (translation of the original against this, host). */
#include "capsule.h"
extern "C" void func_006331D0(u32, u32, u32, u32, u32, f32, f32, f32);
#define MEMO_N 32          /* 5 KB */
#define MEMO_NEAR 0.05f    /* a contact this close to a smaller tolerance than its own is worked out again (rounding of the planes' distances) */
struct cap_memo { u32 k[29]; f32 tol, c[8]; u32 none, pad; };   /* k: the segment, the triangle, its body's axes and place, the radii */
static cap_memo memo[MEMO_N] __attribute__((aligned(32)));
/* the key against an entry; put: into it */
CAP_INL int memo_key(cap_memo *e, const f32 *p_, const f32 *v_, const f32 *m_, f32 ra, f32 rb, int put) {
    const u32 *p = (const u32 *)(const void *)p_, *v = (const u32 *)(const void *)v_, *m = (const u32 *)(const void *)m_, r[2] = { cap_u(ra), cap_u(rb) };
    u32 *k = e->k, d = 0;
#define MEMO_W(x) do { if (put) *k++ = (x); else d |= *k++ ^ (x); } while (0)
    for (int i = 0; i < 3; i++, p++, v++) { MEMO_W(p[0]); MEMO_W(p[4]); MEMO_W(v[0]); MEMO_W(v[4]); MEMO_W(v[8]); }
    if (d) return 0;
    for (int i = 0; i < 4; i++, m += 4) { MEMO_W(m[0]); MEMO_W(m[1]); MEMO_W(m[2]); }
    MEMO_W(r[0]); MEMO_W(r[1]);
    return !d;
}
extern "C" void func_00566950(u32 a, u32 b, u32 in, u32 out) {   /* argmask: 4 0 0 - */
    static dc_ic_t ic;
    CAP_BUF struct { f32 o[24], p[8], t[12], k[5]; } w __attribute__((aligned(16)));
    f32 *c = w.o;
    const u32 sa = W(a), sb = W(b);
    const f32 *v = FP(sb + 0x20), ra = F(sa + 0x10), rb = F(sb + 0x10), tol = F(in + 4), lim = ra + rb + tol;
    cap_xform(w.p, FP(sa + 0x20), FP(W(a + 8)), 2);
    const u32 h = (cap_u(v[0]) ^ cap_u(v[5]) >> 3 ^ cap_u(v[10]) >> 5) + (cap_u(w.p[0]) ^ cap_u(w.p[2]) >> 2);
    cap_memo *const e = &memo[(h ^ h >> 9 ^ h >> 17) % MEMO_N];
    if (memo_key(e, w.p, v, FP(W(b + 8)), ra, rb, 0)) {
        if (e->none ? tol <= e->tol : tol >= e->tol || tol <= e->c[7] || e->c[7] + MEMO_NEAR < tol) {
            if (e->none || !(e->c[7] < tol)) return;
            for (int i = 0; i < 8; i++) ((u32 *)c)[i] = ((const u32 *)e->c)[i];
            goto tell;
        }
    }
    memo_key(e, w.p, v, FP(W(b + 8)), ra, rb, 1);
    e->tol = tol; e->none = 1;
    cap_xform(w.t, v, FP(W(b + 8)), 3);
    {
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
    if (!(w.o[7] < w.o[15])) c += 8;
    if (cap_u(c[7]) == CAP_FAR) return;
    e->none = 0;
    for (int i = 0; i < 8; i++) ((u32 *)e->c)[i] = ((const u32 *)c)[i];
    if (!(c[7] < tol)) return;
    }
tell:
    ((u32 *)c)[8] = a; ((u32 *)c)[9] = b;
    ((u32 (*)(u32, u32))mips_ic(&ic, W(W(out) + 0xC)))(out, P(c));
}
