#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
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
Q func_001F8BE0(const CVector& a, const CVector& b);
f32 func_001F93A0(const CVector* a);
void* func_000D6BE0(unsigned int n);
void* func_00539830(void* p, void* ctor, void* dtor, s32 sz, s32 n);
void func_00449780(void* p);
void func_00108E40(Self* s, s32 a, f32 b, f32 c, f32 d);
s32 func_00680488();
M40 func_001FA1B0(const Q& q);
CVector func_001DA790(const M40& m, const CVector& v);
CVector func_000DB420(CVector* a, const CVector& b);
CVector func_001F93C0(const CVector& a);
CVector func_0016F6D0(const CVector& a, f32 f);
UnkVirt_004494F0* func_001090D0(Self* s, u32 i);
void func_00215630(void* p, s32 a);
void func_002152F0(void* p, M40* m);
void func_002153F0(void* p, CVector* v);
void func_001FA490(M40* d, const void* s);
}
extern "C" void func_004494F0(Self* self, void* a1, const CVector& a) {
    M40 m;
    func_001FA410(&m);
    Q q = func_001F8BE0(CVector(0.0f, 1.0f, 0.0f), a);
    f32 len = func_001F93A0(&a);
    CVector v;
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
