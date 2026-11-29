#include "common.h"
extern "C" f32 D_008709B4;
struct T { int state; f32 a; f32 b; f32 c; };
struct S { char pad[0x1C]; T t[1]; };
extern "C" int func_0038D820(S* s, int idx, int flag) {
    T* t = &s->t[idx];
    t->c += D_008709B4;
    if (flag) {
        int r = 0;
        if (t->state == 0) {
            r = 1;
            t->state = 1;
            t->c = 0.0f;
        }
        t->a += D_008709B4;
        t->b = 0.0f;
        if (!(t->a < 0.23f)) {
            t->state = 0;
            t->a = 0.0f;
        }
        return r;
    }
    t->b += D_008709B4;
    if (!(t->b < 0.1f)) {
        t->state = 0;
        t->a = 0.0f;
    }
    return 0;
}
