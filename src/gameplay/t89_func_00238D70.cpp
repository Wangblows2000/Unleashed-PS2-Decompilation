#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
    void func_001F92E0(const CVector& b);
};
struct Obj { char pad[8]; void* f8; };
extern CVector D_007C2DD0;
extern "C" void func_00229910(void*, CVector*, CVector*, CVector*);
extern "C" void func_00238F00(Obj*, CVector*);
extern "C" void func_00238F60(Obj*, CVector*);
extern "C" CVector func_0016F6D0(const CVector&, f32);
CVector func_00238D70(Obj* o, f32* w) {
    CVector a;
    CVector b;
    CVector c;
    func_00229910(o->f8, &c, &a, &b);
    func_00238F00(o, &a);
    func_00238F00(o, &b);
    func_00238F60(o, &c);
    CVector r(D_007C2DD0);
    r.func_001F92E0(func_0016F6D0(b, w[0]));
    r.func_001F92E0(func_0016F6D0(a, w[1]));
    return r;
}
