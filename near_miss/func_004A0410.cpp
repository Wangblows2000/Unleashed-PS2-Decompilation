// near miss: 2/16, scheduler hoists 0x13B8 load above store; nop placement differs
#include "common.h"
extern "C" f32 D_007C3380[];
struct S { char p0[0x13B8]; f32 r; char p1[0x13DC-0x13BC]; f32 v; char p2[0x13F4-0x13E0]; f32 w; };
extern "C" void func_004A0410(S* s, f32 v) {
    s->v = v;
    s->w = (2.0f * D_007C3380[0]) * (s->v / (D_007C3380[0] * (2.0f * s->r)));
}
