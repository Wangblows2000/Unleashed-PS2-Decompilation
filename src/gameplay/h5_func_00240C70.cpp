/*
 * func_00240C70 -- SLUS_218.46, 0x00240C70, 92 bytes. Names are placeholders.
 * If *p == 0 returns 0. Else a = b = 0; func_006DA728(*p, &a, &b); returns (1000 * a) / b.
 * TENTATIVE: parameter type and names; meaning of the call and the scale factor.
 */
#include "common.h"
extern "C" void func_006DA728(void* a0, s32* a1, s32* a2);
extern "C" s32 func_00240C70(void** p) {
    if (*p != 0) {
        s32 a = 0;
        s32 b = 0;
        func_006DA728(*p, &a, &b);
        return (a * 1000) / b;
    }
    return 0;
}
