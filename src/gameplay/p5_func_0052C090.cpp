#include "common.h"
extern "C" s32 D_0089C8F0[];
extern "C" s32 D_0089C8F4[];
extern "C" s32 D_0089C958[];
extern "C" void func_00536420(s32 m);
extern "C" void func_0052C090(void) {
    if (D_0089C8F4[0]) {
        if (D_0089C958[0] != 2) {
            func_00536420(2);
            D_0089C958[0] = 2;
        }
    } else if (D_0089C8F0[0]) {
        if (D_0089C958[0]) {
            func_00536420(0);
            D_0089C958[0] = 0;
        }
    } else {
        if (D_0089C958[0] != 1) {
            func_00536420(1);
            D_0089C958[0] = 1;
        }
    }
}
