#include "common.h"
class CVector {
public:
    f32 x, y, z;
    virtual ~CVector() {}
};
extern "C" CVector func_0016F6E0(f32 s, const CVector& v);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_002358D0(f32 t, const CVector& p0, const CVector& p1, const CVector& p2, const CVector& p3) {
    f32 u = 1.0f - t;
    return func_000ED300(func_000ED300(func_000ED300(func_0016F6E0(u * u * u, p0), func_0016F6E0(3.0f * t * u * u, p1)),
                                       func_0016F6E0(3.0f * t * t * u, p2)),
                         func_0016F6E0(t * t * t, p3));
}
