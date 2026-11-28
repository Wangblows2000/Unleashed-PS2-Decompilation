#include "common.h"
struct W19Args { s32 a; s32 z; s32 b; };
extern "C" s32 func_0011C6F0(void* vm, void* p);
extern "C" s32 func_00116810(void* vm, s32 (*fn)(void*, void*), void* args);
extern "C" s32 func_0011C770(void* vm, s32 a, s32 b) {
    W19Args x;
    x.a = a; x.b = b; x.z = 0;
    return func_00116810(vm, func_0011C6F0, &x);
}
