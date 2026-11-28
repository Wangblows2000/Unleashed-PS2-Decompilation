/*
 * func_0024C580 -- SLUS_218.46, 0x0024C580, 84 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" s32 func_0024C630(u8* a0, s32 a1);
extern "C" void func_0024C5E0(u8* a0, s32 a1, s32 a2);
extern "C" s32 func_0024C580(u8* a0, s32 a1, s32 a2) {
    s32 r = func_0024C630(a0, a2);
    if (r < 0) {
        return 0;
    }
    func_0024C5E0(a0, a1, r);
    return 1;
}
