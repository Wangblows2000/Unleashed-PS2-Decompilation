#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Q { f32 x, y, z, w; };
extern "C" u8 D_00898630[];
extern "C" f32 D_007C3380[];
extern "C" C_0084A2C0 func_000ED2F0(void* g);
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" Q func_001F8B20(const C_0084A2C0& axis, f32 ang);
extern "C" void func_004C9760(void* self, Q* out) {
    C_0084A2C0 d = func_000ED2F0(D_00898630);
    f32 a = func_0067B4B8(d.x, d.z);
    *out = func_001F8B20(C_0084A2C0(0.0f, 1.0f, 0.0f), a + D_007C3380[0] / 2.0f);
}
