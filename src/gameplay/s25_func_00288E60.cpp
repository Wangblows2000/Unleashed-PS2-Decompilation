#include "common.h"
extern "C" s32 func_00288DB0(s32 a, s32 b);
extern "C" void func_00288EF0();
extern s32 D_0087314C;
extern "C" s32 D_00881300[];
extern "C" void func_00288E60(s32* out, s32 idx, s32 k, s32* tab) {
    s32 r = func_00288DB0(idx, k);
    if (r < 0) {
        if (!D_0087314C) func_00288EF0();
        *out = D_00881300[idx];
    } else {
        *out = tab[r];
    }
}
