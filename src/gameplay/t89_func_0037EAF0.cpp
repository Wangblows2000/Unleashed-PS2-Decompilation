#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct H { s32 v; };
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" s32 func_001ECFA0(s32);
extern "C" void func_00201E80(H*, s32);
extern "C" s32 func_00201E90(H*, CVector*, CVector*, CVector*, CVector*, s32);
extern "C" CVector func_000DB420(void*, CVector*);
extern s32 D_00872F48;
extern s32 D_00872FAC;
struct Obj { char pad[0xAE0]; char fAE0[0x10]; };
extern "C" s32 func_0037EAF0(Obj* o, const CVector* in) {
    H h;
    CVector a;
    CVector b;
    CVector c(*in);
    c.y += 0.5f;
    CVector d = func_000ED300(c, CVector(0.0f, -5.0f, 0.0f));
    func_00201E80(&h, func_001ECFA0(D_00872F48));
    if (func_00201E90(&h, &a, &b, &c, &d, D_00872FAC)) {
        func_000DB420(o->fAE0, &a);
    } else {
        return 0;
    }
    return 1;
}
