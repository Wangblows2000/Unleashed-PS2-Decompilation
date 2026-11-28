#include "common.h"
extern f32 D_008813E0[8];
extern "C" void func_0028F4E0(f32 a, f32 b) {
    D_008813E0[0] = a;
    D_008813E0[1] = b;
    D_008813E0[2] = 1.0f / a;
    D_008813E0[3] = 1.0f / b;
    D_008813E0[6] = a / b;
}
