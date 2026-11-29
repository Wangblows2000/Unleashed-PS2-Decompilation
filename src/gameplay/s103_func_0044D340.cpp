#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct W { char b[16]; char p[0x30]; };
extern "C" W func_00416950(char*);
extern "C" C_0084A2C0 func_001F9D00(const W&);
extern "C" f32 func_00416940(char*);
extern "C" int func_001F81F0(const C_0084A2C0&, f32);
extern "C" void func_004164A0(char*);
extern "C" void func_0044D340(char* self, f32 dt) {
    if (*(f32*)(self + 0x22C) > 0.0f) {
        *(f32*)(self + 0x22C) = *(f32*)(self + 0x22C) - dt;
        return;
    }
    *(f32*)(self + 0x224) = *(f32*)(self + 0x224) - *(f32*)(self + 0x228) * dt;
    if (*(f32*)(self + 0x224) < *(f32*)(self + 0x1AC)) *(f32*)(self + 0x224) = *(f32*)(self + 0x1AC);
    if (func_001F81F0(func_001F9D00(func_00416950(self)), func_00416940(self))) func_004164A0(self);
}
