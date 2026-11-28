#include "common.h"
// -O0. Layout helper: base width 640 (512 if flag 2) halved and added to x. TENTATIVE.
extern "C" f32 func_00436520(f32 x, u32 f) {
    f32 w = 640.0f;
    if (f & 2) w = 512.0f;
    if (f & 1) {}
    return x + w / 2.0f;
}
