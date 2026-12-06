// near miss: 26/28 ignoring relocs, compiler emits beql+lui instead of beqz+nop on first test
#include "common.h"
extern "C" s32 D_0089C8F0[];
extern "C" s32 D_0089C958[];
extern "C" void func_00536420(s32);
extern "C" void func_00523C60(void) {
    if (D_0089C8F0[0] != 0) {
        if (D_0089C958[0] != 0) {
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
