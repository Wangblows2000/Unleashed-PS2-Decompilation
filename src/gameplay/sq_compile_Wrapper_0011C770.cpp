#include "common.h"
struct W19Args { s32 a; s32 z; s32 b; };
extern "C" s32 func_0011C6F0(void* vm, void* p);
extern "C" s32 sq_compile(void* vm, s32 (*fn)(void*, void*), void* args);
extern "C" s32 sq_compile_Wrapper(void* vm, s32 a, s32 b) {
    W19Args x;
    x.a = a; x.b = b; x.z = 0;
    return sq_compile(vm, func_0011C6F0, &x);
}
/* sq_compile_Wrapper was func_0011C770 (address 0x0011C770); evidence: analysis/naming/names.csv */
