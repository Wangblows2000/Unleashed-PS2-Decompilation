#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_0016F6E0(f32, int);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" CVector func_002790B0(f32 x, int u, int a, int b, int c) {
    f32 y = 1.0f - x;
    CVector t1 = func_0016F6E0(y * y, a);
    CVector t2 = func_0016F6E0(2.0f * x * y, c);
    CVector t3 = func_000ED300(t1, t2);
    CVector t4 = func_0016F6E0(x * x, b);
    return func_000ED300(t3, t4);
}
