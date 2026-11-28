#include "common.h"
extern "C" f32 func_0035BDC0(f32 a, f32 b) {
    f32 r = 0.0f;
    if (b != r) {
        u32 n = (u32)(a / b);
        r = a - b * (f32)n;
    }
    return r;
}
