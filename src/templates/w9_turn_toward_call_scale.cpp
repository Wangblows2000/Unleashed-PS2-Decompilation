// Family template (TENTATIVE): as w9_turn_toward_call, then unk@N1@ = unk@N2@ * scale and unk@N3@ = unk@N4@ * scale.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A1@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A1@() {}
};
extern "C" {
C_@A1@ func_@A0@(void* target, void* pos);
s32 func_@A2@(void* self, C_@A1@* d);
s32 func_@A3@(void* self, s32 cur, s32 want, s32 lim);
void func_@A4@(void* self);
}
struct W9TurnA {
    u8 pad[@N0@];
    s32 angle;
};
extern "C" void func_@SELF@(W9TurnA* self, void* target, s32 lim, f32 scale) {
    C_@A1@ d = func_@A0@(target, (u8*)self + 0x520);
    s32 want = func_@A2@(self, &d);
    self->angle += func_@A3@(self, self->angle, want, lim);
    func_@A4@(self);
    *(f32*)((u8*)self + @N1@) = *(f32*)((u8*)self + @N2@) * scale;
    *(f32*)((u8*)self + @N3@) = *(f32*)((u8*)self + @N4@) * scale;
}
