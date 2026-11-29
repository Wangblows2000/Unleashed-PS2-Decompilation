#include "common.h"
extern "C" void func_0028C280(f32* out, f32* m, f32* v) {
    f32 y = m[5] + (m[3] * v[0] + m[4] * v[1]);
    f32 x = m[2] + (m[0] * v[0] + m[1] * v[1]);
    out[0] = x;
    out[1] = y;
}
