#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" int func_00164070(void*);
extern "C" C_0084A2C0 func_0016E060(int);
extern "C" f32 func_001F93A0(C_0084A2C0*);
extern "C" int func_001DC4D0(int);
extern "C" C_0084A2C0 func_0042FF10(void*, C_0084A2C0*);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, C_0084A2C0*);
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" f32 func_001646F0(void*);
extern "C" C_0084A2C0 func_0016F6D0(C_0084A2C0*, f32);
extern "C" void func_0016E840(int, C_0084A2C0*);
extern "C" f32 D_00870190;
extern "C" void func_0042FDF0(void* self) {
    int s0 = func_00164070(self);
    C_0084A2C0 v = func_0016E060(func_00164070(self));
    C_0084A2C0 d(-v.x, 0.0f, v.y);
    f32 len = func_001F93A0(&d);
    if (func_001DC4D0(s0)) len = 1.0f;
    if (len > D_00870190) {
        C_0084A2C0 t = func_0042FF10(self, &d);
        C_0084A2C0 u = func_000DB420(&d, &t);
    } else {
        func_001F94C0(&d);
    }
    C_0084A2C0 w = func_0016F6D0(&d, func_001646F0(self));
    func_0016E840(s0, &w);
}
