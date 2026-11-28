#include "common.h"
extern s32 D_0089C8C0[]; extern s32 D_0089C900[]; extern s32 D_0089C934[];
extern "C" s32 func_005331C0(u32 a) {
    if (a & 1) return 1;
    D_0089C900[0] = D_0089C8C0[0];
    if (a & 0x22) D_0089C900[0] = 1;
    D_0089C934[0] &= ~0x2000;
    return 0;
}
