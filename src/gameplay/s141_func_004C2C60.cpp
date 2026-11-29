#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct A64 { char b[0x40]; };
extern "C" void func_001FA490(A64*, void*);
extern "C" C_0084A2C0 func_001F9C90(void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" f32 func_004C4070(void*);
extern "C" C_0084A2C0 func_0016F6D0(f32, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" void func_000D9530(void*);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0&, C_0084A2C0&);
extern "C" void func_001F9D70(A64*, C_0084A2C0*);
extern "C" void func_000D9DD0(A64*, void*, int, int);
extern "C" void func_001F92E0(C_0084A2C0*, C_0084A2C0*);
extern "C" void func_004C2C60(char* self) {
    A64 a;
    func_001FA490(&a, self + 0xC0);
    C_0084A2C0 d = func_0016F6D0(func_004C4070(self), func_001F93C0(func_001F9C90(self + 0xC0)));
    C_0084A2C0 i = func_000ED2F0(func_001F9D00(self + 0xC0), func_0016F6D0(0.5f, func_0016F6D0((f32)(u32)(*(u32*)(self + 0x1A0) - 1), d)));
    C_0084A2C0 j;
    func_001F94C0(&j);
    func_000D9530(self + 0x210);
    func_000DB420(j, i);
    u32 n = 0;
    goto test;
body:
    func_001F9D70(&a, &j);
    func_000D9DD0(&a, self + 0x1B0, 0x102, 0);
    n++;
    func_001F92E0(&j, &d);
test:
    if (n < *(u32*)(self + 0x1A0)) goto body;
}
