#include "common.h"
extern "C" s32 func_00119AD0(void* vm);
extern "C" s32 func_0011AD00(void* vm, s32 a, s32 b, s32 c);
extern "C" s32 func_0011F840(void* vm) {
    s32 r = func_0011AD00(vm, func_00119AD0(vm) - 1, 1, 0);
    if (r >= 0) return 1;
    return -1;
}
