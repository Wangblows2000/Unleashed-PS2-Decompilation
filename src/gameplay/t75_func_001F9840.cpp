#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_000ED2F0(void* b, void* a);
extern "C" f32 func_001F93A0(CVector* v);
extern "C" CVector func_000DB420(void* a, void* b);
extern "C" CVector func_0016F6F0(const CVector& v, f32 s);
extern "C" CVector func_0016F6D0(const CVector& v, f32 s);
extern "C" void func_001F92E0(void* a, const CVector& v);
extern "C" void func_001F9840(void* a, void* b, f32 r, f32 s) {
    CVector d = func_000ED2F0(b, a);
    f32 len = func_001F93A0(&d);
    if (r * s > len) {
        func_000DB420(a, b);
        return;
    }
    CVector n = func_0016F6F0(d, len);
    CVector m = func_0016F6D0(n, r);
    func_001F92E0(a, func_0016F6D0(m, s));
}
