#include "common.h"
extern "C" void* func_0016C030(void* a);
extern "C" s32 func_0016EEE0(void* v);
extern "C" void func_0016B270(void* a);
extern "C" void func_0017AB60(void* a);
extern "C" void func_0017AB10(void* a) {
    void* v = func_0016C030(a);
    if (func_0016EEE0(v) == 0) {
        func_0016B270(a);
        func_0017AB60(a);
    }
}
