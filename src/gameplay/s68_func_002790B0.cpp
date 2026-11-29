#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016F6E0(f32, int);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_002790B0(f32 x, int u, int a, int b, int c) {
    f32 y = 1.0f - x;
    C_0084A2C0 t1 = func_0016F6E0(y * y, a);
    C_0084A2C0 t2 = func_0016F6E0(2.0f * x * y, c);
    C_0084A2C0 t3 = func_000ED300(t1, t2);
    C_0084A2C0 t4 = func_0016F6E0(x * x, b);
    return func_000ED300(t3, t4);
}
