#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000ED2F0(void* y, void* x);
extern "C" f32 func_001F93A0(C_0084A2C0* p);
extern "C" int func_003D5600(void* x, void* y, f32 v) {
    C_0084A2C0 t = func_000ED2F0(y, x);
    if (func_001F93A0(&t) > v) return 0; return 1;
}
