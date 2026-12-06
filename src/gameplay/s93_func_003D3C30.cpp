#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" f32 D_00870474;
extern "C" C_0084A2C0 func_000ED2F0(void*, void*);
extern "C" f32 func_00516E00(f32);
extern "C" void Vec3_Normalize(void*);
extern "C" C_0084A2C0 func_0016F6D0(C_0084A2C0*, f32);
extern "C" void func_001F92E0(void*, void*);
extern "C" void func_003D3C30(void* unused, char* base) {
  for (int i = 0; i < 15; i++) {
    char* b = base + (i + 1) * 16;
    C_0084A2C0 d = func_000ED2F0(base + i * 16, b);
    f32 a = d.y; f32 b2 = d.x; f32 c = d.z;
    f32 len = func_00516E00(b2 * b2 + a * a + c * c);
    f32 e;
    if (len > D_00870474) e = len - D_00870474;
    else e = 0.0f;
    Vec3_Normalize(&d);
    C_0084A2C0 r = func_0016F6D0(&d, e);
    func_001F92E0(b, &r);
  }
}
