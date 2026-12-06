#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector();
    virtual ~CVector() {}
};
extern "C" void func_001F94C0(CVector* v);
inline CVector::CVector() { func_001F94C0(this); }
class UnkVirt_0022CCF0 {
public:
    virtual void v0(); virtual void v1(); virtual void* v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(void* k, CVector* a, CVector* b, CVector* c);
};
struct R { u8 b[0x10]; R(const R&); };
extern "C" CVector func_001F9310(CVector* a, CVector* b);
extern "C" f32 func_001F9300(CVector* a, const void* b);
extern "C" R func_0022CE10(UnkVirt_0022CCF0* o, void* p, s32 n);
extern "C" R func_0022CCF0(UnkVirt_0022CCF0* o, void* p, const void* v, s32 n) {
    CVector a;
    CVector b;
    CVector c;
    o->v12(o->v2(), &a, &b, &c);
    CVector d = func_001F9310(&b, &c);
    if (func_001F9300(&d, v) < 0.0f) n = -n;
    return func_0022CE10(o, p, n);
}
