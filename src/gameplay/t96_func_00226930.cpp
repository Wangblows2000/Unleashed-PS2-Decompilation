#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct P { u32 n; f32 inv; s32 x; };
struct O { char* f0; s32 f4; };
extern "C" V func_001DA790(void*, void*);
extern "C" void func_00226670(void**, O*, u32, u32, V*, f32*, void*, P*, void*, V*, V*);
extern "C" void func_002260A0(void*, void*, V*, f32*, void*, V*, f32);
extern "C" f32 func_00226930(void* self, s32 unused, O* o, void* m, s32 x, void* w) {
    f32 r;
    void* me;
    P p;
    V v = func_001DA790(m, o->f0 + 0x10);
    r = 0.0f;
    p.n = o->f4 - 1;
    p.inv = 1.0f / (f32)p.n;
    p.x = x;
    me = self;
    V a(1.0f, 0.0f, 0.0f);
    V b(0.0f, 1.0f, 0.0f);
    for (u32 i = 0; i < p.n; i++) func_00226670(&me, o, i, i + 1, &v, &r, m, &p, w, &a, &b);
    func_002260A0(me, (char*)me - 0x2C, &v, &r, w, &a, 1.0f);
    return r;
}
