#include "common.h"
struct W19Args { s32 a; s32 z; s32 z2; };
extern "C" s32 func_0011C730(void* vm, void* p);
extern "C" s32 func_0011B5A0(void* vm, s32 (*fn)(void*, void*), void* args);
extern "C" s32 func_0011C7A0(void* vm, s32 a) {
    W19Args x;
    x.a = a; x.z2 = 0; x.z = 0;
    return func_0011B5A0(vm, func_0011C730, &x);
}
