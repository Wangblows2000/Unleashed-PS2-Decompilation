#include "common.h"
struct T {
    char pad[0x2C];
    f32 f2c, f30, f34, f38, f3c, f40, f44, f48;
};
extern "C" void func_00265B20(void* d, s32 a, s32 b, void* c);
extern "C" void* func_000D6BD0(u32 n);
class CC_GimEvilColumn2Line { public: char pad[0x2C0]; CC_GimEvilColumn2Line(void* a); };
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void* func_003EA690(void* self) {
    T t;
    func_00265B20(&t, 0x4C, 0x1003000D, self);
    t.f2c = 0.0f;
    t.f30 = 0.0f;
    t.f34 = 0.0f;
    t.f38 = 5.0f;
    t.f3c = 1.0f;
    t.f40 = 0.0f;
    t.f44 = 0.0f;
    t.f48 = 10.0f;
    return new CC_GimEvilColumn2Line(&t);
}
