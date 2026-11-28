/*
 * func_0024BDC0 -- SLUS_218.46, 0x0024BDC0, 88 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_001EF2E0(u8* a, u8* b);
extern "C" void func_001F9E20(u8* a, u8* b);
extern "C" void func_001FA490(u8* a, u8* b);
extern "C" u8* func_0024BDC0(u8* a0) {
    if (*(u8*)(a0 + 0x37D) == 0) {
        u8 b2[0x40];
        u8 b1[0x40];
        func_001EF2E0(b1, a0);
        func_001F9E20(b2, b1);
        func_001FA490(a0 + 0x610, b2);
        *(u8*)(a0 + 0x37D) = 1;
    }
    return a0 + 0x610;
}
