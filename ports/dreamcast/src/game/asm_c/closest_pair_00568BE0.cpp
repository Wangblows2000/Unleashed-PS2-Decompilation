/* func_00568BE0 (body a, body b, input, collector) -- (bin2asm, no decomp source): closest points of two convex shapes: first features
 * (func_006220A0 for a triangle, type 5; else func_00622470), the separating search func_0061EFE0 and its result func_00620900; a distance
 * below the input's +4 goes to the collector as a contact {point on b, normal, distance, a, b}. The point goes into b's space and back, as in
 * the original. The two debug timer entries (0x872F68, never with room) are left out.
 * A capsule (the player) farther from a triangle than any contact counts: the search is not made, its result would be dropped (far_tri).
 * Verification: tests/asm_c/test_phys3.sh (translation of the original against this, host). */
#include "ic.h"
typedef uint32_t u32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
#define W(a) (*(const u32 *)(uintptr_t)(a))
#define F(a) (*(const f32 *)(uintptr_t)(a))
extern "C" { void func_0054D210(u32, u32, u32); u32 func_006220A0(u32, u32, u32, u32), func_00622470(u32, u32, u32, u32), func_0061EFE0(u32, u32, u32, u32, u32), func_00620900(u32, u32, u32); }
typedef u32 (*fn4)(u32, u32, u32, u32);
/* Is the capsule s (ends +0x20, +0x30, radius +0x14) at least lim off the triangle t?  Its ends go into t's space (r: t's into the capsule's) and
 * are measured from the first corner along the triangle's normal and out of its three edges: along any axis the gap between the two is never more
 * than their distance, so a yes is certain; lim has room for the rounding. */
static __attribute__((noinline)) bool far_tri(const f32 *s, const f32 *t, const f32 *r, const f32 lim) {
    f32 c[2][3]; const f32 px = t[8], py = t[9], pz = t[10];
    for (int i = 0; i < 2; i++) {
        const f32 x = s[8 + 4 * i] - r[12], y = s[9 + 4 * i] - r[13], z = s[10 + 4 * i] - r[14];
        c[i][0] = x * r[0] + y * r[1] + z * r[2] - px; c[i][1] = x * r[4] + y * r[5] + z * r[6] - py; c[i][2] = x * r[8] + y * r[9] + z * r[10] - pz;
    }
    const f32 ux = t[12] - px, uy = t[13] - py, uz = t[14] - pz, vx = t[16] - px, vy = t[17] - py, vz = t[18] - pz, l2 = lim * lim;
    const f32 nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
    if (!(lim > 0.0f)) return false;
    {
        const f32 a = nx * c[0][0] + ny * c[0][1] + nz * c[0][2], b = nx * c[1][0] + ny * c[1][1] + nz * c[1][2], q = l2 * (nx * nx + ny * ny + nz * nz);
        if (a * b > 0.0f && a * a > q && b * b > q) return true;
    }
    f32 ex = ux, ey = uy, ez = uz, o;                      /* 0 -> u, u -> v, v -> 0 */
    for (int k = 0;; k++) {
        const f32 mx = ey * nz - ez * ny, my = ez * nx - ex * nz, mz = ex * ny - ey * nx;
        if (k == 1) { const f32 a = mx * ux + my * uy + mz * uz, b = mx * vx + my * vy + mz * vz; o = a > b ? a : b; } else o = 0.0f;
        const f32 a = mx * c[0][0] + my * c[0][1] + mz * c[0][2] - o, b = mx * c[1][0] + my * c[1][1] + mz * c[1][2] - o, q = l2 * (mx * mx + my * my + mz * mz);
        if (a > 0.0f && b > 0.0f && a * a > q && b * b > q) return true;
        if (k == 0) { ex = vx - ux; ey = vy - uy; ez = vz - uz; } else if (k == 1) { ex = -vx; ey = -vy; ez = -vz; } else return false;
    }
}
extern "C" void func_00568BE0(u32 a, u32 b, u32 in, u32 out) {   /* argmask: 4 0 0 - */
    static dc_ic_t ic[3];
    struct { u32 st[8]; f32 v[2][48]; f32 sep[4]; f32 r[16]; f32 n[4], p[4], d[4]; f32 cp[4], cn[4]; u32 cb[4]; uint8_t f[16]; } w __attribute__((aligned(16)));
    func_0054D210(P(w.r), W(a + 8), W(b + 8));
    const u32 sa = W(a), sb = W(b);
    if (W(sb + 0xC) == 5 && W(sa) == 0x85F910u &&
        far_tri((const f32 *)(uintptr_t)sa, (const f32 *)(uintptr_t)sb, w.r, F(sa + 0x14) + F(sa + 0x10) + F(sb + 0x10) + F(in + 4) + 0.02f)) return;
    (W(sb + 0xC) == 5 ? func_006220A0 : func_00622470)(P(w.f), sa, sb, P(w.r));
    const u32 na = w.f[8], nb = w.f[9];
    w.st[0] = na; w.st[1] = nb; w.st[2] = w.f[10] & 15; w.st[3] = w.f[10] >> 4; w.st[4] = 0; w.st[5] = 0;
    ((fn4)mips_ic(&ic[0], W(W(sa) + 0x3C)))(sa, P(w.f), na, P(w.v[0]));
    ((fn4)mips_ic(&ic[1], W(W(sb) + 0x3C)))(sb, P(w.f) + 2 * w.st[0], w.st[1], P(w.v[1]));
    if (func_0061EFE0(P(w.st), sa, sb, P(w.r), P(w.sep))) return;
    func_00620900(P(w.st), P(w.sep), P(w.n));
    const f32 ra = F(sa + 0x10), d = w.d[0] - ra - F(sb + 0x10);
    if (!(d < F(in + 4))) return;
    const f32 x = w.n[0], y = w.n[1], z = w.n[2], *r = w.r;
    const f32 dx = w.p[0] + -ra * x + -d * x - r[12], dy = w.p[1] + -ra * y + -d * y - r[13], dz = w.p[2] + -ra * z + -d * z - r[14];
    const f32 lx = dx * r[0] + dy * r[1] + dz * r[2], ly = dx * r[4] + dy * r[5] + dz * r[6], lz = dx * r[8] + dy * r[9] + dz * r[10];
    const f32 *m = (const f32 *)(uintptr_t)W(b + 8), *q = (const f32 *)(uintptr_t)W(a + 8);
    for (int i = 0; i < 3; i++) {
        w.cp[i] = m[12 + i] + (lx * m[i] + ly * m[4 + i] + lz * m[8 + i]);
        w.cn[i] = x * q[i] + y * q[4 + i] + z * q[8 + i];
    }
    w.cp[3] = 0.0f; w.cn[3] = d; w.cb[0] = a; w.cb[1] = b;
    ((u32 (*)(u32, u32))mips_ic(&ic[2], W(W(out) + 0xC)))(out, P(w.cp));
}
