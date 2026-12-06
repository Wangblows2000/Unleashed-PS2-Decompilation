#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct M { char b[0x40]; } __attribute__((aligned(16)));
extern "C" u8 D_007C2DE0[];
extern "C" void func_000F2810(void*, void*, void*);
extern "C" void func_001FA490(M*, void*);
extern "C" void func_001F9EC0(M*, int);
extern "C" void func_001F9F50(M*, int);
extern "C" C_0084A2C0 func_001FA620(M*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_00517E30(C_0084A2C0*, void*);
extern "C" void Vec3_Normalize(C_0084A2C0*);
extern "C" int func_000D76A0(C_0084A2C0*, C_0084A2C0*, void*);
extern "C" f32 func_00516E00(f32);
extern "C" void func_004D4F10(char* self) {
    *(f32*)(self + 0x28) = *(f32*)(self + 0x18) - *(f32*)(self + 0);
    *(f32*)(self + 0x2C) = *(f32*)(self + 0x1C) - *(f32*)(self + 4);
    *(f32*)(self + 0x30) = *(f32*)(self + 0x20) - *(f32*)(self + 8);
    func_000F2810(self + 0x28, self + 0x34, self + 0x38);
    {
    M m;
    func_001FA490(&m, D_007C2DE0);
    func_001F9EC0(&m, *(int*)(self + 0x34));
    func_001F9F50(&m, *(int*)(self + 0x38));
    C_0084A2C0 a(0.0f, 1.0f, 0.0f);
    func_000DB420(a, func_001FA620(&m, a));
    C_0084A2C0 b;
    func_00517E30(&b, self + 0xC);
    Vec3_Normalize(&b);
    *(int*)(self + 0x3C) = func_000D76A0(&b, &a, self + 0x28);
    }
    f32 y = *(f32*)(self + 0x2C);
    f32 x = *(f32*)(self + 0x28);
    f32 z = *(f32*)(self + 0x30);
    *(f32*)(self + 0x40) = func_00516E00(x * x + y * y + z * z);
}
