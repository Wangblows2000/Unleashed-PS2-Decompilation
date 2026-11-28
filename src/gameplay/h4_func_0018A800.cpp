/*
 * func_0018A800 -- SLUS_218.46, 0x0018A800, 80 bytes. Names are placeholders.
 * Same call pattern as func_00189030 with flag 0x3F; stores the float result at self+0x3B0.
 * TENTATIVE: types; meaning of the stored field.
 */
#include "common.h"
extern "C" f32 D_00872E4C;
extern "C" s32 func_00167510(void* a, void** pa, f32* pb, s32 flag);
extern "C" f32 func_00167660(void* a);
extern "C" void func_0018A800(u8* self) {
    void* pa;
    f32 fb;
    f32 v;
    if (func_00167510(*(void**)(self + 0x114), &pa, &fb, 0x3F) != 0) {
        v = fb * func_00167660(pa);
    } else {
        v = D_00872E4C;
    }
    *(f32*)(self + 0x3B0) = v;
}
