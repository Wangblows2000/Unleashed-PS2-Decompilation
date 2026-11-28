#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" f32 D_00870188;
extern "C" C_0084A2C0 func_001F93C0(int);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED300(void*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_00189370(int x, void* y, int z) {
    C_0084A2C0 a = func_001F93C0(z);
    C_0084A2C0 b = func_0016F6D0(a, D_00870188);
    return func_000ED300(y, b);
}
