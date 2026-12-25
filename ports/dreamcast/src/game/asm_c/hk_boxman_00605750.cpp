/* func_00605750 (box pair, manifold) -- Havok, box against box: the points kept from the last step again, then, if the normal has turned or
 * the manifold is not complete, new ones: the nearest features (0x603330, 0x603F50) and the corners of the face that touches.
 * pair: hk_boxbox_005F4700.cpp. manifold: 8 points of 4 bytes {feature, signs, id}: 0-2 corner of b on that face of a, 4-6 corner of a on
 * face - 4 of b, above an edge pair; signs: bits 5-7 the corner (table 0x826E30), bit 3 the side of the face; +0x20 corner points,
 * +0x21 points, +0x22 complete, +0x23 the normal at +0x30 (in a) and packed in b at +0x24 is valid.
 * The original has the corner test and the point's set-up inlined eleven times, 15 KB; here each is one function.
 * Verification: tests/asm_c/test_hkboxman.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_manifold.h"
extern "C" { u32 func_00603330(u32, u32); u32 func_0054F7E0(u32, u32, u32); u32 func_0054F8E0(u32); u32 func_00564A20(u32, u32); u32 func_00564940(u32, u32, u32, u32);
             u32 func_00604E30(u32, u32, u32); u32 func_00603F50(u32, u32, u32, u32); u32 func_00602EB0(u32, u32, u32, u32); }
enum { ENV = 8, DISP = 12, RES = 16, MA = 20, MB = 24, ROT = 0x20, POS = 0x50, HA = 0x60, HB = 0x70, TOL = 0x80, INA = 0x90, INB = 0xA0, NEAR = 0xB0, PA = 0xC0, PB = 0xD0 };
struct hit { f32 p[4], sign, dist; };
struct feat { f32 pa[4], pb[4], n[4], sign, dist; u32 type, pad; } __attribute__((aligned(16)));
/* {x, y, z} against the three rows, or the three columns, of m */
IN v3 rows3(f32 x, f32 y, f32 z, const f32 *m) {
    m = at(m, 0); v3 r;
    r.x = x * ld(m); r.x = r.x + y * ld(m); r.x = r.x + z * ld(m); skip(m, 1);
    r.y = x * ld(m); r.y = r.y + y * ld(m); r.y = r.y + z * ld(m); skip(m, 1);
    r.z = x * ld(m); r.z = r.z + y * ld(m); r.z = r.z + z * *m; return r;
}
IN v3 cols3(f32 x, f32 y, f32 z, const f32 *m) {
    m = at(m, 0); v3 r = { x * ld(m), x * ld(m), x * ld(m) }; skip(m, 1);
    r.x = r.x + y * ld(m); r.y = r.y + y * ld(m); r.z = r.z + y * ld(m); skip(m, 1);
    r.x = r.x + z * ld(m); r.y = r.y + z * ld(m); r.z = r.z + z * *m; return r;
}
#define FAR static __attribute__((noinline)) void
FAR rows(f32 *o, f32 x, f32 y, f32 z, const f32 *m, f32 w) { const v3 v = rows3(x, y, z, m); st(o, v.x); st(o, v.y); st(o, v.z); *o = w; }
FAR cols(f32 *o, const f32 *p, const f32 *m, f32 w) { const f32 x = ld(p), y = ld(p), z = *p; const v3 v = cols3(x, y, z, m); st(o, v.x); st(o, v.y); st(o, v.z); *o = w; }
FAR moved(f32 *o, const f32 *p, u32 m) { const f32 x = ld(p), y = ld(p), z = *p; xpoint(o, x, y, z, FP(m)); }
static __attribute__((noinline)) f32 dotp(const f32 *a, const f32 *b) { f32 r = ld(a) * ld(b); r = r + ld(a) * ld(b); return r + *a * *b; }

