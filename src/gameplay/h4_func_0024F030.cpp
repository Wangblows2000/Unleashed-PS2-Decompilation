/*
 * func_0024F030 -- SLUS_218.46, 0x0024F030, 84 bytes. Names are placeholders.
 * Global object G = D_008730C4. When G+0x2704 is positive, adds (float)G+0x1470 * x to the
 * float at G+0x2714 and clamps that to G+0x2718 from above.
 * TENTATIVE: global type; meanings of fields.
 */
#include "common.h"
extern "C" void* D_008730C4;
extern "C" void func_0024F030(f32 x) {
    if (*(f32*)((u8*)D_008730C4 + 0x2704) > 0.0f) {
        *(f32*)((u8*)D_008730C4 + 0x2714) = *(f32*)((u8*)D_008730C4 + 0x2714) + (f32)*(s32*)((u8*)D_008730C4 + 0x1470) * x;
        if (*(f32*)((u8*)D_008730C4 + 0x2714) > *(f32*)((u8*)D_008730C4 + 0x2718)) {
            *(f32*)((u8*)D_008730C4 + 0x2714) = *(f32*)((u8*)D_008730C4 + 0x2718);
        }
    }
}
