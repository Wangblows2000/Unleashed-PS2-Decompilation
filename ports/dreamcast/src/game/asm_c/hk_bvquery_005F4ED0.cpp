/* func_005F4ED0 (body a, body b with a bounding volume shape, a's matrix in b, a's movement, environment, kept box or 0, keys, most keys) --
 * Havok: a's box in b's space, stretched over the step, and b's child keys inside it, sorted, -1 at the end. Returns their number,
 * -1 if the kept box still holds the box.
 * Verification: tests/asm_c/test_hkagents.sh (translated original against this, host). */
#include "hk_call.h"
extern "C" u32 func_0055D760(u32, u32);
IN f32 max0(f32 a, f32 b) { return a <= b ? b : a; }   /* the original's comparisons, equal numbers and signs of zero included */
IN f32 min0(f32 a, f32 b) { return a < b ? a : b; }
static __attribute__((noinline)) bool kept(f32 *k, f32 *bb, const f32 *mv, const f32 *size, f32 half) {
    if (k[0] <= bb[0] && k[1] <= bb[1] && k[2] <= bb[2] && bb[4] <= k[4] && bb[5] <= k[5] && bb[6] <= k[6]) return true;
    for (int i = 0; i < 4; i++) {
        const f32 lo = min0(0.0f, mv[i]), hi = 0.0f <= mv[i] ? mv[i] : 0.0f, s = 0.4f * size[i];
        k[i] = (bb[i] - half) + max0(-2.0f * hi, -s); k[4 + i] = (bb[4 + i] + half) + min0(-2.0f * lo, s);
        bb[i] = k[i]; bb[4 + i] = k[4 + i];
    }
    return false;
}
extern "C" u32 func_005F4ED0(u32 a, u32 b, u32 xf, u32 mv_, u32 env, u32 keep, u32 keys, u32 most) {   /* argmask: 8 0 0 - */
    const u32 mb = U32(b + 8), ma = U32(a + 8); const f32 *mv = FP(mv_), *r = FP(mb);
    struct { f32 bb[8], mv[4], size[4]; } w __attribute__((aligned(16)));
    w.mv[0] = dot3(mv, r); w.mv[1] = dot3(mv, r + 4); w.mv[2] = dot3(mv, r + 8); w.mv[3] = 0.0f;
    const u32 shape = U32(a); typedef void (*boxfn)(u32, u32, u32, f32); const boxfn box = (boxfn)VSLOT(shape, 0x24);
    const bool swept = U32(U32(env + 0x60) + 0x10) != 0;
    if (swept) {
        const f32 *p = FP(mb), *q = FP(ma); const f32 ang = p[39], turn = p[40] * (ang * ang);
        box(shape, xf, P(w.bb), (q[40] * (q[39] + ang) + turn) + 0.5f * *FP(env + 4));
        const f32 d[3] = { q[20] - p[12], q[21] - p[13], q[22] - p[14] };
        const f32 reach = turn + (q[40] + 0.5f * *FP(env + 4));
        const f32 c[4] = { dot3(d, p), dot3(d, p + 4), dot3(d, p + 8), 0.0f };
        for (int i = 0; i < 4; i++) { w.bb[i] = max0(w.bb[i], c[i] - reach); w.bb[4 + i] = min0(w.bb[4 + i], c[i] + reach); }
        for (int i = 0; i < 4; i++) w.size[i] = w.bb[4 + i] - w.bb[i];
        if (!(p[39] <= 0.0f)) {
            const f32 k = *FP(env + 0x58) * p[23], x = c[0] - p[32], y = c[1] - p[33], z = c[2] - p[34], wx = p[36], wy = p[37], wz = p[38];
            w.mv[3] = w.mv[3] + k * 0.0f;
            w.mv[0] = w.mv[0] + k * (y * wz - z * wy); w.mv[1] = w.mv[1] + k * (z * wx - x * wz); w.mv[2] = w.mv[2] + k * (x * wy - y * wx);
        }
        for (int i = 0; i < 4; i++) { const f32 m = w.mv[i]; w.bb[i] = w.bb[i] + min0(0.0f, m); w.bb[4 + i] = w.bb[4 + i] + (0.0f <= m ? m : 0.0f); }
    } else {
        box(shape, xf, P(w.bb), 0.5f * *FP(env + 4));
        for (int i = 0; i < 4; i++) w.size[i] = w.bb[4 + i] - w.bb[i];
    }
    if (keep && kept(FP(keep), w.bb, w.mv, w.size, 0.5f * *FP(env + 4))) return (u32)-1;
    const u32 bv = U32(b); s32 n = (s32)((fn4)VSLOT(bv, 0x34))(bv, P(w.bb), keys, most);
    if (n >= (s32)most) {
        const u32 h = U32(env + 8); n = (s32)((fn8)VSLOT(h, 0x10))(h, env, a, b, U32(b), P(w.bb), keys, most);
        if (!(n < (s32)most - 1)) n = (s32)most - 1;
    }
    func_0055D760(keys, (u32)n); U32(keys + 4u * (u32)n) = (u32)-1;
    return (u32)n;
}
