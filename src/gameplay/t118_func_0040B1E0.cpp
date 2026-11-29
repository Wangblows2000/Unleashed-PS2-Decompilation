#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
class CC_001FA490 { public: char b[0x40]; CC_001FA490(const CC_001FA490&); };
extern CC_001FA490 D_007C2DE0;
extern "C" {
void func_001FA490(CC_001FA490* d, const void* s);
void func_001F9E80(CC_001FA490* m, void* q);
C_0084A2C0 func_001F9D00(const void* m);
C_0084A2C0 func_001F9C80(const void* m);
void func_001F9D70(CC_001FA490* m, const C_0084A2C0& v);
void func_000D9530(void* p);
void func_000D9DD0(CC_001FA490* m, void* p, u32 a, u32 b);
C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
void func_001F94D0(C_0084A2C0* v, f32 f);
}
extern "C" void func_0040B1E0(char* self) {
    u16 tbl[2][2] = {{0, 2}, {2, 0}};
    CC_001FA490 m(D_007C2DE0);
    func_001FA490(&m, self + 0xC0);
    func_001F9E80(&m, self + 0x310);
    func_001F9D70(&m, func_001F9D00(self + 0xC0));
    func_000D9530(self + 0x210 + tbl[*(u8*)(self + 0x28F)][0] * 0x18);
    func_000D9DD0(&m, self + 0x1B0 + tbl[*(u8*)(self + 0x28F)][0] * 0x20, 0x80000000, 0);
    func_001FA490(&m, self + 0xC0);
    C_0084A2C0 v90 = func_001F9C80(self + 0xC0);
    func_001F9E80(&m, self + 0x310);
    func_001F9D70(&m, func_000ED300(func_001F9D00(self + 0xC0), v90));
    func_000D9530(self + 0x228);
    for (u32 i = 0; i < *(u32*)(self + 0x1A0); i++) {
        func_000D9DD0(&m, self + 0x1D0, 0x80000000, 0);
        C_0084A2C0 v80(v90);
        if (i != *(u32*)(self + 0x1A0) - 1) func_001F94D0(&v80, 2.0f);
        func_001F9D70(&m, func_000ED300(func_001F9D00(&m), v80));
    }
    func_000D9530(self + 0x210 + tbl[*(u8*)(self + 0x28F)][1] * 0x18);
    func_000D9DD0(&m, self + 0x1B0 + tbl[*(u8*)(self + 0x28F)][1] * 0x20, 0x80000000, 0);
}
