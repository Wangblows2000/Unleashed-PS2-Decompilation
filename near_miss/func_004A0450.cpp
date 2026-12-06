// near miss: 2/16, 2*pi product scheduled late; original has nop after mtc1
#include "common.h"
extern "C" const f32 D_007C3380[];
struct U { char pad0[0x13B8]; f32 f13B8; char p1[0x13E0 - 0x13BC]; f32 f13E0; char p2[0x13F8 - 0x13E4]; f32 f13F8; };
extern "C" void func_004A0450(U* t, f32 v) {
    t->f13E0 = v;
    t->f13F8 = (2.0f * D_007C3380[0]) * (t->f13E0 / (D_007C3380[0] * (2.0f * t->f13B8)));
}
