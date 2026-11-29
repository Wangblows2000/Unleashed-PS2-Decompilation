#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" void* func_00164070(void*);
extern "C" C_0084A2C0 func_0016E060(void*);
extern "C" C_0084A2C0 func_00182EA0(void*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" f32 func_001646F0(void*);
extern "C" C_0084A2C0 func_0016F6D0(f32, const C_0084A2C0&);
extern "C" void func_0016E840(void*, const C_0084A2C0&);
extern "C" void func_003220B0(void* s) {
    C_0084A2C0 a = func_0016E060(func_00164070(s));
    C_0084A2C0 b(-a.x, 0.0f, a.y);
    void* h = func_00164070(s);
    func_000DB420(b, func_00182EA0(h, b));
    func_0016E840(h, func_0016F6D0(func_001646F0(s), b));
}
