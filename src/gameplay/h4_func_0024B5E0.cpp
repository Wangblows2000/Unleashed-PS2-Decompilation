/*
 * func_0024B5E0 -- SLUS_218.46, 0x0024B5E0, 68 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void* D_008730C4;
extern "C" void func_0024B5E0(f32 x, f32 y) {
    if (x > 0.0f) {
        *(f32*)((u8*)D_008730C4 + 0x14C4) = *(f32*)((u8*)D_008730C4 + 0x126C);
        *(f32*)((u8*)D_008730C4 + 0x3FC) = *(f32*)((u8*)D_008730C4 + 0x1270);
    } else {
        *(f32*)((u8*)D_008730C4 + 0x14C4) = x;
        *(f32*)((u8*)D_008730C4 + 0x3FC) = y;
    }
}
