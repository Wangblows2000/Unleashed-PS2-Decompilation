#include "common.h"
extern s32* D_0076AF30[]; extern s32* D_0076A2B0[];
extern "C" s32 func_0052CCB0(u32 a) {
    s32* t;
    if (a & 0x80000000) t = D_0076AF30[(a & 0x3FF00) >> 8];
    else t = D_0076A2B0[a >> 8];
    return t[a & 0x7F];
}
