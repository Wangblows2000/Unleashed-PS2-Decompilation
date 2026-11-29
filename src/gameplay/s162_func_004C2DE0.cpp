#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct M { u8 b[0x40]; };
extern "C" void func_001FA490(M* m, void* p);
extern "C" C_0084A2C0 func_001F9C90(void* p);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& v);
extern "C" f32 func_004C4070(void* p);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 f);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_000D9530(void* p);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001F9D70(M* m, const C_0084A2C0& v);
extern "C" void func_000D9DD0(M* m, void* p, int a, int b);
extern "C" void func_001F92E0(C_0084A2C0* a, const C_0084A2C0& b);
extern "C" void func_004C2DE0(char* s) {
    M m;
    func_001FA490(&m, s + 0xC0);
    C_0084A2C0 c = func_0016F6D0(func_001F93C0(func_001F9C90(s + 0xC0)), func_004C4070(s));
    C_0084A2C0 b = func_000ED2F0(func_001F9D00(s + 0xC0), func_0016F6D0(func_0016F6D0(c, (f32)(u32)(*(u32*)(s + 0x1A0) - 1)), 0.5f));
    C_0084A2C0 a;
    func_001F94C0(&a);
    if (*(u8*)(s + 0x289) < 2) {
    func_000D9530(s + 0x210);
    func_000DB420(a, b);
    for (u32 i = 0; i < *(u32*)(s + 0x1A0);) {
        func_001F9D70(&m, a);
        func_000D9DD0(&m, s + 0x1B0, 0x102, 0);
        i++;
        func_001F92E0(&a, c);
    }
    }
    func_000D9530(s + 0x228);
    func_000DB420(a, b);
    for (u32 i = 0; i < *(u32*)(s + 0x1A0);) {
        func_001F9D70(&m, a);
        func_000D9DD0(&m, s + 0x1D0, 0x102, 0);
        i++;
        func_001F92E0(&a, c);
    }
}
