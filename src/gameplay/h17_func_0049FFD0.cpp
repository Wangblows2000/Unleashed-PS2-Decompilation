/*
 * func_0049FFD0 -- SLUS_218.46, 0x0049FFD0, 76 bytes. Names are placeholders.
 * s0 = self->0x14D0; r = func_001DB1A0(self); if (r < s0) s0 = func_001DB1A0(self); returns s0.
 * TENTATIVE: types of the callee result and of the field.
 */
#include "common.h"
extern "C" u32 func_001DB1A0(char* self);
extern "C" s32 func_0049FFD0(char* self) {
    s32 s0 = *(s32*)(self + 0x14D0);
    u32 r = func_001DB1A0(self);
    if (r < (u32)s0) {
        s0 = (s32)func_001DB1A0(self);
    }
    return s0;
}
