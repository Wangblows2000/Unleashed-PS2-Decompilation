#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" void* func_00164070(void*);
extern "C" CVector func_0016E060(void*);
extern "C" CVector func_00182EA0(void*, const CVector&);
extern "C" CVector func_000DB420(const CVector&, const CVector&);
extern "C" f32 func_001646F0(void*);
extern "C" CVector func_0016F6D0(f32, const CVector&);
extern "C" void func_0016E840(void*, const CVector&);
extern "C" void func_003220B0(void* s) {
    CVector a = func_0016E060(func_00164070(s));
    CVector b(-a.x, 0.0f, a.y);
    void* h = func_00164070(s);
    func_000DB420(b, func_00182EA0(h, b));
    func_0016E840(h, func_0016F6D0(func_001646F0(s), b));
}
