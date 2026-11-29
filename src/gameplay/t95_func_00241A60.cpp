#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
class UnkVirt_00241A60 {
public:
    virtual u32 v0(); virtual u32 v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual void v12(u32 n, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* c);
};
struct X { char pad[0x61]; u8 b61; };
extern "C" C_0084A2C0 D_007C2DD0;
extern "C" void* func_00168CE0(X* x);
extern "C" s32 func_001D8930(void* p);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F9300(const C_0084A2C0* a, const C_0084A2C0* b);
extern "C" C_0084A2C0 func_00241A60(X* x, UnkVirt_00241A60* o, const C_0084A2C0* v) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    o->v12(o->v1() >> 1, &c, &a, &b);
    if (func_001D8930(func_00168CE0(x)) && x->b61) {
        func_000DB420(a, func_0016FF70(a));
    }
    C_0084A2C0 r(D_007C2DD0);
    r.x = func_001F9300(&b, v);
    r.y = func_001F9300(&a, v);
    return r;
}
