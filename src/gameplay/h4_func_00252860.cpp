/*
 * func_00252860 -- SLUS_218.46, 0x00252860, 80 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_002F37A0(u8* a);
extern "C" void* func_00252860(u8* a0) {
    u8* p = a0;
    do {
        func_002F37A0(p);
        p += 4;
    } while (p < a0 + 0x80);
    *(s32*)(a0 + 0x80) = 0;
    return a0;
}
