/*
 * func_00240D20 -- SLUS_218.46, 0x00240D20, 84 bytes. Names are placeholders.
 * If *p != 0: a = b = 0; func_006DA728(*p, &a, &b); returns (a * 10) / b. Else returns 0.
 * TENTATIVE: parameter type and names; meaning of the call and the scale factor.
 */
#include "common.h"
extern "C" void func_006DA728(void* a0, s32* a1, s32* a2);
extern "C" s32 func_00240D20(void** p) {
    if (*p != 0) {
        s32 a = 0;
        s32 b = 0;
        func_006DA728(*p, &a, &b);
        return (a * 10) / b;
    }
    return 0;
}
