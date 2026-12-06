#include "common.h"
struct T { char pad[0x2C]; f32 f2c, f30; f32 f34, f38, f3c, f40, f44; };
extern "C" void func_00265B20(void* d, s32 a, s32 b, void* c);
extern "C" void* func_000D6BD0(u32 n);
class CC_GimTriggerPlaneChangeCamera { public: char pad[0x220]; CC_GimTriggerPlaneChangeCamera(void* a); };
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void* func_00419470(void* self) {
    T t;
    func_00265B20(&t, 0x48, 0x10050004, self);
    t.f2c = 10.0f;
    t.f30 = 10.0f;
    t.f34 = 0.0f;
    t.f38 = 0.0f;
    t.f3c = 0.0f;
    t.f40 = 0.0f;
    t.f44 = 0.0f;
    return new CC_GimTriggerPlaneChangeCamera(&t);
}
