#include "common.h"
extern "C" u8 func_00216890(u8* a, f32 f) {
    f32 x = (f32)*(s32*)(a + 0x80);
    f32 y = *(f32*)(a + 0x84) * f;
    return (u8)(y < x);
}
