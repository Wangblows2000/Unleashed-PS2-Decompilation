#include "common.h"
extern "C" f32 func_00278FB0(f32 a);
extern "C" f32 func_00986140(f32 a, f32 b, f32 lim) {
    f32 d = func_00278FB0(a - b);
    if (d > lim) d = lim;
    else if (d < -lim) d = -lim;
    return d;
}
