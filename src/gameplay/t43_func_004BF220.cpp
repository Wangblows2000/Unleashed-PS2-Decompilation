#include "common.h"
struct T { char pad[0x2C]; s32 f2c, f30, f34, f38, f3c, f40, f44, f48; };
extern "C" void func_00265B20(void* d, s32 a, s32 b, void* c);
extern "C" void* func_000D6BD0(u32 n);
class CC_GimEntrDoor { public: char pad[0x300]; CC_GimEntrDoor(void* a); };
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void* func_004BF220(void* self) {
    T t;
    func_00265B20(&t, 0x4C, 0x10040003, self);
    t.f2c = 0;
    t.f30 = 0;
    t.f38 = 0;
    t.f34 = 0;
    t.f3c = 0;
    t.f40 = 0;
    t.f44 = 0;
    t.f48 = 0;
    return new CC_GimEntrDoor(&t);
}
