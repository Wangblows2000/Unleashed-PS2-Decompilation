#include "common.h"
class UnkVirt_0024C420 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual s32 v7(); };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" UnkVirt_0024C420* D_00872CAC;
extern "C" void func_005182E0(void* out, s32 a);
extern "C" C_0084A2C0 func_001FA620(void* a, void* b);
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" u8 D_00880F30[];
extern "C" void func_0024C420(void* unused, void* b) {
    char a[0x40];
    func_005182E0(a, D_00872CAC->v7());
    C_0084A2C0 c = func_001FA620(a, D_00880F30);
    func_000DB420(b, &c);
}
