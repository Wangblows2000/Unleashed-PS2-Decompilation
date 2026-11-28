/*
 * func_0024AF80 -- SLUS_218.46, 0x0024AF80, 48 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_0024AF80(u8* a0, s32 a1) {
    u8* base = *(u8**)(*(u8**)(a0 + 0x560) + 0x28);
    u8* v = base + a1 * 32;
    if (*(f32*)(v + 0x10) <= 0.0f) {
        *(s32*)(a0 + 0x2654) = 0;
    } else {
        *(u8**)(a0 + 0x2654) = v;
    }
}
