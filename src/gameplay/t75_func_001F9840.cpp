#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000ED2F0(void* b, void* a);
extern "C" f32 func_001F93A0(C_0084A2C0* v);
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0& v, f32 s);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 s);
extern "C" void func_001F92E0(void* a, const C_0084A2C0& v);
extern "C" void func_001F9840(void* a, void* b, f32 r, f32 s) {
    C_0084A2C0 d = func_000ED2F0(b, a);
    f32 len = func_001F93A0(&d);
    if (r * s > len) {
        func_000DB420(a, b);
        return;
    }
    C_0084A2C0 n = func_0016F6F0(d, len);
    C_0084A2C0 m = func_0016F6D0(n, r);
    func_001F92E0(a, func_0016F6D0(m, s));
}
