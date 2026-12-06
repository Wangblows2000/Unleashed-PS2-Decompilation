#include "common.h"
class CVector { public: char pad[0xC]; CVector() {} virtual ~CVector() {} };
struct A64 { char b[0x40]; };
extern "C" void func_001FA490(A64*, void*);
extern "C" CVector func_001F9C90(void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" f32 func_004C4070(void*);
extern "C" CVector func_0016F6D0(f32, const CVector&);
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_000ED2F0(const CVector&, const CVector&);
extern "C" void func_001F94C0(CVector*);
extern "C" void func_000D9530(void*);
extern "C" CVector func_000DB420(CVector&, CVector&);
extern "C" void func_001F9D70(A64*, CVector*);
extern "C" void func_000D9DD0(A64*, void*, int, int);
extern "C" void func_001F92E0(CVector*, CVector*);
extern "C" void func_004C2C60(char* self) {
    A64 a;
    func_001FA490(&a, self + 0xC0);
    CVector d = func_0016F6D0(func_004C4070(self), func_001F93C0(func_001F9C90(self + 0xC0)));
    CVector i = func_000ED2F0(func_001F9D00(self + 0xC0), func_0016F6D0(0.5f, func_0016F6D0((f32)(u32)(*(u32*)(self + 0x1A0) - 1), d)));
    CVector j;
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
