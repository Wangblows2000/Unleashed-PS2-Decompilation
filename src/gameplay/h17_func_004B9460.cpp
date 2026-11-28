/*
 * func_004B9460 -- SLUS_218.46, 0x004B9460, 72 bytes. Names are placeholders.
 * If func_00216E60(self+0x2E4) is nonzero, returns func_00217440(self+0x2E4, D_008031B0, D_00803080);
 * otherwise returns 0.
 * TENTATIVE: callee meanings and the data addresses.
 */
#include "common.h"
extern "C" s32 func_00216E60(char* p);
extern "C" s32 func_00217440(char* p, char* a, char* b);
extern char D_008031B0[];
extern char D_00803080[];
extern "C" s32 func_004B9460(char* self) {
    if (func_00216E60(self + 0x2E4) != 0) {
        return func_00217440(self + 0x2E4, D_008031B0, D_00803080);
    }
    return 0;
}
