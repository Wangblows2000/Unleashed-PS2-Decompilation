/* func_00615610 (ctx, agent, header, corners, manifold, plane, result) -- Havok, two convex shapes: nearest points (0x6209F0), the old
 * contact points again (0x618610), and the new one: known, taken up through 0x619B60 or left. Holds 0x6198B0 (is the point in the manifold).
 * Verification: tests/asm_c/test_hkmanifold.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_manifold.h"
extern "C" { u32 func_006209F0(u32, u32, u32, u32); u32 func_0061A670(u32, u32, u32); u32 func_00618550(u32, u32); u32 func_00619B60(u32, u32, u32, u32, u32, u32, u32, u32);
             extern volatile u32 dc_mips_argsp; }   /* ninth and later arguments of a translated function */
/* 0x6198B0: the entry of the corners in c goes to the front: true. None: an entry of c's single corner is made invalid */
static bool find(u32 man, u32 c) {
    const u32 n = U8(man + 2), na = U8(c + 8), nb = U8(c + 9), v = man + 4 + 8 * n; u32 e = man + 4;
#define CORNER(i) U16(v + (U8(e + 4 + (i)) >> 3))
    for (u32 i = n; i; i--, e += 8) {
        if (U8(e) != na || U8(e + 1) != nb || CORNER(0) != U16(c) || CORNER(1) != U16(c + 2)) continue;
        if (na + nb >= 3 && CORNER(2) != U16(c + 4)) continue;
        if (na + nb >= 4 && CORNER(3) != U16(c + 6)) continue;
        if (i != n) { u32 *p = (u32 *)(uintptr_t)(man + 4), *q = (u32 *)(uintptr_t)e; const u32 a = p[0], b = p[1], s = q[0], t = q[1]; q[0] = a; q[1] = b; p[0] = s; p[1] = t; }
        return true;
    }
    if (na == 1 || nb == 1) { e = man + 4; for (u32 i = n; i; i--, e += 8)
        if ((na == 1 && U8(e) == 1 && CORNER(0) == U16(c)) || (nb == 1 && U8(e + 1) == 1 && CORNER(U8(e)) == U16(c + 2 * na))) { U8(e) = 0; U8(e + 1) = 0; break; } }
    return false;
}
struct work { struct { u32 m, ma, sa, sb; f32 tol; u32 pad[3]; } q; f32 pt[4], pl[4]; u32 more[4]; hk_pts g; } __attribute__((aligned(16)));
extern "C" void func_00615610(u32 ctx, u32 agent, u32 head, u32 c, u32 man, u32 plane, u32 res) {   /* argmask: 7 0 0 - */
#ifdef __sh__
    work w;
#else
    static work w;
#endif
    const u32 a = U32(ctx), b = U32(ctx + 4), env = U32(ctx + 8), disp = U32(ctx + 12), sa = U32(a), sb = U32(b);
    w.q.sa = sa; w.q.sb = sb; w.q.m = ctx + 0x10; w.q.ma = U32(a + 8); w.q.tol = *FP(env + 4); U8(head + 11) &= 0xEF;
    if (func_006209F0(P(&w.q), c, plane, P(w.pt)) == 1) { if (U8(man + 2)) func_0061A670(man, disp, U32(res + 4)); return; }
    cp4(w.pl, FP(plane));
    if (U32(sb + 12) == 5) {   /* triangle: may turn the normal */
        const u32 r = ((fn8)VSLOT(sb, 0x40))(sb, c + 2 * U8(c + 8), c + 9, P(w.pt), U32(b + 8), sa, U32(a + 8), P(w.pl));   /* reads and writes the plane */
        if (!r) { func_0061A670(man, disp, U32(res + 4)); return; }
        if (r == 1) U8(head + 11) |= 0x10;
    }
    const u32 known = find(man, c), first = U32(res);
    if (known < U8(man + 2)) { hk_world_points(ctx, man, w.pl, &w.g); func_00618610(man, P(&w.g), known, res, disp); }
    u32 t = U32(res); cp4(FP(t), w.pt); cp4(FP(t + 16), w.pl);
    if (known) { U32(t + 0x20) = U16(man + 6); U32(res) = U32(res) + 0x30; }
    else if (const u32 set = U32(env + 0x60); *FP(plane + 12) < *FP(set + (U8(c + 8) + U8(c + 9) == 4 ? 4 : 8))) {
        w.more[0] = disp; w.more[1] = (u32)((s32)disp >> 31); w.more[2] = U8(env + 0x68) != 0; w.more[3] = 0; dc_mips_argsp = P(w.more);
        const u32 r = func_00619B60(man, a, b, env, res, c, t, first);
        if (r == 4) {
            const u32 l = U32(res + 0x3080); bool keep = true;
            if (U32(t + 0x20) != 0xFFFF) { }
            else if (l && agent && head) {   /* the id comes later */
                if ((keep = !((u32 (*)(u32, u32))VSLOT(disp, 0x18))(disp, 1))) { const u32 k = U32(res + 0x3080), p = U32(k); U32(k) = p + 12; U32(p) = t; U32(p + 4) = agent; U32(p + 8) = head; }
            } else {
                const u32 id = ((fn7)VSLOT(disp, 0x14))(disp, a, b, env, res, c, t) & 0xFFFF; U32(t + 0x20) = id;
                if ((keep = id != 0xFFFF)) U16(man + 6) = id;
            }
            if (keep) U32(res) = U32(res) + 0x30; else { func_00618550(man, 0); t = first; }
        } else if (r == 5) t = first;
        else if (r == 6) { U32(res) = U32(res) - 0x30; t = first; }
        else t = first + 48 * r;
    }
    const u32 l = U32(res + 0x3080); if (l && t < U32(res)) { const u32 p = U32(l + 4); U32(p) = t; U32(l + 4) = p + 4; }
}
