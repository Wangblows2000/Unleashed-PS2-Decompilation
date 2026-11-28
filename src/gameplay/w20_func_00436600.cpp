#include "common.h"
// -O0. Screen-space rescale helper (TENTATIVE): scales four coordinates by two globals, then re-interpolates the
// second and fourth between each other.
extern "C" f32 D_00870654;
extern "C" f32 D_008708F0;
extern "C" void func_00436600(f32* a, f32* b, f32* c, f32* d) {
    *a = *a * D_00870654;
    *b = *b * D_008708F0;
    *c = *c * D_00870654;
    *d = *d * D_008708F0;
    f32 lo = *b;
    f32 hi = *d;
    *b = lo + (hi - lo) / 8.0f;
    *d = lo + 7.0f * (hi - lo) / 8.0f;
}
