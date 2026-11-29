#include "common.h"
extern "C" void func_00529B70(f32* m, f32 s, f32 c) {
    f32 ns = -s;
    f32 a, b;
    b = m[8]; a = m[0]; m[8] = b * c + a * s; m[0] = b * ns + a * c;
    b = m[9]; a = m[1]; m[9] = b * c + a * s; m[1] = b * ns + a * c;
    b = m[10]; a = m[2]; m[10] = b * c + a * s; m[2] = b * ns + a * c;
}
