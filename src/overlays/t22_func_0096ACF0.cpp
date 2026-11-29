#include "common.h"
struct S { char pad0[0xA44]; s32 fA44; };
extern "C" s32 func_00278A50(S* s);
extern "C" void func_0096ACF0(S* s) {
    if (!func_00278A50(s)) s->fA44 = 1;
}
