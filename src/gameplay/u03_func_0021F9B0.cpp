#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void func_00286430(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" s32 func_0021F9B0(void* v) {
    if (v) {
        char* t = (char*)v;
        if (t) {
            if (t) {
                *(void**)t = D_00850390;
                func_00286430(t, 0);
            }
            func_000D6BF0(t);
        }
    }
    return 0;
}
