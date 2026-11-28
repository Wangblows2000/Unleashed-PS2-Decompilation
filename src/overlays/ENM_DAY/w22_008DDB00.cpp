/* w22: ENM_DAY 0x008DDB00. Per-frame ramp update (dt in f12): when func_008DE330 is false it bumps the counter at +0x201, otherwise advances +0x204 by +0x1A4*dt (clamped to +0x1A4), +0x208 by dt (clamped to +0x1AC) and bumps the counter if +0x1B0 > 0. Roles TENTATIVE. */
#include "common.h"
struct W22S {
    u8 unk0[0x1A4];
    f32 unk1A4;
    u8 unk1A8[4];
    f32 unk1AC;
    f32 unk1B0;
    u8 unk1B4[0x201 - 0x1B4];
    u8 unk201;
    u8 unk202[2];
    f32 unk204;
    f32 unk208;
};
extern "C" s32 func_008DE330(void* a);
extern "C" void func_008DDB00(W22S* self, f32 dt) {
    if (!func_008DE330(self)) {
        self->unk201++;
    } else {
        self->unk204 = self->unk204 + self->unk1A4 * dt;
        if (!(self->unk204 < self->unk1A4)) self->unk204 = self->unk1A4;
        self->unk208 += dt;
        if (!(self->unk208 <= self->unk1AC)) {
            self->unk208 = self->unk1AC;
            if (self->unk1B0 > 0.0f) self->unk201++;
        }
    }
}
