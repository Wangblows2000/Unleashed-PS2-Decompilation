/*
 * func_001872F0 -- SLUS_218.46, 0x001872F0, 68 bytes. Names are placeholders.
 * If func_00189340(self, b) is nonzero, calls func_001F92E0 on self+0x640 with b.
 * TENTATIVE: parameter types; meaning of the sub-object at +0x640.
 */
#include "common.h"
extern "C" s32 func_00189340(u8* a, u8* b);
extern "C" void func_001F92E0(u8* a, u8* b);
extern "C" void func_001872F0(u8* self, u8* b) {
    if (func_00189340(self, b) != 0) {
        func_001F92E0(self + 0x640, b);
    }
}
