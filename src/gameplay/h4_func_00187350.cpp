/*
 * func_00187350 -- SLUS_218.46, 0x00187350, 68 bytes. Names are placeholders.
 * If func_00189340(self, b) is nonzero, calls func_001F92E0 on self+0x670 with b.
 * TENTATIVE: parameter types; meaning of the sub-object at +0x670.
 */
#include "common.h"
extern "C" s32 func_00189340(u8* a, u8* b);
extern "C" void func_001F92E0(u8* a, u8* b);
extern "C" void func_00187350(u8* self, u8* b) {
    if (func_00189340(self, b) != 0) {
        func_001F92E0(self + 0x670, b);
    }
}
