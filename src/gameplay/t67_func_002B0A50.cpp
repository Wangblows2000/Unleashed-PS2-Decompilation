#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" f32 func_001F93A0(const CVector&);
extern "C" f32 func_0067B488(f32);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" const f32 D_007C3380[];
extern "C" CVector func_002B0A50(const CVector& v) {
    f32 r = func_001F93A0(v);
    if (0.001f < r) {
        f32 a = func_0067B488(v.y / r);
        f32 b = func_0067B4B8(v.x, v.z);
        return CVector(r, b, a - D_007C3380[0] * 0.5f);
    }
    return CVector(0.0f, 0.0f, 0.0f);
}
