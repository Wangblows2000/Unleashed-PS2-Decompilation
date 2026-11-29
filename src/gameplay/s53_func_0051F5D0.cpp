#include "common.h"
struct E { char pad0[0xC]; f32 a, b, c, d; f32 e, f, g, h; f32 s; char pad2[0x1C]; };
extern char D_0089C190[];
extern "C" void func_0051F5D0(int i, f32 s) {
    if (i < 8) {
        char* p = D_0089C190 + i * 0x84;
        *(f32*)(p + 0x2C) = s;
        *(f32*)(p + 0x1C) = *(f32*)(p + 0xC) * *(f32*)(p + 0x2C);
        *(f32*)(p + 0x20) = *(f32*)(p + 0x10) * *(f32*)(p + 0x2C);
        *(f32*)(p + 0x24) = *(f32*)(p + 0x14) * *(f32*)(p + 0x2C);
        *(f32*)(p + 0x28) = *(f32*)(p + 0x18) * *(f32*)(p + 0x2C);
    }
}
