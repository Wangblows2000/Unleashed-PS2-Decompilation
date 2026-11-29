#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct V { char b[64]; } __attribute__((aligned(16)));
extern "C" void func_00416950(void*, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" f32 func_00416940(void*);
extern "C" int func_001F81F0(const C_0084A2C0&, f32);
extern "C" void func_004164A0(void*);
extern "C" void func_004162E0(char* self, f32 dt) {
    if (*(f32*)(self + 0x22C) > 0.0f) {
        *(f32*)(self + 0x22C) = *(f32*)(self + 0x22C) - dt;
        return;
    }
    *(f32*)(self + 0x224) = *(f32*)(self + 0x224) + *(f32*)(self + 0x228) * dt;
    if (*(f32*)(self + 0x224) >= *(f32*)(self + 0x1A0)) *(f32*)(self + 0x224) = *(f32*)(self + 0x1A0);
    V v;
    func_00416950(&v, self);
    if (func_001F81F0(func_001F9D00(&v), func_00416940(self))) func_004164A0(self);
}
