/*
 * func_001CA2E0 -- SLUS_218.46, 0x001CA2E0, 72 bytes. Names are placeholders.
 * TENTATIVE: parameter types and names; meaning of fields and callees.
 */
#include "common.h"
extern "C" s32 func_001E47D0(void* a);
extern "C" void func_001856E0(void* a, s32 b);
extern "C" void func_001E30D0(void* a);
extern "C" void func_001CA2E0(u8* self) {
    u8* s0 = *(u8**)(self + 0x170);
    if (func_001E47D0(s0) != 0) {
        func_001856E0(s0, 0x37);
    }
    func_001E30D0(s0);
}
