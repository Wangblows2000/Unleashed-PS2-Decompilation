/*
 * func_002511F0 -- SLUS_218.46, 0x002511F0, 64 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void* D_008733FC;
extern "C" void func_001FA490(u8* a, u8* b);
extern "C" void func_002511F0(u8* a0) {
    u8 buf[0x40];
    if (D_008733FC != 0) {
        func_001FA490(buf, (u8*)D_008733FC + 0x150);
        func_001FA490(a0 + 0x80, buf);
    }
}
