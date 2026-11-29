#include "common.h"
extern "C" void* func_00164070();
extern "C" s32 func_0018FD90(void*);
extern "C" s32 func_0018F820(void*, f32*, s32, s32, s32);
extern "C" void func_0018B8D0(void*, s32, s32, s32);
extern f32 D_0086F27C;
extern "C" s32 func_00171DE0(s32 a0, s32 a1, s32 a2, s32 a3) {
    void* p = func_00164070();
    if (func_0018FD90(p) == 0) {
        f32 v;
        if (func_0018F820(p, &v, a2, a3, a1) != 0) {
            if (v > D_0086F27C) {
                func_0018B8D0(p, 1, a2, a3);
                return 1;
            }
        }
    }
    return 0;
}
