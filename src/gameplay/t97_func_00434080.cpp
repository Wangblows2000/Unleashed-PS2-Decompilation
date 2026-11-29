#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& s) { func_001F9760(this, &s); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 C;
struct Q { f32 v[4]; Q() {} };
struct M { f32 v[16]; };
extern "C" {
Q func_001F8B90(void* m);
void func_001FA490(void* d, void* s);
char* func_00434400(void* s, s32 i);
C func_000ED2F0(const C& a, const C& b);
C func_001F93C0(const C& a);
Q func_001F8BE0(const C& a, const C& b);
f32 func_001F94F0(const C* a, const C* b);
void func_001FA0A0(M* m);
void func_001FA0B0(M* m, const C* v);
void func_001F9E80(M* m, const Q* q);
void func_00434080(s32* self, void* m) {
    Q q0 = func_001F8B90(m);
    func_001FA490(self + 0xC, m);
    self[0x1C] = 0;
    for (s32 i = 0; i < self[0]; i++) {
        M mtx;
        C a(*(C*)func_00434400(self, i - 1));
        C b(*(C*)func_00434400(self, i));
        C c(0.0f, 1.0f, 0.0f);
        C e = func_001F93C0(func_000ED2F0(a, b));
        Q f = func_001F8BE0(c, e);
        f32 d = func_001F94F0(&a, &b);
        func_001FA0A0(&mtx);
        func_001FA0B0(&mtx, &b);
        func_001F9E80(&mtx, &f);
        func_001F9E80(&mtx, &q0);
        func_001FA490(func_00434400(self, i) + 0x20, &mtx);
        *(f32*)(func_00434400(self, i) + 0x60) = d;
    }
}
}
