/* func_005AFA40 (manifold, bodies and factors, with a pair header, schema cursor) -- Havok: the solver schemas of a contact manifold: a
 * row for each point (types 0xF, 0x11, or two in one, 0x13), then the friction at their middle (0x15, with turning 0x16). The original
 * builds each row in VU0 micro code (vcallms 0x808 and 0x8D8, program at 0x753CF0), whose translation copied all VU0 registers in and out.
 * Same operations in the same order. VU0 registers are not written: they are scratch.
 * Verification: tests/asm_c/test_hkcontact.sh (translated original with its translated micro program against this, host). */
#pragma GCC optimize("O2", "no-ivopts", "no-move-loop-invariants")
#include "hk_vu.h"
/* body (0x80 bytes, as f32): inverse inertia +12, inverse mass +15, centre +16, rows of world -> local +20, +24, +28 */
enum { INV = 12, IMASS = 15, COM = 16, ROT = 20 };

IN v3 local(const f32 *m, v3 v) {
    m = at(m, ROT); v3 r;
    r.x = ld(m) * v.x; r.y = ld(m) * v.x; r.z = ld(m) * v.x; skip(m, 1);
    r.x = r.x + ld(m) * v.y; r.y = r.y + ld(m) * v.y; r.z = r.z + ld(m) * v.y; skip(m, 1);
    r.x = r.x + ld(m) * v.z; r.y = r.y + ld(m) * v.z; r.z = r.z + ld(m) * v.z;
    return r;
}
IN v3 minus(const f32 *p, const f32 *q) { q = at(q, COM); v3 r; r.x = ld(p) - ld(q); r.y = ld(p) - ld(q); r.z = ld(p) - ld(q); return r; }
/* a row: normal n at point p; both arms in body space; b's fourth lane: the effective mass's inverse, a's: k over it (micro 0x808) */
static __attribute__((noinline)) void make_row(const f32 *A, const f32 *B, const f32 *p, const f32 *np, f32 k, f32 *o) {
    const v3 n = { np[0], np[1], np[2] };
    const v3 a = local(A, cross(minus(p, A), n)), b = local(B, cross(n, minus(p, B)));
    const f32 *i = at(A, INV), *j = at(B, INV); const f32 ma = *at(A, IMASS), mb = *at(B, IMASS);
    const f32 xx = n.x * n.x, yy = n.y * n.y, zz = n.z * n.z;
    const f32 x = ((xx * ma + xx * mb) + a.x * (a.x * ld(i))) + b.x * (b.x * ld(j));
    const f32 y = ((yy * ma + yy * mb) + a.y * (a.y * ld(i))) + b.y * (b.y * ld(j));
    const f32 z = ((zz * ma + zz * mb) + a.z * (a.z * ld(i))) + b.z * (b.z * ld(j));
    const f32 s = (x + z) + y;
    st(o, n.x); st(o, n.y); st(o, n.z); o = at(o, 1);
    st(o, a.x); st(o, a.y); st(o, a.z); st(o, 0.0f + divf(k, s));
    st(o, b.x); st(o, b.y); st(o, b.z); st(o, 0.0f + s);
}
/* the angular row about the normal v (micro 0x8D8): a at o, b at o + 4 */
IN void make_turn(const f32 *A, const f32 *B, const f32 *v, f32 k, f32 *o) {
    const v3 n = { v[0], v[1], v[2] }, m = { 0.0f - n.x, 0.0f - n.y, 0.0f - n.z }; const v3 a = local(A, n), b = local(B, m);
    const f32 *i = at(A, INV), *j = at(B, INV);
    const f32 x = a.x * (a.x * ld(i)) + b.x * (b.x * ld(j)), y = a.y * (a.y * ld(i)) + b.y * (b.y * ld(j)), z = a.z * (a.z * ld(i)) + b.z * (b.z * ld(j));
    const f32 s = (x + z) + y;
    st(o, a.x); st(o, a.y); st(o, a.z); st(o, 0.0f + divf(k, s)); st(o, b.x); st(o, b.y); st(o, b.z); st(o, 0.0f + s);
}
/* how an impulse along row r moves row q */
IN f32 couple(const f32 *A, const f32 *B, const f32 *r, const f32 *q) {
    const f32 ma = *at(A, IMASS), mb = *at(B, IMASS); const f32 *i = at(A, INV); r = at(r, 0); q = at(q, 0); f32 t;
    t = ld(r) * ld(q); f32 x = t * ma + t * mb; t = ld(r) * ld(q); f32 y = t * ma + t * mb; t = ld(r) * ld(q); f32 z = t * ma + t * mb; skip(r, 1); skip(q, 1);
    x = x + (ld(r) * ld(q)) * ld(i); y = y + (ld(r) * ld(q)) * ld(i); z = z + (ld(r) * ld(q)) * ld(i); skip(r, 1); skip(q, 1); i = at(B, INV);
    x = x + (ld(r) * ld(q)) * ld(i); y = y + (ld(r) * ld(q)) * ld(i); z = z + (ld(r) * ld(q)) * ld(i);
    return (x + z) + y;
}
/* the inverse of the two rows' mass matrix into their fourth lanes and r[24] */
IN f32 invert(f32 *r, f32 *q, f32 c, f32 k) {
    const f32 a = r[11], b = q[11], d = divf(k, a * b - c * c), o = -c * d;
    r[11] = b * d; q[11] = a * d; return o;
}

