#include "common.h"
// -O0. Layout helper: base height 480 (448 if flag 2) halved and added to x. TENTATIVE.
extern "C" f32 func_00436590(f32 x, u32 f) {
    f32 w = 480.0f;
    if (f & 2) w = 448.0f;
    return x + w / 2.0f;
}
