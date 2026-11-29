#include "common.h"
extern "C" f32 D_0076BA1C[];
extern "C" f32 D_008A431C[];
extern "C" f32 D_008A430C[];
extern "C" f32 D_008A432C[];
extern "C" f32 D_008A4300[];
extern "C" void func_00536BF0(f32 a, f32 b, f32 c, f32 d) {
    f32* q = D_008A4300;
    f32 s = b - a;
    f32 x = (c + d + (c - d) * (b + a) / s) / 2.0f;
    f32 y = b * a * (d - c) / s;
    D_008A430C[0] = x;
    D_008A431C[0] = y;
    f32 z = x + y / D_0076BA1C[0];
    D_008A432C[0] = z;
    if (z < 0.0f) q[11] = 0.0f;
    if (q[11] > 255.0f) q[11] = 255.0f;
}
