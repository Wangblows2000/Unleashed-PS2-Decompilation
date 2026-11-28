#include "common.h"
struct S { char p[0x660]; f32 t; };
extern "C" f32 D_0087008C;
extern "C" void func_001871A0(S* s, f32 x) {
    if (x < 0.0f) s->t = (f32)-100000000;
    else if (x < D_0087008C) s->t = 0.0f;
    else s->t = -x;
}
