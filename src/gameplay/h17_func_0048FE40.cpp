/*
 * func_0048FE40 -- SLUS_218.46, 0x0048FE40, 76 bytes. Names are placeholders.
 * v = func_00680488(); a2 = (v % 2 != 0) ? 4 : 5; func_002C1A00(D_00873260, 5, a2); returns 1.
 * TENTATIVE: meaning of the gp-relative global and of the callee arguments.
 */
#include "common.h"
extern "C" s32 func_00680488();
extern "C" void func_002C1A00(s32 a, s32 b, s32 c);
extern s32 D_00873260;
extern "C" s32 func_0048FE40() {
    s32 v = func_00680488();
    s32 a2 = (v % 2 != 0) ? 4 : 5;
    func_002C1A00(D_00873260, 5, a2);
    return 1;
}
