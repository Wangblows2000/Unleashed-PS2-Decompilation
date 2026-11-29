#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000ED2F0(int, int);
extern "C" C_0084A2C0 func_000ED300(int, C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(int, C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6E0(C_0084A2C0&, f32);
extern "C" f32 func_001F93A0(C_0084A2C0&);
extern "C" f32 func_001F96E0(C_0084A2C0&, C_0084A2C0&);
extern "C" void func_003D4EA0(int a, int b, int c, int d) {
    C_0084A2C0 v90 = func_000ED2F0(c, b);
    C_0084A2C0 v80 = func_000ED2F0(d, b);
    f32 f = 0.0f;
    if (func_001F93A0(v90) > f) {
        f = func_001F96E0(v90, v90);
        f = func_001F96E0(v90, v80) / f;
        if (f < 0.0f) f = 0.0f;
        else if (f > 1.0f) f = 1.0f;
    }
    C_0084A2C0 v70 = func_0016F6E0(v90, f);
    C_0084A2C0 v60 = func_000ED300(b, v70);
    func_000DB420(a, v60);
}
