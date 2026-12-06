#include "common.h"
#pragma schedule on
extern "C" f32 D_008A41D0[4];
extern "C" void func_00536370(f32 a, f32 b, f32 c, f32 d) {
    f32* p = D_008A41D0;
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
}
