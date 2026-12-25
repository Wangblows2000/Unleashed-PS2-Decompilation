/* func_0028B990 (out, axis, {scene, node}, place; value f12, pixels f13) -- (bin2asm, no decomp source): a 2D node's animated position on
 * the screen. Kinds below 2 and axes other than 1, 2 take the value as it is. On axis 2 the original works out mode 0's scale and then takes 1.
 * Verification: tests/asm_c/test_other.sh. */
#include "csd_fit.h"
extern "C" u32 func_0028B990(u32 o_, u32 ax, u32 c, u32 p, u32, u32, u32, u32, f32 v, f32 px) {   /* argmask: 8 2 0 - */
    f32 *o = (f32 *)(uintptr_t)o_; const u32 n = W(c + 4);
    if ((int32_t)W(n) < 2 || ax - 1u > 1u) { *o = v; return 0; }
    const bool x = ax == 1; const f32 at = F(p + (x ? 0 : 4));
    if (!(W(n + 0x58) & 2)) { *o = at + ee_div(px, x ? SX : SY); return 0; }
    const u32 m = W(n + 0x5C); f32 k = 1.0f;
    if (m == 3) { *o = v + at; return 0; }
    if (x) {
        if (m == 0) { const f32 w = fit_w(n); k = fit_axis(fit_k(n, w, fit_h(n)), SX, W(n + 0x50), w); }
        else if (m == 2) k = ee_div(F(W(c) + 0x40) * SY, SX);
    } else if (m == 1) k = ee_div(ee_div(SX, F(W(c) + 0x40)), SY);
    *o = at + v * k;
    return 0;
}
