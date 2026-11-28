/*
 * func_00240CD0 -- SLUS_218.46, 0x00240CD0, 72 bytes. Names are placeholders.
 * If *p == 0 returns 0. Else a = b = 0; func_006DA728(*p, &a, &b); returns a / b.
 * TENTATIVE: parameter type and names; meaning of the call and the division.
 */
#include "common.h"
extern "C" void func_006DA728(void* a0, s32* a1, s32* a2);
extern "C" s32 func_00240CD0(void** p) {
    if (*p != 0) {
        s32 a = 0;
        s32 b = 0;
        func_006DA728(*p, &a, &b);
        return a / b;
    }
    return 0;
}
