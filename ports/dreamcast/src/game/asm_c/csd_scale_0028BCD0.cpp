/* func_0028BCD0 (&sx, &sy, scene, node) -- (bin2asm, no decomp source): the scale that fits a 2D node to the screen; 1, 1 for kinds below 2.
 * Verification: tests/asm_c/test_other.sh. */
#include "csd_fit.h"
extern "C" u32 func_0028BCD0(u32 x_, u32 y_, u32 sc, u32 n) {   /* argmask: 8 0 0 - */
    f32 *x = (f32 *)(uintptr_t)x_, *y = (f32 *)(uintptr_t)y_;
    *x = 1.0f; *y = 1.0f;
    const int32_t kind = (int32_t)W(n);
    if (kind < 2) return 0;
    if (!(W(n + 0x58) & 4)) {
        *x = ee_div(ee_div((f32)(int32_t)W(n + 0x50), SX), fit_w(n));
        *y = ee_div(ee_div((f32)(int32_t)W(n + 0x54), SY), fit_h(n));
        return 0;
    }
    switch (W(n + (kind < 3 ? 0x5C : 0x70))) {
    case 0: {
        const f32 w = fit_w(n), h = fit_h(n), k = fit_k(n, w, h);
        *x = fit_axis(k, SX, W(n + 0x50), w); *y = fit_axis(k, SY, W(n + 0x54), h);
        break;
    }
    case 1: *y = ee_div(ee_div(SX, F(sc + 0x40)), SY); break;
    case 2: *x = ee_div(F(sc + 0x40) * SY, SX); break;
    }
    return 0;
}
