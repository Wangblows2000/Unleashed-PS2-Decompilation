// Family template: V t; func_@A0@(&t, self->N0); *(o->v(+0x10)) = t (four f32 copied one by one); return 1. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19V_@SELF@ { f32 a, b, c, d; };
struct W19O_@SELF@ { u8 pad[0x10]; W19V_@SELF@* v; };
extern "C" void func_@A0@(W19V_@SELF@* out, s32 x);
extern "C" s32 func_@SELF@(u8* self, W19O_@SELF@* o) {
    W19V_@SELF@ t;
    func_@A0@(&t, *(s32*)(self + @N0@));
    W19V_@SELF@* d = o->v;
    d->a = t.a;
    d->b = t.b;
    d->c = t.c;
    d->d = t.d;
    return 1;
}
