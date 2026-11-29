#include "common.h"
extern "C" u8 D_00873E8C;
extern "C" u8 D_00873E8D;
extern "C" u8 D_00873E8E;
extern "C" u8 D_00873E8F;
extern "C" void func_0051E880(f32 r, f32 g, f32 b, f32 a) {
    D_00873E8C = r * 255.0f;
    D_00873E8D = g * 255.0f;
    D_00873E8E = b * 255.0f;
    D_00873E8F = a * 128.0f;
}
