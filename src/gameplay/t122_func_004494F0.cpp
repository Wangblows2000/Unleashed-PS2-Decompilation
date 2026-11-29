#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Q { f32 x, y, z, w; Q(const Q&); };
struct M40 { char b[0x40]; };
class UnkVirt_004494F0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 a); };
struct G { char p0[0x20]; s32 m20; };
struct Self { char p0[0x170]; u32 m170; char p1[0x198 - 0x174]; M40* m198; };
extern "C" {
extern G* D_008736E4;
extern f32 D_008708A0;
extern f32 D_00870740;
extern s32 D_00872FD0;
void func_001FA410(M40* m);
Q func_001F8BE0(const C_0084A2C0& a, const C_0084A2C0& b);
f32 func_001F93A0(const C_0084A2C0* a);
void* func_000D6BE0(unsigned int n);
void* func_00539830(void* p, void* ctor, void* dtor, s32 sz, s32 n);
void func_00449780(void* p);
void func_00108E40(Self* s, s32 a, f32 b, f32 c, f32 d);
s32 func_00680488();
M40 func_001FA1B0(const Q& q);
C_0084A2C0 func_001DA790(const M40& m, const C_0084A2C0& v);
C_0084A2C0 func_000DB420(C_0084A2C0* a, const C_0084A2C0& b);
C_0084A2C0 func_001F93C0(const C_0084A2C0& a);
C_0084A2C0 func_0016F6D0(const C_0084A2C0& a, f32 f);
UnkVirt_004494F0* func_001090D0(Self* s, u32 i);
void func_00215630(void* p, s32 a);
void func_002152F0(void* p, M40* m);
void func_002153F0(void* p, C_0084A2C0* v);
void func_001FA490(M40* d, const void* s);
}
extern "C" void func_004494F0(Self* self, void* a1, const C_0084A2C0& a) {
    M40 m;
    func_001FA410(&m);
    Q q = func_001F8BE0(C_0084A2C0(0.0f, 1.0f, 0.0f), a);
    f32 len = func_001F93A0(&a);
    C_0084A2C0 v;
    u32 n = self->m170;
    self->m198 = (M40*)func_00539830(func_000D6BE0((n << 6) + 0x10), (void*)func_00449780, 0, 0x40, n);
    for (u32 i = 0; i < self->m170; i++) func_00108E40(self, D_008736E4->m20, 1.0f, 0.5f, D_008708A0);
    for (u32 i = 0; i < self->m170; i++) {
        v.x = D_00870740 * (f32)(func_00680488() % 100 - 50);
        v.y = 1.0f;
        v.z = D_00870740 * (f32)(func_00680488() % 100 - 50);
        func_000DB420(&v, func_001DA790(func_001FA1B0(q), v));
        func_000DB420(&v, func_0016F6D0(func_001F93C0(v), len));
        func_00215630(func_001090D0(self, i), 2);
        func_001090D0(self, i)->v3(D_00872FD0);
        func_002152F0(func_001090D0(self, i), &m);
        func_002153F0(func_001090D0(self, i), &v);
        func_001FA490(&self->m198[i], &m);
    }
}
