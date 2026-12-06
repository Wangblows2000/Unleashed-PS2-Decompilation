#include "common.h"
extern "C" s32 D_0089C8C0[];
extern "C" s32 D_0089C8F0[];
extern "C" s32 D_0089C900[];
extern "C" s32 D_0089C908[];
extern "C" s32 D_0089C914[];
extern "C" s32 D_0089C91C[];
extern "C" s32 D_0089C920[];
extern "C" s32 D_0089C930[];
extern "C" s32 D_0089C934[];
extern "C" s32 func_00523900(u32 a, u32 b) {
    if (a & 1) {
        return 1;
    }
    D_0089C8F0[0] = 0;
    D_0089C914[0] = 0;
    D_0089C900[0] = D_0089C8C0[0];
    D_0089C91C[0] = 0;
    D_0089C920[0] = 0;
    D_0089C930[0] = 0;
    D_0089C908[0] = 0;
    D_0089C934[0] = 0;
    if (a & 0x22) {
        D_0089C900[0] = 1;
    }
    if (b & 2) {
        D_0089C920[0] = 1;
        D_0089C930[0] = 0x40;
    }
    return 0;
}
