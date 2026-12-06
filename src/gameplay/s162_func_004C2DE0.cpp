#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
struct M { u8 b[0x40]; };
extern "C" void func_001FA490(M* m, void* p);
extern "C" CVector func_001F9C90(void* p);
extern "C" CVector func_001F93C0(const CVector& v);
extern "C" f32 func_004C4070(void* p);
extern "C" CVector func_0016F6D0(const CVector& v, f32 f);
extern "C" CVector func_001F9D00(void* p);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" void func_001F94C0(CVector* v);
extern "C" void func_000D9530(void* p);
extern "C" CVector func_000DB420(const CVector& a, const CVector& b);
extern "C" void func_001F9D70(M* m, const CVector& v);
extern "C" void func_000D9DD0(M* m, void* p, int a, int b);
extern "C" void func_001F92E0(CVector* a, const CVector& b);
extern "C" void func_004C2DE0(char* s) {
    M m;
    func_001FA490(&m, s + 0xC0);
    CVector c = func_0016F6D0(func_001F93C0(func_001F9C90(s + 0xC0)), func_004C4070(s));
    CVector b = func_000ED2F0(func_001F9D00(s + 0xC0), func_0016F6D0(func_0016F6D0(c, (f32)(u32)(*(u32*)(s + 0x1A0) - 1)), 0.5f));
    CVector a;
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
