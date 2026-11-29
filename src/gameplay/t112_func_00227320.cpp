#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct N227320 { char pad[0x10]; C_0084A2C0 v10; };
struct A227320 { N227320* p0; u32 n4; };
struct P227320 { u32 n; f32 inv; s32 d; };
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_0016F6D0(f32 f, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_001DA790(void* c, const C_0084A2C0& v);
extern "C" u8 func_00226D00(A227320* a, A227320* b, void* c);
extern "C" void func_00226FC0(void** s, A227320* a, A227320* b, u32 i, u32 j, C_0084A2C0* o, f32* r, void* c, P227320* p, void* e, C_0084A2C0* x);
extern "C" void func_002260A0(void* s, void* t, C_0084A2C0* o, f32* r, void* e, C_0084A2C0* x, f32 f);
extern "C" f32 func_00227320(void* self, s32 unused, A227320* a, A227320* b, void* c, s32 d, void* e) {
    C_0084A2C0 o = func_001DA790(c, func_0016F6D0(0.5f, func_000ED300(a->p0->v10, b->p0->v10)));
    f32 res = 0.0f;
    P227320 p;
    p.n = a->n4 - 1;
    p.inv = 1.0f / (f32)p.n;
    p.d = d;
    u8 r = func_00226D00(a, b, c);
    void* me = self;
    C_0084A2C0 x(1.0f, 0.0f, 0.0f);
    for (u32 i = 0; i < p.n; i++) {
        if (r) func_00226FC0(&me, a, b, i, i + 1, &o, &res, c, &p, e, &x);
        else func_00226FC0(&me, b, a, i, i + 1, &o, &res, c, &p, e, &x);
    }
    func_002260A0(me, (char*)me - 0x2C, &o, &res, e, &x, 1.0f);
    return res;
}
