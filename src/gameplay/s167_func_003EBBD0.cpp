#include "common.h"
struct S { f32 t; int on; };
extern "C" void func_003EBBD0(S* s, f32* b, f32 add, f32 thr) {
    if (b[0] * b[0] + b[1] * b[1] < thr) {
        s->t = 0.0f;
        s->on = 0;
    } else {
        s->t += add;
        s->on = 1;
    }
}
