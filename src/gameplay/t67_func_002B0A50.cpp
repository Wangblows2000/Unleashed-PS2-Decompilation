#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" f32 func_001F93A0(const C_0084A2C0&);
extern "C" f32 func_0067B488(f32);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" const f32 D_007C3380[];
extern "C" C_0084A2C0 func_002B0A50(const C_0084A2C0& v) {
    f32 r = func_001F93A0(v);
    if (0.001f < r) {
        f32 a = func_0067B488(v.y / r);
        f32 b = func_0067B4B8(v.x, v.z);
        return C_0084A2C0(r, b, a - D_007C3380[0] * 0.5f);
    }
    return C_0084A2C0(0.0f, 0.0f, 0.0f);
}
