#include "common.h"
extern "C" void func_003ED020(u8* a0, f32 f12) {
    if (*(f32*)a0 > 0.0f) {
        f32 t = *(f32*)a0 - f12;
        *(f32*)a0 = t;
        if (t < 0.0f) {
            *(f32*)a0 = 0.0f;
            *(u8*)(a0 + 0x4) = 0;
            *(u8*)(a0 + 0x5) = 0;
            *(u16*)(a0 + 0x6) = 0;
            *(s32*)(a0 + 0x8) = 0x3F800000;
        }
    }
}
