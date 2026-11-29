#include "common.h"
extern "C" void func_003171F0(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" s32 func_00304570(void* v) {
    if (v) {
        char* t = (char*)v;
        if (t) {
            func_003171F0(t + 0x10, -1);
            func_003171F0(t + 0x8, -1);
            func_003171F0(t, -1);
            func_000D6BF0(t);
        }
    }
    return 0;
}
