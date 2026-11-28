/*
 * func_00163B50 -- SLUS_218.46, 0x00163B50, 64 bytes. Names are placeholders.
 * while (self->0x30 > 0) func_001632F0(self, 0.0f).
 * TENTATIVE: parameter type; meaning of the field and callee.
 */
#include "common.h"
extern "C" void func_001632F0(void* a, f32 b);
extern "C" void func_00163B50(void* self) {
    while (*(s32*)((u8*)self + 0x30) > 0) {
        func_001632F0(self, 0.0f);
    }
}
