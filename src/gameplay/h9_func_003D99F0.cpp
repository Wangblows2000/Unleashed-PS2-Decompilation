#include "common.h"
extern f32 D_00870468;
extern "C" void func_003D99F0(u8* a0) {
    f32 y = *(f32*)(a0 + 0xC);
    f32 x = *(f32*)(a0 + 0x4);
    if (x != y) {
        f32 d = x - y;
        *(f32*)(a0 + 0xC) = y + D_00870468 * d;
    }
}
