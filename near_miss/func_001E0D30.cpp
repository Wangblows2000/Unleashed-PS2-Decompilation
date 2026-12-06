// near miss: 19/29, func_00184920 test gets bnel+r=0 instead of bnez+nop
#include "common.h"
extern "C" u8 D_0087F7B0[];
extern "C" s32 func_0010DDD0(void* p);
extern "C" s32 func_0010D330(void* p);
extern "C" s32 func_00184920(void* s);
extern "C" s32 func_001E6A50(void* s);
extern "C" s32 func_001E0D30(void* s) {
    if (!func_0010DDD0(D_0087F7B0)) return 0;
    if (!func_001E6A50(s)) {
        if (func_00184920(s) || func_0010D330(D_0087F7B0)) return 0;
        return 1;
    }
    return 0;
}
