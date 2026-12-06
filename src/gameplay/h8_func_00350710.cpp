#include "common.h"
extern "C" void func_00350DB0(char* self, s32 a1);
extern "C" void GimEvilFlame_SendDamageToTarget(char* self);
extern "C" void func_00350710(char* self, f32 x) {
    f32 f = *(f32*)(self + 0x1AC) + x;
    *(f32*)(self + 0x1AC) = f;
    if (!(f < 0.25f)) {
        *(s32*)(self + 0x1AC) = 0;
        func_00350DB0(self, 1);
    }
    GimEvilFlame_SendDamageToTarget(self);
}
