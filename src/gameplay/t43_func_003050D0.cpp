#include "common.h"
extern "C" void CVectorSq_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" s32 func_003050D0(void* v) {
    if (v) {
        char* t = (char*)v;
        if (t) {
            char* b = t + 4;
            if (b) {
                CVectorSq_Destruct(t + 0x14, -1);
                CVectorSq_Destruct(t + 0xC, -1);
                CVectorSq_Destruct(t + 4, -1);
            }
            func_000D6BF0(t);
        }
    }
    return 0;
}
