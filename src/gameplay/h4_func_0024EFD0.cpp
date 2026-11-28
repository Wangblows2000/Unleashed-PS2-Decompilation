/*
 * func_0024EFD0 -- SLUS_218.46, 0x0024EFD0, 80 bytes. Names are placeholders.
 * Global object G = D_008730C4. When G+0x2704 is positive, adds (float)G+0x146C * x to it and
 * clamps it to G+0x2708 from above.
 * TENTATIVE: global type; meanings of fields.
 */
#include "common.h"
extern "C" void* D_008730C4;
extern "C" void func_0024EFD0(f32 x) {
    if (*(f32*)((u8*)D_008730C4 + 0x2704) > 0.0f) {
        *(f32*)((u8*)D_008730C4 + 0x2704) = *(f32*)((u8*)D_008730C4 + 0x2704) + (f32)*(s32*)((u8*)D_008730C4 + 0x146C) * x;
        if (*(f32*)((u8*)D_008730C4 + 0x2704) > *(f32*)((u8*)D_008730C4 + 0x2708)) {
            *(f32*)((u8*)D_008730C4 + 0x2704) = *(f32*)((u8*)D_008730C4 + 0x2708);
        }
    }
}
