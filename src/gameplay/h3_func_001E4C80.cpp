/*
 * func_001E4C80 -- SLUS_218.46, 0x001E4C80, 88 bytes. Names are placeholders.
 * TENTATIVE: parameter types and names; meaning of fields and callees.
 */
#include "common.h"
extern "C" s32 func_0010D330(void* a);
extern "C" s32 func_001856C0(void* a, s32 b);
extern "C" void func_001856D0(void* a, s32 b);
extern u8 D_0087F7B0[16];
extern "C" void func_001E4C80(void* self) {
    if (func_0010D330(&D_0087F7B0[0]) != 0) {
        return;
    }
    if (func_001856C0(self, 0x5B) == 0) {
        *(s32*)((u8*)self + 0x10EC) = 0;
        func_001856D0(self, 0x5B);
    }
}
