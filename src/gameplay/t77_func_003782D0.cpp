#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" CVector func_001F93C0(const CVector&);
extern "C" void Vec3_Normalize(CVector*);
extern "C" CVector func_001F9310(const CVector&, const CVector&);
extern "C" CVector func_000DB420(CVector*, const CVector&);
extern "C" CVector func_003782D0(void* self, const CVector& p, const CVector& q) {
    CVector a = func_001F93C0(p);
    CVector b = func_001F93C0(q);
    b.y = 0.0f;
    a.y = 0.0f;
    Vec3_Normalize(&a);
    Vec3_Normalize(&b);
    CVector c = func_001F93C0(func_001F9310(a, b));
    func_000DB420(&c, func_001F93C0(func_001F9310(c, a)));
    return c;
}
