#include "common.h"
extern "C" f32 func_004353B0(f32 x, f32 y, f32 z) {
    f32 m = (z < x) ? z : x;
    return (y > m) ? y : m;
}
