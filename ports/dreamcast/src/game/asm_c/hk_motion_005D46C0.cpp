/* func_005D46C0 (info, step, gravity, motions, n, off) -- Havok, step of n rigid motions without contacts (motion = motions[i] + off), and the
 * parts it shares with func_005D66B0 (hk_motion.h). By type (+8): 7 skipped; 8 / other: gravity; 8 / 9 / other: damping (1 - dt d, not
 * below 0); 8: keeps the angular momentum. Then velocities beyond the limits (NaN too) are reset, the speed is clamped, position and
 * rotation (half-angle delta, cosine polynomial, normalised) move, the matrix follows. Every 4th step the rest records: energy maximum,
 * and the count goes up while position and packed rotation stay near the record, or the record starts again.
 * Returns the smallest over the motions of the larger rest count (0x7FFFFFFF if none).
 * Same float operations in the same order as the original. Verification: tests/asm_c/test_hkmotion.sh (translated originals, host). */
#pragma GCC optimize("O2", "no-ivopts")
#include "hk_motion.h"
IN u32 packed(f32 q, int k) { return (bits(q * FP(0x00819890u)[k] + FP(0x00819880u)[k]) >> 6) & 0xFFu; }
extern "C" void hk_motion_clamp(u32 a, f32 m) {
    f32 *v = FP(a); const f32 *p = v; const f32 x = ld(p), y = ld(p), z = ld(p), l = (x * x + y * y) + z * z;
    if (l <= m * m) return;
    const f32 s = m * rsqrt1(l), w = *p; f32 *o = at(v, 0); st(o, x * s); st(o, y * s); st(o, z * s); st(o, w * s);
    if (l != l) reset(v);
}
extern "C" void hk_motion_move(u32 step, u32 M, f32 *v) {
    __builtin_prefetch(FP(M + 0x80));
    const f32 dt = *FP(step + 8), last = *FP(step + 0xC); f32 px, py, pz;
    { const f32 m = VMAX(M, 0xBC), l = (v[0] * v[0] + v[1] * v[1]) + v[2] * v[2];
      if (!(l <= m * m)) { const f32 s = m * rsqrt1(l); for (int k = 0; k < 4; k++) v[k] = v[k] * s; } }
    { f32 *c = FP(M + 0x60), *o = at(c, -4); const f32 *i = at((const f32 *)c, 0); const f32 x = ld(i), y = ld(i), z = ld(i);
      st(o, x); st(o, y); st(o, z); st(o, *FP(step)); st(o, px = x + dt * v[0]); st(o, py = y + dt * v[1]); st(o, pz = z + dt * v[2]); st(o, last); }
    f32 qx, qy, qz, qw;
    { const f32 *i = FP((M + 0x80) & ~15u); f32 *o = FP(M + 0x70); qx = ld(i); qy = ld(i); qz = ld(i); qw = ld(i); st(o, qx); st(o, qy); st(o, qz); st(o, qw); }
    __builtin_prefetch(FP(M + 0xA0));
    const f32 h = 0.5f * dt; f32 dx = h * v[4], dy = h * v[5], dz = h * v[6], dw, x = fl(0x3ECF817Au) * ((dx * dx + dy * dy) + dz * dz);   /* 4 / pi^2 */
    { f32 lim = dt * VMAX(M, 0xBD); if (0.9f < lim) lim = 0.9f;
      const f32 l2 = lim * lim;
      if (!(x <= l2)) { const f32 s = lim * rsqrt1(x); for (int k = 4; k < 8; k++) v[k] = v[k] * s; dx = dx * s; dy = dy * s; dz = dz * s; x = l2; }
      const f32 x2 = x * x, a = 1.0f - fl(0x3F52ACB8u) * x, b = a - fl(0x3E05A965u) * x2; dw = b - x2 * (fl(0x3D35E52Au) * x); }
    f32 nx = ((dy * qz - dz * qy) + dw * qx) + qw * dx, ny = ((dz * qx - dx * qz) + dw * qy) + qw * dy, nz = ((dx * qy - dy * qx) + dw * qz) + qw * dz;
    f32 nw = dw * qw - ((dx * qx + dy * qy) + dz * qz);
    { f32 *o = FP(M + 0xA0); st(o, dx + dx); st(o, dy + dy); st(o, dz + dz); st(o, fl(0x40490FDBu) * __builtin_sqrtf(fabsf(x))); }
    { const f32 l = (nz * nz + (nx * nx + ny * ny)) + nw * nw, s = l == 0.0f ? 0.0f : rsqrt1(l); nx = nx * s; ny = ny * s; nz = nz * s; nw = nw * s; }
    f32 *o = FP(M + 0x80); st(o, nx); st(o, ny); st(o, nz); st(o, nw);
    const f32 *c = o; const f32 cx = ld(c), cy = ld(c), cz = ld(c);
    const f32 x2 = nx + nx, y2 = ny + ny, z2 = nz + nz, xx = x2 * nx, xy = y2 * nx, xz = z2 * nx, yy = y2 * ny, yz = z2 * ny, zz = z2 * nz,
              xw = x2 * nw, yw = y2 * nw, zw = z2 * nw;
    const f32 a0 = 1.0f - (yy + zz), a1 = xy + zw, a2 = xz - yw, b0 = xy - zw, b1 = 1.0f - (xx + zz), b2 = yz + xw, c0 = xz + yw, c1 = yz - xw, c2 = 1.0f - (xx + yy);
    o = FP(M + 0x10);
    st(o, a0); st(o, a1); st(o, a2); st(o, 0.0f); st(o, b0); st(o, b1); st(o, b2); st(o, 0.0f); st(o, c0); st(o, c1); st(o, c2); st(o, 0.0f);
    st(o, px - ((cx * a0 + cy * b0) + cz * c0)); st(o, py - ((cx * a1 + cy * b1) + cz * c1)); st(o, pz - ((cx * a2 + cy * b2) + cz * c2)); st(o, last - 0.0f);
}
extern "C" void hk_motion_spin(u32 M, const f32 *L) {
    const f32 *a = FP(M + 0x10), *i = FP(M + 0xC0); f32 u[3], *o = u; const f32 x = L[0], y = L[1], z = L[2];
    for (int k = 3; k; k--) { f32 r = x * ld(a); r = r + y * ld(a); r = r + z * ld(a); skip(a, 1); st(o, r * ld(i)); }
    turned(M, u[0], u[1], u[2], FP(M + 0xE0)); U32(M + 0xEC) = 0;
}
extern "C" s32 hk_motion_rest(u32 info, u32 M, s32 best) {
    const u32 c = U8(M + 9) + 1u; u32 slot = 0; U8(M + 9) = c;
    if (c & 3) goto done;
    if (!(c & 15)) {
        if (c == 256) { U8(M + 9) = 255; goto done; }
        U8(M + 9) = 0; slot = 1;
    }
    {
        f32 d = *FP(M + 0xB0); if (1.0f < d) d = 1.0f;
        const f32 *v = FP(M + 0xD0); const f32 lx = ld(v), ly = ld(v), lz = ld(v); skip(v, 1); const f32 wx = ld(v), wy = ld(v), wz = ld(v);
        const f32 e = ((lx * lx + ly * ly) + lz * lz) + ((wx * wx + wy * wy) + wz * wz) * (d * d);
        f32 *S = FP(M + 0xF0 + 16 * slot); if (S[3] <= e) S[3] = e;
        const u32 lim = info + 28u * U8(M + 0xBE) + 100u, rec = M + 0x110 + 4 * slot, cnt = M + 0xA + 2 * slot, tag = (u32)U8(info + slot + 293) << 14;
        const f32 *p = FP(M + 0x60); const f32 dx = S[0] - ld(p), dy = S[1] - ld(p), dz = S[2] - ld(p); skip(p, 5);
        const f32 qx = ld(p), qy = ld(p), qz = ld(p), qw = ld(p); const u32 n = U16(cnt) & 127u;
        bool keep = (dx * dx + dy * dy) + dz * dz <= *FP(lim + 4 * slot + 0x10);
        if (keep) {
            const u32 k = U32(rec); const f32 s = fl(0x3C0CCCCDu);
            const f32 ex = s * (f32)((s32)(k & 255u) - 128) - qx, ey = s * (f32)((s32)(k >> 8 & 255u) - 128) - qy,
                      ez = s * (f32)((s32)(k >> 16 & 255u) - 128) - qz, ew = s * (f32)((s32)(k >> 24) - 128) - qw;
            keep = (ez * ez + (ex * ex + ey * ey)) + ew * ew <= fl((u32)U16(lim + 2 * slot + 0x18) << 16);
        }
        if (keep) U16(cnt) = ((n + 1u) - (n >> 6)) | n << 7 | tag;
        else {
            U16(cnt) = n << 7 | tag;
            const u32 *a = (const u32 *)(uintptr_t)((M + 0x60) & ~15u); u32 *b = (u32 *)S; const u32 r = a[0], t = a[1], w = a[2]; b[0] = r; b[1] = t; b[2] = w; b[3] = 0;
            U32(rec) = packed(qx, 0) | packed(qy, 1) << 8 | packed(qz, 2) << 16 | packed(qw, 3) << 24;
        }
    }
done:
    const s32 a = U16(M + 0xC) & 127, b = U16(M + 0xA) & 127, m = a < b ? b : a;
    return best < m ? best : m;
}
IN void damp(f32 *v, f32 dt, f32 d) { f32 k = 1.0f - dt * d; if (!(0.0f <= k)) k = 0.0f; for (int i = 0; i < 4; i++) v[i] = v[i] * k; }
extern "C" u32 func_005D46C0(u32 info, u32 step, u32 grav, u32 list, u32 n, u32 off) {   /* argmask: 6 0 0 - */
    s32 best = 0x7FFFFFFF;
    for (s32 i = (s32)n; i > 0; i--, list += 4) {
        const u32 M = U32(list) + off, ty = U8(M + 8);
        if (ty == 7) continue;
        f32 v[8], L[3] = { 0, 0, 0 }; cp4(v, FP(M + 0xD0)); cp4(v + 4, FP(M + 0xE0));
        if (ty != 9 && ty != 6) { const f32 *g = FP(grav); for (int k = 0; k < 4; k++) v[k] = v[k] + g[k]; }
        if (ty != 6) { const f32 dt = *FP(step + 8); damp(v, dt, *FP(M + 0xB4)); damp(v + 4, dt, *FP(M + 0xB8)); }
        if (ty == 8) {
            const f32 *a = FP(M + 0x10); f32 w[3], *o = w; const f32 x = v[4], y = v[5], z = v[6];
            for (int k = 3; k; k--) { f32 r = x * ld(a); r = r + y * ld(a); r = r + z * ld(a); skip(a, 1); st(o, r); }
            momentum(M, w[0], w[1], w[2], L);
        }
        limited(v);
        hk_motion_move(step, M, v); cp4(FP(M + 0xD0), v); cp4(FP(M + 0xE0), v + 4);
        if (ty == 8) { hk_motion_spin(M, L); hk_motion_clamp(M + 0xD0, VMAX(M, 0xBC)); hk_motion_clamp(M + 0xE0, VMAX(M, 0xBD)); }
        best = hk_motion_rest(info, M, best);
    }
    return (u32)best;
}
