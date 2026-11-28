/*
 * func_0024A610 -- SLUS_218.46, 0x0024A610, 84 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_0024A670(u8* a0, void* a1);
extern "C" void func_003D9AC0(u8* a, s32 flag, u8* c);
extern "C" void func_0024A610(u8* a0, s32 a1) {
    if (a1 != 0) {
        func_0024A670(a0, *(void**)(a0 + 0x2548));
        func_003D9AC0(a0 + 0x2710, 1, a0);
    } else {
        func_003D9AC0(a0 + 0x2710, 0, a0);
    }
}
