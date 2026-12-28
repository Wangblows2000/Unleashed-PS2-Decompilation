/* func_00568BE0 (body a, body b, input, collector) -- (bin2asm, no decomp source): closest points of two convex shapes: first features
 * (func_006220A0 for a triangle, type 5; else func_00622470), the separating search func_0061EFE0 and its result func_00620900; a distance
 * below the input's +4 goes to the collector as a contact {point on b, normal, distance, a, b}. The point goes into b's space and back, as in
 * the original. The two debug timer entries (0x872F68, never with room) are left out.
 * A capsule (the player) farther from a triangle than any contact counts: the search is not made, its result would be dropped (far_tri).
 * A proxy that the solver turns casts twice from one place against the same triangles, and a proxy at rest does it again in the next update: the
 * last answers for a capsule and a triangle are kept (cp_place: capsule, both transforms; cp_tri: the corners and the answer in the world, which
 * does not depend on the input's tolerance except for far_tri's yes).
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
#define PLACES 6           /* 1 KB */
#define TRIS 32            /* 2.3 KB */
#define CP_NONE 0x7F800000u   /* cp_tri.c[6]: apart by the search */
struct cp_place { u32 h, k[41]; };
struct cp_tri { u32 id; u32 v[9]; u32 c[7]; f32 lim; };   /* c: point, normal, distance; lim > 0: far_tri's yes for up to this */
static cp_place places[PLACES] __attribute__((aligned(32)));
static cp_tri tris[TRIS] __attribute__((aligned(32)));
static u32 place_id;       /* the last one given out: id % PLACES is its slot, a slot's ids are never used again */
static u32 place_ids[PLACES];
/* the place's words against k; put: into it */
static inline __attribute__((always_inline)) bool place_key(u32 *k, u32 sa, u32 sb, u32 ma, u32 mb, bool put) {
    static const uint8_t at[4] = { 0x20, 0x30, 0x40, 0x50 };   /* the ends, the two axes of the caps */
    u32 d = 0;
#define KW(x) do { const u32 x_ = (x); if (put) *k++ = x_; else d |= *k++ ^ x_; } while (0)
    for (int i = 0; i < 0x40; i += 16) { KW(W(ma + i)); KW(W(ma + i + 4)); KW(W(ma + i + 8)); }
    if (d) return false;
    for (int i = 0; i < 0x40; i += 16) { KW(W(mb + i)); KW(W(mb + i + 4)); KW(W(mb + i + 8)); }
    if (d) return false;
    for (int i = 0; i < 4; i++) { const u32 p = sa + at[i]; KW(W(p)); KW(W(p + 4)); KW(W(p + 8)); }
    KW(W(sa + 0x10)); KW(W(sa + 0x14)); KW(W(sb)); KW(W(sb + 0x10)); KW(sa);
    return !d;
}
static __attribute__((noinline)) u32 place_of(u32 sa, u32 sb, u32 ma, u32 mb) {
    const u32 h = W(ma + 0x30) ^ W(ma + 0x34) << 3 ^ W(ma + 0x38) << 7 ^ W(mb + 0x30) << 11 ^ W(mb) << 5 ^ sa;
    u32 n = place_id % PLACES;
    for (int i = 0; i < PLACES; i++) {   /* the newest first */
        if (places[n].h == h && place_ids[n] && place_key(places[n].k, sa, sb, ma, mb, false)) return place_ids[n];
        n = n ? n - 1 : PLACES - 1;
    }
    const u32 id = ++place_id;
    n = id % PLACES;
    places[n].h = h; place_key(places[n].k, sa, sb, ma, mb, true);
    return place_ids[n] = id;
}
extern "C" void func_00568BE0(u32 a, u32 b, u32 in, u32 out) {   /* argmask: 4 0 0 - */
    static dc_ic_t ic[3];
    struct { u32 st[8]; f32 v[2][48]; f32 sep[4]; f32 r[16]; f32 n[4], p[4], d[4]; f32 cp[4], cn[4]; u32 cb[4]; uint8_t f[16]; } w __attribute__((aligned(16)));
    const u32 sa = W(a), sb = W(b);
    cp_tri *e = nullptr;
    f32 lim = 0.0f;
    if (W(sb + 0xC) == 5 && W(sa) == 0x85F910u) {
        lim = F(sa + 0x14) + F(sa + 0x10) + F(sb + 0x10) + F(in + 4) + 0.02f;
        if (!*(const uint8_t *)(uintptr_t)(sb + 0x17)) {
            const u32 id = place_of(sa, sb, W(a + 8), W(b + 8)), *v = &W(sb + 0x20);
            const u32 h = v[0] ^ v[5] >> 3 ^ v[10] >> 5 ^ v[2] >> 7;
            e = &tris[(h ^ h >> 9 ^ h >> 17) % TRIS];
            u32 d = e->id ^ id;
            for (int i = 0; i < 3 && !d; i++) d = (e->v[3 * i] ^ v[4 * i]) | (e->v[3 * i + 1] ^ v[4 * i + 1]) | (e->v[3 * i + 2] ^ v[4 * i + 2]);
            if (!d) {
                if (e->lim > 0.0f) { if (lim <= e->lim) return; }
                else {
                    if (e->c[6] == CP_NONE) return;
                    const f32 dist = *(const f32 *)&e->c[6];
                    if (!(dist < F(in + 4))) return;
                    for (int i = 0; i < 3; i++) { ((u32 *)w.cp)[i] = e->c[i]; ((u32 *)w.cn)[i] = e->c[3 + i]; }
                    w.cn[3] = dist;
                    goto tell;
                }
            }
            e->id = id;
            for (int i = 0; i < 3; i++, v += 4) { e->v[3 * i] = v[0]; e->v[3 * i + 1] = v[1]; e->v[3 * i + 2] = v[2]; }
        }
    }
    func_0054D210(P(w.r), W(a + 8), W(b + 8));
    if (lim != 0.0f && far_tri((const f32 *)(uintptr_t)sa, (const f32 *)(uintptr_t)sb, w.r, lim)) { if (e) e->lim = lim; return; }
    if (e) { e->lim = 0.0f; e->c[6] = CP_NONE; }
    {
    (W(sb + 0xC) == 5 ? func_006220A0 : func_00622470)(P(w.f), sa, sb, P(w.r));
    const u32 na = w.f[8], nb = w.f[9];
    w.st[0] = na; w.st[1] = nb; w.st[2] = w.f[10] & 15; w.st[3] = w.f[10] >> 4; w.st[4] = 0; w.st[5] = 0;
    ((fn4)mips_ic(&ic[0], W(W(sa) + 0x3C)))(sa, P(w.f), na, P(w.v[0]));
    ((fn4)mips_ic(&ic[1], W(W(sb) + 0x3C)))(sb, P(w.f) + 2 * w.st[0], w.st[1], P(w.v[1]));
    if (func_0061EFE0(P(w.st), sa, sb, P(w.r), P(w.sep))) return;
    func_00620900(P(w.st), P(w.sep), P(w.n));
    const f32 ra = F(sa + 0x10), d = w.d[0] - ra - F(sb + 0x10);
    if (!e && !(d < F(in + 4))) return;
    const f32 x = w.n[0], y = w.n[1], z = w.n[2], *r = w.r;
    const f32 dx = w.p[0] + -ra * x + -d * x - r[12], dy = w.p[1] + -ra * y + -d * y - r[13], dz = w.p[2] + -ra * z + -d * z - r[14];
    const f32 lx = dx * r[0] + dy * r[1] + dz * r[2], ly = dx * r[4] + dy * r[5] + dz * r[6], lz = dx * r[8] + dy * r[9] + dz * r[10];
    const f32 *m = (const f32 *)(uintptr_t)W(b + 8), *q = (const f32 *)(uintptr_t)W(a + 8);
    for (int i = 0; i < 3; i++) {
        w.cp[i] = m[12 + i] + (lx * m[i] + ly * m[4 + i] + lz * m[8 + i]);
        w.cn[i] = x * q[i] + y * q[4 + i] + z * q[8 + i];
    }
    w.cn[3] = d;
    if (e) {
        for (int i = 0; i < 3; i++) e->c[i] = ((const u32 *)w.cp)[i];
        for (int i = 0; i < 4; i++) e->c[3 + i] = ((const u32 *)w.cn)[i];
        if (!(d < F(in + 4))) return;
    }
    }
tell:
    w.cp[3] = 0.0f; w.cb[0] = a; w.cb[1] = b;
    ((u32 (*)(u32, u32))mips_ic(&ic[2], W(W(out) + 0xC)))(out, P(w.cp));
}
