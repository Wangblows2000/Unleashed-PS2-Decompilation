// Family template (TENTATIVE): d = func_@A0@(target, this + 0x520) (vector, vptr C_@A1@ at +0xC);
// this->unk@N0@ += func_@A3@(this, this->unk@N0@, func_@A2@(this, &d), lim); func_@A4@(this). Names UNKNOWN.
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
extern "C" void func_@SELF@(W9TurnA* self, void* target, s32 lim) {
    C_@A1@ d = func_@A0@(target, (u8*)self + 0x520);
    s32 want = func_@A2@(self, &d);
    self->angle += func_@A3@(self, self->angle, want, lim);
    func_@A4@(self);
}
