#include "common.h"
struct P { char p[4]; u16 f4; };
struct S { char p[0x1C4]; f32 f1C4; char p2[8]; P* a[16]; f32 b[17]; s32 c[1]; };
extern "C" void func_003BFE80(S* s, s32 i) {
    if (s->a[i] && (s->a[i]->f4 & 1)) {
        s->a[i] = 0;
        s->c[i] = 0;
        f32 v = s->f1C4;
        if (v >= 0.0f) s->b[i] = v;
        else s->b[i] = 1.0f;
    }
}