extern "C" void func_005AFA40(u32 m, u32 in_, u32 head, u32 out) {   /* argmask: 4 0 0 - */
    const f32 *in = FP(in_); f32 *t = FP(U32(out)), *pt = FP(m + 0x30); f32 *f = FP(m + 0x10);
    const s32 n = U16(m + 4); const u32 stride = U8(m + 0xA); const f32 one_n = divf(1.0f, (f32)n);
    u32 pr = m + 0x30 + U16(m + 6) * 32u; const f32 *tab = FP(0x81B710);
    if (head & 0xFF) {
        U8(P(t)) = 1; U16(P(t) + 4) = (uint16_t)U32(in_ + 0x50); U16(P(t) + 6) = (uint16_t)U32(in_ + 0x54); U32(t + 3) = U32(in_ + 0x48);
        U8(P(t) + 1) = (uint8_t)stride; U32(t + 2) = pr; t += 4;
    }
    const f32 *A = FP(U32(in_ + 0x30)), *B = FP(U32(in_ + 0x34)); const f32 deep = -*FP(0x7735B4), rest = *FP(0x7735B0);
    f32 C[4] = { 0.0f, 0.0f, 0.0f, 0.0f }, N[4] = { 0.0f, 0.0f, 0.0f, 0.0f }, fric = 0.0f, push = 0.0f;
    const f32 *q = pt; s32 i = 0;
    do {
        __builtin_prefetch(q + 8);
        const u32 pair = U8(pr + 0xF) & 2; const f32 *pf = FP(pr);
        make_row(A, B, q, q + 4, in[8], t);
        f32 e = pf[4]; const f32 lim = in[3] * rest; f32 d = q[7] - e; const f32 low = e * deep, v = -pf[1] - d;
        fric = fric + tab[U8(pr + 0xC)]; push = push + pf[0];
        const f32 g = low < lim ? low : lim;
        e = e + g; d = d - g;
        if (lim + (g + g) < v) { d = d + v; e = e - v; }
        *FP(pr + 0x10) = e < -1.1920929e-7f ? e : -1.1920929e-7f;
        t[3] = -d * in[7];
        for (int k = 0; k < 4; k++) { C[k] = C[k] + q[k]; N[k] = N[k] + q[4 + k]; }
        if (!pair) {
            const u32 w = U8(pr + 0xE);
            U8(P(t)) = w ? 0x11 : 0xF; if (w) t[11] = tab[w];
            t += 12;
        } else {
            f32 *r = t - 12; const f32 c = couple(A, B, r, t) * 0.99f;
            r[24] = invert(r, t, c, in[8]); U8(P(r)) = 0x13; t += 16;
        }
        i++; pr += stride; q += 8;
    } while (i < n);
    f32 mu = (push * fric) * one_n;
    if (0.0f < mu) {
        const f32 nn = one_n * one_n; const v3 s = { N[0], N[1], N[2] }; const f32 l = len2(s);
        if (0.9999f < l * nn) cp4(N, pt + 4);
        else if (0.1f < l) { const f32 k = rsqrt1(l); N[0] = N[0] * k; N[1] = N[1] * k; N[2] = N[2] * k; }
        else {
            cp4(N, pt + 4); const v3 w = { N[0], N[1], N[2] };
            if (len2(w) < 0.9f) { mu = 0.0f; N[0] = N[2] = N[3] = 0.0f; N[1] = 1.0f; }
        }
        const v3 nv = { N[0], N[1], N[2] }; const f32 *ax = FP(0x76D680 + U16(m + 0x12) * 16u); v3 av = { ax[0], ax[1], ax[2] }, tv = cross(av, nv);
        if (!(0.1f < len2(tv))) {   /* the kept axis is too near the normal: another, its impulses forgotten */
            const f32 x = fabsf(nv.x), y = fabsf(nv.y), z = fabsf(nv.z); const u32 w = x < y ? (x < z ? 0 : 2) : y < z ? 1 : 2;
            U16(m + 0x12) = (uint16_t)w; U32(f + 3) = 0; U32(f + 5) = 0;
            ax = FP(0x76D680 + w * 16); av.x = ax[0]; av.y = ax[1]; av.z = ax[2]; tv = cross(av, nv);
        }
        f32 T[4], U[4]; f32 k = rsqrt1(len2(tv));
        tv.x = tv.x * k; tv.y = tv.y * k; tv.z = tv.z * k; T[0] = tv.x; T[1] = tv.y; T[2] = tv.z;
        for (int j = 0; j < 4; j++) C[j] = C[j] * one_n;
        const v3 uv = cross(nv, tv); U[0] = uv.x; U[1] = uv.y; U[2] = uv.z;
        f32 *r = t, *r2 = t + 12;
        make_row(A, B, C, U, in[8], r); r[3] = f[3] * in[9];
        make_row(A, B, C, T, in[8], r2); r2[3] = f[5] * in[9];
        const f32 o = invert(r, r2, couple(A, B, r, r2), in[8]), lim = mu * in[6];
        U8(P(r)) = 0x15; r[24] = o; U32(r + 26) = P(f + 2); r[25] = lim; t += 28;
        if (n >= 2) {
            if (U16(f) & 4) {   /* the points' mean distance from their middle, once */
                f32 d = 0.0f; const f32 *p = pt;
                for (s32 j = n; j > 0; j--, p += 8) { const v3 w = { p[0] - C[0], p[1] - C[1], p[2] - C[2] }; d = d + (0.0f + __builtin_sqrtf(fabsf(len2(w)))); }
                d = d * one_n; f[1] = d;
                if (d < 9.9999999747524e-7f) goto end;
                U16(f) = U16(f) & 0xFFFBu;
            }
            const f32 w = f[1];
            make_turn(A, B, N, in[8], r + 24); r[27] = r[27] * divf(1.0f, w); r[31] = f[7] * in[9];
            r[32] = o; r[33] = lim; r[34] = w; U32(r + 35) = P(f + 2); U8(P(r)) = 0x16; t = r + 36;
        }
    }
end:
    U32(out) = P(t);
}
