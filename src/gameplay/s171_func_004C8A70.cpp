#include "common.h"
struct L4C8A70 { char b[0x2C]; s32 n; f32 a; f32 c; char e[0x8]; };
extern "C" void func_00265B20(void* buf, int size, int flags, void* owner);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimRingGenerator3 { public: char pad[0x200]; CC_GimRingGenerator3(L4C8A70* d); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
extern "C" CC_GimRingGenerator3* func_004C8A70(void* owner) {
    L4C8A70 d;
    func_00265B20(&d, 0x40, 0x10000004, owner);
    d.n = 10;
    d.a = 1.0f;
    d.c = 10.0f;
    return new CC_GimRingGenerator3(&d);
}
