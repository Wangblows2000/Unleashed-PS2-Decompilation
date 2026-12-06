// near miss: 0/16, same ops; scheduler order differs (2*K mul first, mtc1 nop)
#include "common.h"
struct K { f32 v[4]; };
extern "C" K D_007C3380;
struct S { char p0[0x13B8]; f32 b; char p1[0x13E4 - 0x13BC]; f32 a; char p2[0x13FC - 0x13E8]; f32 r; };
extern "C" void func_004A0490(S* self, f32 x) {
    f32 k = D_007C3380.v[0];
    self->a = x;
    self->r = 2.0f * k * (self->a / (k * (2.0f * self->b)));
}
