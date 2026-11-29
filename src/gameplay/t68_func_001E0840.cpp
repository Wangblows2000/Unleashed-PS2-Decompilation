#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" f32 D_00872F28;
extern "C" s32 func_00182E50(void* p);
extern "C" s32 func_00167510(void* p, s32* a, f32* b, s32 n);
extern "C" f32 func_00167660(s32 a);
extern "C" f32 func_0067AFC8(f32 x);
extern "C" C_0084A2C0 func_001835B0(void* p);
extern "C" f32 func_001F9300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" s32 func_001E0840(char* self) {
    if (!func_00182E50(self)) return 1;
    s32 a;
    f32 b;
    f32 deg;
    if (func_00167510(*(void**)(self + 0x114), &a, &b, 0x9E)) deg = b * func_00167660(a);
    else deg = D_00872F28;
    f32 c = func_0067AFC8(0.017453289f * deg);
    bool r = func_001F9300(func_001835B0(self), C_0084A2C0(0.0f, 1.0f, 0.0f)) < c;
    if (r) return 1;
    return 0;
}
