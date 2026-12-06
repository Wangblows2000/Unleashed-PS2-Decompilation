#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000ED2F0(int, int);
extern "C" CVector func_000ED300(int, CVector&);
extern "C" CVector func_000DB420(int, CVector&);
extern "C" CVector func_0016F6E0(CVector&, f32);
extern "C" f32 func_001F93A0(CVector&);
extern "C" f32 func_001F96E0(CVector&, CVector&);
extern "C" void func_003D4EA0(int a, int b, int c, int d) {
    CVector v90 = func_000ED2F0(c, b);
    CVector v80 = func_000ED2F0(d, b);
    f32 f = 0.0f;
    if (func_001F93A0(v90) > f) {
        f = func_001F96E0(v90, v90);
        f = func_001F96E0(v90, v80) / f;
        if (f < 0.0f) f = 0.0f;
        else if (f > 1.0f) f = 1.0f;
    }
    CVector v70 = func_0016F6E0(v90, f);
    CVector v60 = func_000ED300(b, v70);
    func_000DB420(a, v60);
}
