#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct W { char b[0x40]; };
extern "C" void func_001FA490(W* w, void* p);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" C_0084A2C0 func_001F9CF0(void* p);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& a, f32 f);
extern "C" void func_001F92E0(C_0084A2C0* a, const C_0084A2C0& b);
extern "C" void func_001F9D70(W* w, const C_0084A2C0& a);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9DD0(W* w, void* p, int a, int b);
extern "C" void func_003EA040(char* self) {
    W w;
    func_001FA490(&w, self + 0xC0);
    C_0084A2C0 t50 = func_001F9D00(self + 0xC0);
    C_0084A2C0 t40 = func_0016F6D0(func_001F9CF0(self + 0xC0), 1.0f);
    func_000D9530(self + 0x234);
    func_000D9DD0(&w, self + 0x1DC, 0x101, 0);
    func_000D9530(self + 0x24C);
    u32 i = 0;
    goto test;
body:
    func_000D9DD0(&w, self + 0x1FC, 0x101, 0);
    func_001F92E0(&t50, t40);
    func_001F9D70(&w, t50);
    i++;
test:
    if (i < *(u32*)(self + 0x1A0)) goto body;
    func_000D9530(self + 0x21C);
    func_000D9DD0(&w, self + 0x1BC, 0x101, 0);
}
