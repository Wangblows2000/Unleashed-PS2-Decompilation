// near miss: 36/43, beql+daddu vs original beqz+nop after func_0018F820 call
#include "common.h"
extern "C" void* func_00164070(void*);
extern "C" s32 func_0018FD90(void*);
extern "C" s32 func_0018F820(void*, f32*, s32, s32, s32);
extern "C" void func_0018B8D0(void*, s32, s32, s32);
extern "C" s32 func_00171DE0(void* a, s32 b, s32 c, s32 d) {
    void* o = func_00164070(a);
    if (!func_0018FD90(o)) {
        f32 v;
        if (func_0018F820(o, &v, c, d, b)) {
            if (v > -0.2f) {
                func_0018B8D0(o, 1, c, d);
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
