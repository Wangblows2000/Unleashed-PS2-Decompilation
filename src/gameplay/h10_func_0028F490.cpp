#include "common.h"
extern f32 D_008813C0[8];
extern "C" void func_0028F490(f32 a, f32 b) {
    D_008813C0[0] = a;
    D_008813C0[1] = b;
    D_008813C0[2] = 1.0f / a;
    D_008813C0[3] = 1.0f / b;
    D_008813C0[6] = a / b;
}
