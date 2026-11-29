#include "common.h"
struct C8 { u8 r, g, b, a; };
struct CF { f32 r, g, b, a; };
extern "C" C8 D_00873E84;
extern "C" CF D_0076B660;
extern "C" void func_0051E690(f32 r, f32 g, f32 b, f32 a) {
    f32 fr = 255.0f * r;
    D_00873E84.r = (u8)fr;
    f32 fg = 255.0f * g;
    D_00873E84.g = (u8)fg;
    f32 fb = 255.0f * b;
    D_00873E84.b = (u8)fb;
    f32 fa = 128.0f * a;
    D_00873E84.a = (u8)fa;
    D_0076B660.r = fr;
    D_0076B660.g = fg;
    D_0076B660.b = fb;
    D_0076B660.a = fa;
}
