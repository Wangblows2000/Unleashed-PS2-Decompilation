/*
 * func_00158680 -- SLUS_218.46, 0x00158680, 76 bytes. Names are placeholders.
 * r = sq_getinstanceup(a, b, &t, 0x80000002); if r < 0 returns -1; else *out = t->0x10 and returns 0.
 * TENTATIVE: parameter types; meaning of the fields and the callee.
 */
#include "common.h"
extern "C" s32 sq_getinstanceup(void* a, void* b, void* c, u32 d);
extern "C" s32 func_00158680(void* a, void* b, s32* out) {
    u8* t;
    s32 r = sq_getinstanceup(a, b, &t, 0x80000002);
    if (r < 0) {
        return -1;
    }
    *out = *(s32*)(t + 0x10);
    return 0;
}
