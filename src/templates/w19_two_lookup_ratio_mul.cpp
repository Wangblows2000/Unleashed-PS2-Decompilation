// Family template: two table lookups func_@A1@(self->h, &p, &v, id) with default D_@A0@; result = self->k * ((v1 * func_@A2@(p1)) / sq(v2 * func_@A2@(p2))). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@;
struct W19S_@SELF@ { u8 pad[@N2@]; void* h; u8 pad2[@N3@ - @N2@ - 4]; f32 k; };
extern "C" s32 func_@A1@(void* h, void** o1, f32* o2, s32 id);
extern "C" f32 func_@A2@(void* p);
extern "C" f32 func_@SELF@(W19S_@SELF@* s) {
    void* p1; f32 v1;
    f32 a;
    if (func_@A1@(s->h, &p1, &v1, @N0@)) a = v1 * func_@A2@(p1);
    else a = D_@A0@;
    void* p2; f32 v2;
    f32 b;
    if (func_@A1@(s->h, &p2, &v2, @N1@)) b = v2 * func_@A2@(p2);
    else b = D_@A0@;
    return s->k * (a / (b * b));
}
