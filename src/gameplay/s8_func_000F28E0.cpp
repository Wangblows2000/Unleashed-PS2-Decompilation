#include "common.h"
extern "C" f32 func_000F28E0(f32 x) {
    while (x < -180.0f) x += 360.0f;
    while (180.0f < x) x -= 360.0f;
    return x;
}
