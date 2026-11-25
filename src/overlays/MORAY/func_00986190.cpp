#include "common.h"
extern "C" f32 func_00986190(f32 x, f32 lo, f32 hi) {
    if (x < lo) x = lo;
    if (x > hi) x = hi;
    return x;
}
