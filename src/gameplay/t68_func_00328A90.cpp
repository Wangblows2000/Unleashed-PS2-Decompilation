#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" f32 func_001F93A0(void* v);
extern "C" f32 func_0067B488(f32 a);
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" const f32 D_007C3380;
struct V3 { f32 x, y, z; };
extern "C" CVector func_00328A90(V3* v) {
    f32 len = func_001F93A0(v);
    if (0.001f < len) {
        f32 a = func_0067B488(v->y / len);
        f32 b = func_0067B4B8(v->x, v->z);
        return CVector(len, b, a - 0.5f * D_007C3380);
    }
    return CVector(0.0f, 0.0f, 0.0f);
}
