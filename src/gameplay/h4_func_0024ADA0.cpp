/*
 * func_0024ADA0 -- SLUS_218.46, 0x0024ADA0, 92 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" s32 func_0038A820(s32 a);
extern "C" void func_002C5C30(u8* a, s32 b, s32 c, s32 d);
extern "C" void func_0024ADA0(void* unused, u8* s0) {
    if (func_0038A820(0) != 0) {
        func_002C5C30(s0, 0x10, 1, 0);
    } else {
        func_002C5C30(s0, 0, 0, 0);
    }
}
