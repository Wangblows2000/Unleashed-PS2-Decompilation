// Stores three floats at +0x30 of entry i in a 0x84-byte table when i is below 8.
// Names unknown.
#include "common.h"
struct S { u8 p[0x30]; f32 x, y, z; u8 q[0x84 - 0x3C]; };
extern "C" S D_0089C190[];
extern "C" void func_0051F590(int i, f32 x, f32 y, f32 z) {
    if (i < 8) {
        S* s = &D_0089C190[i];
        s->x = x;
        s->y = y;
        s->z = z;
    }
}
