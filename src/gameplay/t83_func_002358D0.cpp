#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_0016F6E0(f32 s, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_002358D0(f32 t, const C_0084A2C0& p0, const C_0084A2C0& p1, const C_0084A2C0& p2, const C_0084A2C0& p3) {
    f32 u = 1.0f - t;
    return func_000ED300(func_000ED300(func_000ED300(func_0016F6E0(u * u * u, p0), func_0016F6E0(3.0f * t * u * u, p1)),
                                       func_0016F6E0(3.0f * t * t * u, p2)),
                         func_0016F6E0(t * t * t, p3));
}
