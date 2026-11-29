#include "common.h"
struct V3 { f32 x, y, z; };
struct T { s32 a, b, c; V3 p, q, r; s32 d; V3 s;
    T() : a(0), b(0), c(0), d(0) { p.x = 0; p.y = 0; p.z = 0; q.x = 0; q.y = 0; q.z = 0; r.x = 0; r.y = 0; r.z = 0; s.x = 0; s.y = 1.0f; s.z = 0; } };
extern "C" void func_00517E30(void* v, void* p);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(V3* p) { func_00517E30(this, p); }
    virtual ~C_0084A2C0() {} };
struct R { s32 r0; s32 type; char pad[0x18]; C_0084A2C0 v; char rest[0x20]; };
struct M { f32 m[16]; M(const M&); };
struct S { char pad[0x5C]; T t; char pad9C[4]; char a0[0x10]; char b0[0x10]; char c0[0x10]; char d0[0x10]; };
extern "C" s32 func_00164070();
extern "C" R func_00266320(s32 v);
extern "C" s32 func_000F01E0(s32 g, s32 k);
extern "C" M func_005182E0(s32 v);
extern "C" C_0084A2C0 func_001FA590(M& m, C_0084A2C0& v);
extern "C" C_0084A2C0 func_001FA620(M& m, C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" void func_000D7590(C_0084A2C0* v, s32* a, s32* b);
extern "C" C_0084A2C0 func_0025BDC0(void* a, void* b);
extern "C" C_0084A2C0 func_00323D80(S* s, s32 n);
extern s32 D_00872CE8;
extern "C" void func_00323320(S* self) {
    s32 ia, ib;
    R r = func_00266320(func_00164070());
    s32 k = 0;
    if (r.type == 9) { self->t = *(T*)&r.pad[8]; k = r.r0; } else { self->t = T(); }
    M m = func_005182E0(func_000F01E0(D_00872CE8, k));
    {
        C_0084A2C0 v1(&self->t.p);
        func_000DB420(&v1, func_001FA590(m, v1));
        self->t.p.x = v1.x; self->t.p.y = v1.y; self->t.p.z = v1.z;
        C_0084A2C0 v2(&self->t.q);
        func_000DB420(&v2, func_001FA590(m, v2));
        self->t.q.x = v2.x; self->t.q.y = v2.y; self->t.q.z = v2.z;
        C_0084A2C0 v3(0.0f, 0.0f, 1.0f);
        func_000DB420(&v3, func_001FA620(m, v3));
        func_000D7590(&v3, &ia, &ib);
        self->t.r.x += 0.0054931640625f * (f32)ia;
        self->t.r.y += 0.0054931640625f * (f32)ib;
    }
    func_0025BDC0(self->a0, &self->t.p);
    func_0025BDC0(self->b0, &self->t.q);
    func_000DB420(self->c0, func_00323D80(self, self->t.b));
    func_000DB420(self->d0, func_00323D80(self, self->t.c));
}
