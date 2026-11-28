#include "common.h"
extern "C" void func_001F8550(f32* o, f32* a, f32* b) {
    f32 x3 = a[3] + b[3];
    f32 x2 = a[2] + b[2];
    f32 x0 = a[0] + b[0];
    f32 x1 = a[1] + b[1];
    o[0] = x0;
    o[1] = x1;
    o[2] = x2;
    o[3] = x3;
}
