#include "common.h"
extern "C" void func_0051A0B0(f32* m, f32 x, f32 y, f32 z) {
    m[12] = m[12] + (m[0] * x + m[4] * y + m[8] * z);
    m[13] = m[13] + (m[1] * x + m[5] * y + m[9] * z);
    m[14] = m[14] + (m[2] * x + m[6] * y + m[10] * z);
    *(u32*)&m[15] = 0x3F800000;
}
