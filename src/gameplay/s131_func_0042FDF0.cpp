#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" int func_00164070(void*);
extern "C" CVector func_0016E060(int);
extern "C" f32 func_001F93A0(CVector*);
extern "C" int func_001DC4D0(int);
extern "C" CVector func_0042FF10(void*, CVector*);
extern "C" CVector func_000DB420(CVector*, CVector*);
extern "C" void func_001F94C0(CVector*);
extern "C" f32 func_001646F0(void*);
extern "C" CVector func_0016F6D0(CVector*, f32);
extern "C" void func_0016E840(int, CVector*);
extern "C" f32 D_00870190;
extern "C" void func_0042FDF0(void* self) {
    int s0 = func_00164070(self);
    CVector v = func_0016E060(func_00164070(self));
    CVector d(-v.x, 0.0f, v.y);
    f32 len = func_001F93A0(&d);
    if (func_001DC4D0(s0)) len = 1.0f;
    if (len > D_00870190) {
        CVector t = func_0042FF10(self, &d);
        CVector u = func_000DB420(&d, &t);
    } else {
        func_001F94C0(&d);
    }
    CVector w = func_0016F6D0(&d, func_001646F0(self));
    func_0016E840(s0, &w);
}
