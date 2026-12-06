#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* v);
extern "C" void func_001F9760(CVector* d, const CVector* s);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
class UnkVirt_00241A60 {
public:
    virtual u32 v0(); virtual u32 v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual void v12(u32 n, CVector* a, CVector* b, CVector* c);
};
struct X { char pad[0x61]; u8 b61; };
extern "C" CVector D_007C2DD0;
extern "C" void* func_00168CE0(X* x);
extern "C" s32 func_001D8930(void* p);
extern "C" CVector func_0016FF70(const CVector& v);
extern "C" CVector func_000DB420(CVector& a, const CVector& b);
extern "C" f32 func_001F9300(const CVector* a, const CVector* b);
extern "C" CVector func_00241A60(X* x, UnkVirt_00241A60* o, const CVector* v) {
    CVector a;
    CVector b;
    CVector c;
    o->v12(o->v1() >> 1, &c, &a, &b);
    if (func_001D8930(func_00168CE0(x)) && x->b61) {
        func_000DB420(a, func_0016FF70(a));
    }
    CVector r(D_007C2DD0);
    r.x = func_001F9300(&b, v);
    r.y = func_001F9300(&a, v);
    return r;
}
