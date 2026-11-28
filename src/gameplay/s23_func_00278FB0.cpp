#include "common.h"
extern "C" f32 func_00278FB0(f32 x) {
    while (x > 180.0f) x -= 360.0f;
    while (x < -180.0f) x += 360.0f;
    return x;
}
