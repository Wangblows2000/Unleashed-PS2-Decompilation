/*
 * func_00251170 -- SLUS_218.46, 0x00251170, 72 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void func_0024BF30(u8* a, s32 b, s32 c);
extern "C" void func_002676B0(u8* a, s32 b, u8* c);
extern "C" void func_00251170(u8* a0) {
    func_0024BF30(a0, 0xC, 0);
    if (*(s32*)(a0 + 0xA54) != 3) {
        func_002676B0(a0 + 0xA50, 3, a0);
    }
}
