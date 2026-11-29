#include "common.h"
extern "C" void func_00529BE0(f32* m, f32 s, f32 c) {
    f32 ns = -s;
    f32 a, b;
    b = m[0]; a = m[4]; m[0] = b * c + a * s; m[4] = b * ns + a * c;
    b = m[1]; a = m[5]; m[1] = b * c + a * s; m[5] = b * ns + a * c;
    b = m[2]; a = m[6]; m[2] = b * c + a * s; m[6] = b * ns + a * c;
}
