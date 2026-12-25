/* func_005B1620 (input, output): Havok simplex solver of the character proxy: moves a point along its velocity from plane to plane.
 * Input: position, velocity + 0x10, up + 0x30, time + 0x40, least time + 0x44, surfaces + 0x48, count + 0x4C; output: position,
 * velocity + 0x10, time used + 0x20, interactions + 0x24. The loop ends as in the original: no time left, or no plane in the way.
 * See simplex_5B.h. Test: tests/asm_c/test_simplex.sh. */
#include "simplex_5B.h"
struct held { u32 id, surf, inter; };
IN void mv(held &d, const held &s) { const u32 a = s.id, b = s.surf, c = s.inter; d.id = a; d.surf = b; d.inter = c; }
struct state { held p[4]; s32 n; f32 t; u32 in, out; V4 v[2]; } __attribute__((aligned(16)));   /* v: velocities tried, callees get them */
#define A(x) ((u32)(uintptr_t)(x))
/* v moves into the plane of surface p */
IN bool into(const V4 &v, u32 p) { return !(bits(0xBA83126Fu) <= dot3(sub4(v, at4(p + 0x10)), at4(p))); }
/* the planes held, their velocity to the output; planes that no longer matter are dropped */
static __attribute__((noinline)) void solve(state &s) {
    const u32 vin = s.in + 0x10, vout = s.out + 0x10, S = A(&s);
    for (;;) switch (s.n) {
    case 1: func_005B0D58(S, s.p[0].surf, vin, vout); return;
    case 2:
        func_005B0D58(S, s.p[1].surf, vin, A(&s.v[0]));
        if (into(s.v[0], s.p[0].surf)) { func_005B0FF0(S, s.p[0].surf, s.p[1].surf, vin, vout); return; }
        copy4(vout, A(&s.v[0])); mv(s.p[0], s.p[1]); s.n = 1; return;
    case 3: {
        func_005B0D58(S, s.p[2].surf, vin, A(&s.v[0]));
        if (!into(s.v[0], s.p[0].surf) && !into(s.v[0], s.p[1].surf)) { copy4(vout, A(&s.v[0])); mv(s.p[0], s.p[2]); s.n = 1; return; }
        for (int i = 0; i < 2 && s.n >= 3; i++) {
            func_005B0FF0(S, s.p[i].surf, s.p[2].surf, vin, A(&s.v[0]));
            if (!into(s.v[0], s.p[1 - i].surf)) { mv(s.p[1 - i], s.p[1]); mv(s.p[1], s.p[2]); s.n = 2; break; }
        }
        if (s.n < 3) continue;
        func_005B1388(S, s.p[0].surf, s.p[1].surf, s.p[2].surf, 1, vin, vout); return;
    }
    case 4: {
        func_005B0C28(S);
        int i = 0;
        for (; i < 3; i++) {
            func_005B1388(S, s.p[i == 2 ? 0 : i + 1].surf, s.p[i == 0 ? 2 : i - 1].surf, s.p[3].surf, 0, vin, A(&s.v[0]));
            if (!into(s.v[0], s.p[i].surf)) { mv(s.p[i], s.p[2]); mv(s.p[2], s.p[3]); s.n = 3; break; }
        }
        if (i < 3) continue;
        const u32 v = A(&s.v[1]), a = s.p[0].surf, b = s.p[1].surf, c = s.p[2].surf, d = s.p[3].surf; const s32 n = s.n;
        copy4(v, vin);
        func_005B1388(S, a, b, c, 0, v, v);
        if (s.n == n) func_005B1388(S, a, b, d, 0, v, v);
        if (s.n == n) func_005B1388(S, a, c, d, 0, v, v);
        if (s.n == n) func_005B1388(S, b, c, d, 0, v, v);
        copy4(vout, v);
        s32 most = 0;
        for (const held &h : s.p) { const s32 k = (s32)W(h.inter + 0xC); if (!(k < most)) most = k; }
        for (held &h : s.p) if ((s32)W(h.inter + 0xC) == most) { mv(h, s.p[3]); break; }
        s.n--;
        for (int k = 0; k < 3; k++) W(s.p[k].inter + 0xC) = 0;
        return;
    }
    default: return;
    }
}
extern "C" void func_005B1620(u32 in, u32 out) {   /* argmask: 2 0 0 - */
#ifdef __sh__
    state s;
#else
    static state s;
#endif
    f32 left = F(in + 0x40);
    copy4(out + 0x10, in + 0x10); copy4(out, in);
    s.n = 0; s.t = 0.0f; s.in = in; s.out = out;
    { u32 p = W(out + 0x24); for (s32 n = (s32)W(in + 0x4C); n > 0; n--, p += 16) { W(p + 0xC) = 0; U8(p + 1) = 0; U8(p) = 0; W(p + 4) = 0; W(p + 8) = 0; } }
    while (0.0f <= left) {
        s32 best = -1; f32 when = left; const s32 cnt = (s32)W(in + 0x4C);
        const V4 pos = ld4(out), vel = ld4(out + 0x10); const f32 ago = -s.t;
        const s32 a = s.n > 0 ? (s32)s.p[0].id : -1, b = s.n > 1 ? (s32)s.p[1].id : -1, c = s.n > 2 ? (s32)s.p[2].id : -1;
        u32 sf = W(in + 0x48), it = W(out + 0x24);
        for (s32 i = 0; i < cnt; i++, sf += 64, it += 16) {
            if (i == a || i == b || i == c || W(it + 0xC)) continue;
            const V4 &pl = at4(sf), &sv = at4(sf + 0x10);
            const f32 to = -(((vel.x - sv.x) * pl.x + (vel.y - sv.y) * pl.y) + (vel.z - sv.z) * pl.z);
            if (to <= 0.0f) continue;
            f32 d = ((pl.x * (pos.x + sv.x * ago) + pl.y * (pos.y + sv.y * ago)) + pl.z * (pos.z + sv.z * ago)) + pl.w;
            if (d <= SX_EPS) d = 0.0f;
            d = d + F(it + 8);
            if (d < when * to) { when = d / to; best = i; }
        }
        if (bits(0x38D1B717u) < when) {
            left = left - when; s.t = s.t + when;
            put4(out, add4(pos, vel, when));
            for (s32 k = 0; k < s.n; k++) { const u32 p = s.p[k].inter; F(p + 4) = F(p + 4) + when; U8(p) = 1; }
            F(out + 0x20) = s.t;
            if (F(in + 0x44) < s.t) return;
        }
        if (best < 0) { F(out + 0x20) = F(in + 0x40); return; }
        held &h = s.p[s.n++];
        h.id = (u32)best; h.surf = W(in + 0x48) + 64 * (u32)best; h.inter = W(out + 0x24) + 16 * (u32)best;
        { const f32 p = F(h.inter + 8) + SX_EPS; F(h.inter + 8) = p + p; }
        solve(s);
    }
}
