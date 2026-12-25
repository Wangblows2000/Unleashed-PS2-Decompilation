/* func_00287070 (scene; f12 step) -- src/asm: one step of a CSD scene. Its lists: csd_lists.h.
 * Verification: tests/asm_c/test_csdlists.sh (translation of the original against this, host). */
#include "csd_lists.h"
extern "C" u32 func_00287070(u32 s, f32 step) {   /* argmask: 1 1 0 - */
    if (!W(s + 0xC)) return 0;
    around(s, 0x14, s + 0x40);
    if (!(F(s + 0x90) < F(s + 0xA0)) && !(F(s + 0x98) <= 0.0f)) { vcall(0, W(s + 0xB4), 0xC, s + 0xB4, s); around(s, 0xC, s + 0x20); }
    if (F(s + 0x90) <= F(s + 0x9C) && F(s + 0x98) < 0.0f) { vcall(0, W(s + 0xB4), 0x10, s + 0xB4, s); around(s, 0x10, s + 0x30); }
    u32 tr = 0, tb = 0, par = 0, id = 0;
    const u32 t = W(s + 0x84);
    if (t) { tr = W(t + 0xC); if ((int32_t)W(W(s + 0xC)) >= 3) tb = W(t + 0x10); }
    const u32 p = held(s + 0xA4), q = W(s + 0xAC);
    if (p) par = W(W(p + 0x34) + 0xC);
    else if (q) { func_00280F70(q); par = W(W(s + 0xAC) + 0xC); }
    if (W(s + 0x88)) id = W(W(s + 0x88) + 0xC);
    volatile u32 it = W(s + 0xE0);
    while (it != s + 0xD8) { func_00282BD0(held(it + 0x14)); func_000FEA60((u32)(uintptr_t)&it); }
    func_002896A0(W(W(s + 0x8C) + 0xC), W(s + 0xC), tr, tb, id, par, F(s + 0x94));
    around(s, 0x18, s + 0x50);
    if (!W(s + 0xB0)) {
        const f32 at = F(s + 0x94);
        F(s + 0x90) = at;
        const f32 to = 0.0f + at + step * (F(s + 0x98) * F(W(s + 0xC) + 8)), hi = F(s + 0xA0), lo = F(s + 0x9C);
        F(s + 0x94) = !(to <= hi) ? hi : to < lo ? lo : to;
    }
    it = W(s + 0xE0);
    while (it != s + 0xD8) {
        if (W(held(it + 0x14) + 0x14)) func_00282810(held(it + 0x14));
        func_000FEA60((u32)(uintptr_t)&it);
    }
    return 0;
}
