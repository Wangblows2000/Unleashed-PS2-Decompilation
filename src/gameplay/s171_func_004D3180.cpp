#include "common.h"
struct L4D3180 { char b[0x2C]; s32 a, c, d, e, f, g; };
extern "C" void func_00265B20(void* buf, int size, int flags, void* owner);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimEvilDamagable2 { public: char pad[0x210]; CC_GimEvilDamagable2(L4D3180* d); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
extern "C" CC_GimEvilDamagable2* func_004D3180(void* owner) {
    L4D3180 d;
    func_00265B20(&d, 0x44, 0x1003001C, owner);
    d.a = 0;
    d.c = 0;
    d.d = 0;
    d.e = 0;
    d.f = 0;
    d.g = 0;
    return new CC_GimEvilDamagable2(&d);
}
