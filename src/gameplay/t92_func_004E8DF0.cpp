#include "common.h"
extern "C" f32 sqrtf(f32);
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void Vec3_Normalize(void* v);
extern "C" f32 func_0067B488(f32);
extern "C" f32 func_0067B4A0(f32);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const void* s) { func_001F9760(this, s); }
    virtual ~C_0084A2C0() {}
};
extern "C" s32 func_004E8DF0(f32* out, char* base, s32 idx) {
    f32 yaw = 0.0f;
    f32 pitch = yaw;
    C_0084A2C0 v(base + idx * 0x70 + 0x50);
    Vec3_Normalize(&v);
    f32 lxz = sqrtf(v.x * v.x + v.z * v.z);
    f32 len = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    if (0.0f < lxz) yaw = func_0067B488(v.z / lxz);
    if (0.0f < len) pitch = func_0067B4A0(v.y / len);
    yaw = (0.0f <= v.x) ? yaw : -1.0f * yaw;
    out[0] = yaw;
    out[1] = -1.0f * pitch;
    return 0;
}
