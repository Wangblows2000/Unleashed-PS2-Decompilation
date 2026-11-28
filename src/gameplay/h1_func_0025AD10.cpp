/*
 * func_0025AD10 -- SLUS_218.46, 0x0025AD10, 56 bytes. Names are placeholders.
 * Returns the float at self+0x110 when func_0039CC10(self) is nonzero, else 0.0f.
 * TENTATIVE: parameter type of self; return type of func_0039CC10.
 */
#include "common.h"
extern "C" s32 func_0039CC10(void* self);
extern "C" f32 func_0025AD10(void* self) {
    if (func_0039CC10(self) != 0) {
        return *(f32*)((u8*)self + 0x110);
    }
    return 0.0f;
}
