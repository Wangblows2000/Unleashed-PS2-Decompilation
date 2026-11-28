/*
 * func_0018F550 -- SLUS_218.46, 0x0018F550, 88 bytes. Names are placeholders.
 * Returns 0 when b is null. Otherwise calls func_00304070 and func_003040C0 on self+0x570,
 * returns 0 when the second call returns zero, else the word at self+0x5A4.
 * TENTATIVE: parameter types; meanings of callee results.
 */
#include "common.h"
extern "C" void func_00304070(u8* a);
extern "C" s32 func_003040C0(u8* a, u8* b);
extern "C" s32 func_0018F550(u8* self, u8* b) {
    if (b != 0) {
        func_00304070(self + 0x570);
        if (func_003040C0(self + 0x570, b) != 0) {
            return *(s32*)(self + 0x5A4);
        }
    }
    return 0;
}
