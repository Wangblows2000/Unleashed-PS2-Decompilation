/* func_005B0D58 (state, surface, velocity in, velocity out): Havok simplex solver, the velocity along one plane with its friction.
 * See simplex_5B.h. Test: tests/asm_c/test_simplex.sh. */
#include "simplex_5B.h"
extern "C" void func_005B0D58(u32 s, u32 surf, u32 vin, u32 vout) {   /* argmask: 4 0 0 - */
    const V4 pl = ld4(surf), sv = ld4(surf + 0x10); const f32 vw = F(vin + 12);
    const V4 rel = sub4(at4(vin), sv), up = ld4(W(s + 0x38) + 0x30);
    const f32 all = dot3(rel, rel), rn = dot3(rel, pl), n2 = rn * rn, mu = F(surf + 0x20), keep = F(surf + 0x2C);
    V4 t = off4(rel, pl, rn);
    const f32 extra = 0.0f < dot3(t, up) ? F(surf + 0x24) : F(surf + 0x28);
    if (0.0f < extra) {   /* more friction up or down the slope than across it */
        V4 c = { up.y * pl.z - pl.y * up.z, up.z * pl.x - pl.z * up.x, up.x * pl.y - pl.x * up.y, vw };
        const f32 l2 = dot3(c, c); f32 across = 0.0f;
        if (SX_EPS < l2) {
            set4(c, mul4(c, 1.0f / ee_root(l2))); across = dot3(t, c);
            if (across * across <= n2 * (mu * mu)) { set4(t, off4(t, c, across)); across = 0.0f; }
        }
        const f32 f = mu + extra;
        if ((all - across * across) - n2 <= n2 * (f * f)) {
            if (across == 0.0f) { copy4(vout, surf + 0x10); return; }
            set4(t, mul4(c, across));
        }
    } else if (all <= (mu * mu) * n2 + n2) { copy4(vout, surf + 0x10); return; }
    if (keep < 1.0f) {
        const f32 t2 = dot3(t, t);
        if (SX_EPS <= t2 && all * bits(0x3A83126Fu) < t2) {
            set4(t, mul4(t, keep + (1.0f - keep) * ee_root(all / t2)));
            set4(t, off4(t, pl, dot3(pl, t)));
        }
    }
    put4(vout, { t.x + sv.x, t.y + sv.y, t.z + sv.z, t.w + sv.w });
}
