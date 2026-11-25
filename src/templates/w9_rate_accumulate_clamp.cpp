// Family template (TENTATIVE): if !func_@A0@(this) { ++count; return; } level = min(level + rate * dt, rate);
// timer += dt; if timer > limit { timer = limit; if threshold > 0 then ++count }. Field roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Rate {
    u8 unk0[0x1A4];
    f32 unk1A4;
    u8 unk1A8[4];
    f32 unk1AC;
    f32 unk1B0;
    u8 unk1B4[0x81];
    u8 unk235;
    u8 unk236[2];
    f32 unk238;
    f32 unk23C;
};
extern "C" s32 func_@A0@(void* self);
extern "C" void func_@SELF@(W9Rate* self, f32 dt) {
    if (!func_@A0@(self)) {
        self->unk235++;
        return;
    }
    self->unk238 = self->unk238 + self->unk1A4 * dt;
    if (self->unk238 >= self->unk1A4) {
        self->unk238 = self->unk1A4;
    }
    self->unk23C += dt;
    if (self->unk23C <= self->unk1AC) {
        return;
    }
    self->unk23C = self->unk1AC;
    if (self->unk1B0 > 0.0f) {
        self->unk235++;
    }
}
