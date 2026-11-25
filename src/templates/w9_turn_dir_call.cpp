// Family template (TENTATIVE): as w9_turn_toward_call with the target passed straight to func_@A0@:
// this->unk@N0@ += func_@A1@(this, this->unk@N0@, func_@A0@(this, d), lim); func_@A2@(this). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
s32 func_@A0@(void* self, void* d);
s32 func_@A1@(void* self, s32 cur, s32 want, s32 lim);
void func_@A2@(void* self);
}
struct W9TurnA {
    u8 pad[@N0@];
    s32 angle;
};
extern "C" void func_@SELF@(W9TurnA* self, void* d, s32 lim) {
    s32 want = func_@A0@(self, d);
    self->angle += func_@A1@(self, self->angle, want, lim);
    func_@A2@(self);
}