/* the corner of a feature 0-2, 4-6 (p: in its own box) and its distance from the face; false: beside the face */
static __attribute__((noinline)) bool corner(u32 s, u32 type, u32 sg, hit *h) {
    const bool ofa = type >= 3; const f32 *t = FP(0x826E30u + ((sg & 0xE0) >> 1)), *e = FP(s + (ofa ? HA : HB)); f32 *o = h->p;
    const f32 x = ld(e) * ld(t), y = ld(e) * ld(t), z = *e * *t; st(o, x); st(o, y); st(o, z);
    f32 q[4]; const f32 *lim, *face;
    if (ofa) { const f32 *c = FP(s + POS); const f32 a = x - ld(c), b = y - ld(c); rows(q, a, b, z - *c, FP(s + ROT), 0.0f); lim = FP(s + INB); face = FP(s + HB); }
    else { moved(q, h->p, s + ROT); lim = FP(s + INA); face = FP(s + HA); }
    { const f32 *v = q; for (int k = 3; k; k--) if (!(fabsf(ld(v)) < ld(lim))) return false; }
    const f32 g = fl(0x3F800000u | (sg & 8) << 28); const int k = ofa ? (int)type - 4 : (int)type;
    h->sign = g; h->dist = (ofa ? -g : g) * q[k] - face[k]; return true;
}
/* a contact at a corner */
static __attribute__((noinline)) void point(u32 s, u32 c, u32 type, const f32 *p, f32 sign, f32 dist) {
    const bool ofa = type >= 3; const f32 *n = FP(U32(s + (ofa ? MB : MA)) + 16 * (ofa ? type - 4 : type));
    moved(FP(c), p, U32(s + (ofa ? MA : MB))); f32 *o = FP(c + 16); const f32 g = -sign; st(o, g * ld(n)); st(o, g * ld(n)); st(o, g * *n); *o = dist;
}
/* is a point of the manifold where this corner is? */
static __attribute__((noinline)) bool taken(u32 s, u32 d, u32 type, const f32 *p) {
    f32 w[4]; moved(w, p, U32(s + (type < 3 ? MB : MA)));
    const f32 r = *FP(s + NEAR), lim = 0x1p-23f + r * r; const f32 *c = FP(U32(s + RES) + 16);
    for (u32 n = U8(d + 0x21), e = d; n; n--, e += 4, c += 12) {
        if (U8(e) >= 7) continue;
        const f32 *a = w, *b = at(c, 0); const f32 x = ld(a) - ld(b), y = ld(a) - ld(b), z = *a - *b;
        if ((x * x + y * y) + z * z <= lim) return true;
    }
    return false;
}
/* point i of the manifold is new: its contact c gets an id, or goes if it faces the one before; true: that */
static __attribute__((noinline)) bool take(u32 s, u32 d, u32 i, u32 c, u32 type) {
    if (U8(d + 0x21) >= 2 && dotp(FP(U32(U32(s + RES)) - 0x20), FP(c + 16)) <= 0.0f) { func_00564A20(d, i); return true; }
    const u32 m = U32(s + DISP), id = ((fn7)VSLOT(m, 0x14))(m, U32(s), U32(s + 4), U32(s + ENV), U32(s + RES), 0, c) & 0xFFFF; U16(d + 4 * i + 2) = id;
    if (id == 0xFFFF) { func_00564A20(d, i); return false; }
    { const u32 r = U32(s + RES); U32(r) = U32(r) + 0x30; } U32(c + 0x20) = id; if (type < 7) U8(d + 0x20)++;
    return false;
}
static __attribute__((noinline)) void drop(u32 s, u32 d, u32 i) {
    const u32 e = d + 4 * i, m = U32(s + DISP); if (U8(e) < 7) U8(d + 0x20)--;
    ((fn3)VSLOT(m, 0x1C))(m, U16(e + 2), U32(U32(s + RES) + 4)); func_00564A20(d, i);
}
FAR edge(u32 s, u32 c, const feat *f) { const u32 m = U32(s + MA); moved(FP(c), f->pa, m); cols(FP(c + 16), f->n, FP(m), f->dist); }
/* the other corners of a touching face. key: feature, signs, id; off: the bit of the axis across */
static __attribute__((noinline)) void face(u32 s, u32 d, const u32 type, const u32 sg, u32 id, u32 off, f32 low) {
    const uint16_t *t = (const uint16_t *)(uintptr_t)0x826EB0;
#ifdef __sh__
    u32 e;
#else
    static u32 e;
#endif
    for (int k = 7; k; k--) {
        const u32 w = *t++; if (w & off) continue;
        const u32 key = ((w ^ sg) | (sg & 15)) & 0xFF; u32 i = U8(d + 0x21); while (i && !(U8(d + 4 * i - 4) == type && U8(d + 4 * i - 3) == key)) i--;
        hit h; if (i || !corner(s, type, key, &h) || h.dist < low - 0x1p-23f || taken(s, d, type, h.p) || U8(d + 0x21) >= 8) continue;
        e = type | key << 8 | id << 16; const s32 at_ = (s32)func_00564940(d, U32(s), U32(s + 4), P(&e)); if (at_ < 0) continue;
        const u32 c = U32(U32(s + RES)); U32(c + 0x20) = id; point(s, c, type, h.p, h.sign, h.dist); take(s, d, at_, c, type);
    }
}
extern "C" void func_00605750(u32 s, u32 d) {   /* argmask: 2 0 0 - */
#ifdef __sh__
    feat f; hit h; u32 key; f32 tmp[4] __attribute__((aligned(16)));
#else
    static feat f; static hit h; static u32 key; static f32 tmp[4] __attribute__((aligned(16)));   /* host test: below 4 GB */
#endif
    const u32 res = U32(s + RES), top = U32(res);
    { const f32 *p = FP(s + POS); cp4(FP(s + PA), p); rows(FP(s + PB), p[0], p[1], p[2], FP(s + ROT), 0.0f); }
    for (u32 i = 0; i < U8(d + 0x21);) {   /* the points of the last step */
        const u32 e = d + 4 * i, type = U8(e), c = U32(res);
        if (type < 7) { if (!corner(s, type, U8(e + 1), &h)) { drop(s, d, i); continue; } point(s, c, type, h.p, h.sign, h.dist); }
        else {
            f.type = type; f.pad = U8(e + 1); func_00604E30(P(&key), s, P(&f)); if (!*(const signed char *)&key) { drop(s, d, i); continue; } edge(s, c, &f); }
        U32(res) = c + 0x30; U32(c + 0x20) = U16(e + 2); i++;
    }
    bool turned = true; u32 n = U8(d + 0x21); f32 *dn = FP(d + 0x30);
    if (n < 2) U8(d + 0x23) = 0;
    else if (!U8(d + 0x23)) { func_0054F7E0(P(tmp), s + ROT, P(dn)); U8(d + 0x23) = 1; U32(d + 0x24) = func_0054F8E0(P(tmp)); }
    else {
        const u32 q = U32(d + 0x24); const f32 k = fl(0x3C0CCCCDu);
        tmp[0] = k * (f32)((s32)(q & 255) - 128); tmp[1] = k * (f32)((s32)(q >> 8 & 255) - 128); tmp[2] = k * (f32)((s32)(q >> 16 & 255) - 128); cols(tmp, tmp, FP(s + ROT), 0.0f); turned = dotp(dn, tmp) < fl(0x3F733333u);
    }
    if (!turned && U8(d + 0x22)) return;
    u32 lim = s + TOL;
    if (n) {
        f32 m = *FP(top + 0x1C); for (u32 i = n - 1; i; i--) { const f32 v = *FP(top + 48 * i + 0x1C); if (!(m < v)) m = v; }
        m = m - fl(0x3D4CCCCDu) * *FP(s + TOL); tmp[0] = tmp[1] = tmp[2] = tmp[3] = m; lim = P(tmp);
    }
    if (func_00603330(s, lim)) return;
    key = 0; f.n[0] = f.n[1] = f.n[2] = f.n[3] = 0.0f;
    const u32 found = func_00603F50(s, d, P(&key), P(&f)); const uint8_t *kb = (const uint8_t *)&key;
    if (turned && found) {
        if ((s32)f.type < 3) { dn[0] = dn[1] = dn[2] = dn[3] = 0.0f; dn[kb[0]] = -f.sign; }
        else if ((s32)f.type < 7) { const f32 g = -f.sign, *r = FP(s + ROT + 16 * (kb[0] - 4)); for (int k = 0; k < 4; k++) dn[k] = g * r[k]; }
        else if (found == 2) cp4(dn, f.n);
        if (U8(d + 0x23)) {   /* points whose normal is no longer the new one */
            cols(tmp, dn, FP(U32(s + MA)), 0.0f); u32 c = U32(res) - 48 * U8(d + 0x21);
            for (u32 i = 0; i < U8(d + 0x21);) {
                if (!(dotp(FP(c + 16), tmp) < fl(0x3F733333u))) { c += 48; i++; continue; }
                const u32 l = U32(res) - 0x30; cp4(FP(c), FP(l)); cp4(FP(c + 16), FP(l + 16)); U32(c + 32) = U32(l + 32); drop(s, d, i); U32(res) = U32(res) - 0x30;
            }
            if (U8(d + 0x21) < 2) U8(d + 0x23) = 0; else { rows(tmp, dn[0], dn[1], dn[2], FP(s + ROT), 0.0f); U32(d + 0x24) = func_0054F8E0(P(tmp)); U8(d + 0x23) = 1; }
        }
    }
    if (found != 2) return;
    const u32 kt = kb[0];
    if ((kt < 7 && taken(s, d, kt, kt < 3 ? f.pb : f.pa)) || U8(d + 0x21) >= 8) return;
    const s32 i = (s32)func_00564940(d, U32(s), U32(s + 4), P(&key));
    if (i >= 0) {
        const u32 c = U32(res); U32(c + 0x20) = key >> 16;
        if ((s32)f.type < 3) point(s, c, kt, f.pb, f.sign, f.dist);
        else if ((s32)f.type < 7) point(s, c, kt, f.pa, f.sign, f.dist);
        else edge(s, c, &f);
        if (take(s, d, i, c, kt)) return;
        key = (key & 0xFFFF) | (u32)(U8(d + 0x21) > (u32)i ? U16(d + 4 * i + 2) : key >> 16) << 16;
    }
    n = U8(d + 0x21); if (!n) return;
    /* two faces that look at each other: the corners of both */
    const u32 first = U32(res) - 48 * n; const f32 *nn = FP(first + 16); const f32 x = nn[0], y = nn[1], z = nn[2];
    f32 na[4], nb[4];
    rows(na, x, y, z, FP(U32(s + MA)), 0.0f); rows(nb, x, y, z, FP(U32(s + MB)), 0.0f); for (int k = 0; k < 3; k++) na[k] = -na[k];
    u32 ia = fabsf(na[0]) <= fabsf(na[1]), ib = fabsf(nb[0]) <= fabsf(nb[1]); if (!(fabsf(na[2]) <= fabsf(na[ia]))) ia = 2; if (!(fabsf(nb[2]) <= fabsf(nb[ib]))) ib = 2;
    const f32 flat = fl(0x3F7AE148u); if (fabsf(na[ia]) < flat || fabsf(nb[ib]) < flat) return;
    const u32 sb = ((nb[0] < 0.0f) << 7 | (nb[1] < 0.0f) << 6 | (nb[2] < 0.0f) << 5) | (bits(FP(s + PA)[ia]) >> 31) << 3;
    const u32 sa = ((na[0] < 0.0f) << 7 | (na[1] < 0.0f) << 6 | (na[2] < 0.0f) << 5) | (bits(FP(s + PB)[ib]) >> 31) << 3;
    f32 low = 1.0f; { const f32 *w = FP(first + 0x1C); for (; n; n--, w += 12) if (*w < low) low = *w; }
    face(s, d, ia, sb, key >> 16, 0x80u >> ib, low); face(s, d, ib + 4, sa, 0, 0x80u >> ia, low);
    if (U8(d + 0x20) >= 4) U8(d + 0x22) = 1; else func_00602EB0(s, d, 0x80u >> ia, 0x80u >> ib);
}
