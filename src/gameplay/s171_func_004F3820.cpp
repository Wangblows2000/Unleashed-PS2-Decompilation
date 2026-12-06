#include "common.h"
struct L4F3820 { char b[0x2C]; f32 a; s32 c; s32 d; };
extern "C" void func_00265B20(void* buf, int size, int flags, void* owner);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" f32 D_0087084C;
class CC_GimEvilCrank2 { public: char pad[0x340]; CC_GimEvilCrank2(L4F3820* d); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
extern "C" CC_GimEvilCrank2* func_004F3820(void* owner) {
    L4F3820 d;
    func_00265B20(&d, 0x38, 0x1003001D, owner);
    d.a = D_0087084C;
    d.c = 0;
    d.d = 0;
    return new CC_GimEvilCrank2(&d);
}
