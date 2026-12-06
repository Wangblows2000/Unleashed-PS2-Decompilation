#include "common.h"
struct L4D7790 { char b[0x2C]; s32 a; f32 c; char pad[0x1C]; f32 d; };
extern "C" void func_00265B20(void* buf, int size, int flags, void* owner);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_EnmDarkGaiaEye { public: char pad[0x850]; CC_EnmDarkGaiaEye(L4D7790* d); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
extern "C" CC_EnmDarkGaiaEye* func_004D7790(void* owner) {
    L4D7790 d;
    func_00265B20(&d, 0x54, 0x20000024, owner);
    d.c = 10.0f;
    d.a = 0;
    d.d = 1.0f;
    return new CC_EnmDarkGaiaEye(&d);
}
