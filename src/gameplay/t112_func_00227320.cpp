#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct N227320 { char pad[0x10]; CVector v10; };
struct A227320 { N227320* p0; u32 n4; };
struct P227320 { u32 n; f32 inv; s32 d; };
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_0016F6D0(f32 f, const CVector& v);
extern "C" CVector func_001DA790(void* c, const CVector& v);
extern "C" u8 func_00226D00(A227320* a, A227320* b, void* c);
extern "C" void func_00226FC0(void** s, A227320* a, A227320* b, u32 i, u32 j, CVector* o, f32* r, void* c, P227320* p, void* e, CVector* x);
extern "C" void func_002260A0(void* s, void* t, CVector* o, f32* r, void* e, CVector* x, f32 f);
extern "C" f32 func_00227320(void* self, s32 unused, A227320* a, A227320* b, void* c, s32 d, void* e) {
    CVector o = func_001DA790(c, func_0016F6D0(0.5f, func_000ED300(a->p0->v10, b->p0->v10)));
    f32 res = 0.0f;
    P227320 p;
    p.n = a->n4 - 1;
    p.inv = 1.0f / (f32)p.n;
    p.d = d;
    u8 r = func_00226D00(a, b, c);
    void* me = self;
    CVector x(1.0f, 0.0f, 0.0f);
    for (u32 i = 0; i < p.n; i++) {
        if (r) func_00226FC0(&me, a, b, i, i + 1, &o, &res, c, &p, e, &x);
        else func_00226FC0(&me, b, a, i, i + 1, &o, &res, c, &p, e, &x);
    }
    func_002260A0(me, (char*)me - 0x2C, &o, &res, e, &x, 1.0f);
    return res;
}
