/*
 * func_001E4C20 -- SLUS_218.46, 0x001E4C20, 88 bytes. Names are placeholders.
 * TENTATIVE: parameter types and names; meaning of fields and callees.
 */
#include "common.h"
extern "C" s32 func_001856C0(void* a, s32 b);
extern "C" void func_001E3810(void* a);
extern "C" s32 func_001E6A50(void* a);
extern "C" void func_001E5D20(void* a, f32 b);
extern "C" void func_001E4C20(void* self) {
    if (func_001856C0(self, 0x2B) != 0) {
        func_001E3810(self);
    }
    if (func_001E6A50(self) != 0) {
        func_001E5D20(self, 0.0f);
    }
}
