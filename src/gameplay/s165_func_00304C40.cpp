#include "common.h"
extern "C" void CVectorSq_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" s32 func_00304C40(void* v) {
    if (v) {
        char* t = (char*)v;
        if (t) {
            CVectorSq_Destruct(t + 0x10, -1);
            CVectorSq_Destruct(t + 0x8, -1);
            CVectorSq_Destruct(t, -1);
            func_000D6BF0(t);
        }
    }
    return 0;
}
