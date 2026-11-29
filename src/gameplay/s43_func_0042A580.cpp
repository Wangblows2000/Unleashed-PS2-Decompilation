#include "common.h"
extern "C" f32 func_001F7E30();
extern "C" void func_003D8320(void*, f32);
extern "C" void func_0042A580(char* t, f32 dt) {
    f32 r = func_001F7E30();
    f32 x = *(f32*)(t + 0x240) + r;
    *(f32*)(t + 0x240) = x;
    if (!(x < 30.0f)) *(f32*)(t + 0x240) = 1.0f;
    func_003D8320(t + 0x210, *(f32*)(t + 0x240));
    f32 y = *(f32*)(t + 0x23C) + dt;
    *(f32*)(t + 0x23C) = y;
    if (!(y < *(f32*)(t + 0x1A0))) *(unsigned char*)(t + 0x239) += 1;
}
