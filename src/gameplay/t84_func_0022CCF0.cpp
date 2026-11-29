#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0();
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001F94C0(C_0084A2C0* v);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
class UnkVirt_0022CCF0 {
public:
    virtual void v0(); virtual void v1(); virtual void* v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(void* k, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* c);
};
struct R { u8 b[0x10]; R(const R&); };
extern "C" C_0084A2C0 func_001F9310(C_0084A2C0* a, C_0084A2C0* b);
extern "C" f32 func_001F9300(C_0084A2C0* a, const void* b);
extern "C" R func_0022CE10(UnkVirt_0022CCF0* o, void* p, s32 n);
extern "C" R func_0022CCF0(UnkVirt_0022CCF0* o, void* p, const void* v, s32 n) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    o->v12(o->v2(), &a, &b, &c);
    C_0084A2C0 d = func_001F9310(&b, &c);
    if (func_001F9300(&d, v) < 0.0f) n = -n;
    return func_0022CE10(o, p, n);
}
