/*
 * func_001C63E0 -- SLUS_218.46, 0x001C63E0, 64 bytes. Names are placeholders.
 * TENTATIVE: parameter types and names; meaning of fields and callees.
 */
#include "common.h"
extern "C" s32 func_00178630(void* a, s32 b);
extern "C" void func_002D62C0(void* a, s32 b);
extern "C" void func_001C63E0(u8* self) {
    u8* o = *(u8**)(self + 0x170);
    if (func_00178630(o + 0x120, 0xE) != 0) {
        func_002D62C0(o + 0x3FC, 0x11);
    }
}
