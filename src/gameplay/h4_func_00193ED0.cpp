/*
 * func_00193ED0 -- SLUS_218.46, 0x00193ED0, 60 bytes. Names are placeholders.
 * Returns when the argument is null or argument+4 is null; otherwise if the word at
 * argument+4 has bit 0 set, calls func_000D6BF0 on the word at argument+0xC.
 * TENTATIVE: parameter type; meaning of the bit and the callee.
 */
#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" void func_00193ED0(void* unused, u8* a) {
    if (a == 0) {
        return;
    }
    if (a + 4 == 0) {
        return;
    }
    if ((*(u32*)(a + 4) & 1) != 0) {
        func_000D6BF0(*(void**)(a + 0xC));
    }
}
