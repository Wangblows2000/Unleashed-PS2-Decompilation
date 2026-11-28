/*
 * func_00251230 -- SLUS_218.46, 0x00251230, 80 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_00251330(u8* a0);
extern "C" void func_00251230(u8* a0, f32 x) {
    f32 f2 = *(f32*)(a0 + 0x3E4);
    if (f2 > 0.0f) {
        f32 v = f2 - x / 60.0f;
        *(f32*)(a0 + 0x3E4) = v;
        if (v <= 0.0f) {
            func_00251330(a0);
        }
    }
}
