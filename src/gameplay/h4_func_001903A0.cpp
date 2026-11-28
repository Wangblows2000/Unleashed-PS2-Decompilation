/*
 * func_001903A0 -- SLUS_218.46, 0x001903A0, 76 bytes. Names are placeholders.
 * Calls func_001788D0(self+0x37C, 0x45); if nonzero subtracts the float argument from the
 * float at self+0x5F4.
 * TENTATIVE: parameter types; meanings of the callee result and field.
 */
#include "common.h"
extern "C" s32 func_001788D0(void* a, s32 b);
extern "C" void func_001903A0(u8* self, f32 x) {
    if (func_001788D0(*(void**)(self + 0x37C), 0x45) != 0) {
        *(f32*)(self + 0x5F4) = *(f32*)(self + 0x5F4) - x;
    }
}
