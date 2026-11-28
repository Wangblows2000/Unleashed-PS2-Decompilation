#include "common.h"
extern "C" f32 func_00278F40(f32 x) {
    while (x > 360.0f) x -= 360.0f;
    while (x < 0.0f) x += 360.0f;
    return x;
}
