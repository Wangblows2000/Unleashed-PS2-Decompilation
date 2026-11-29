#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} C_0084A2C0(const void* s) { func_001F9760(this, s); } virtual ~C_0084A2C0() {} };
extern "C" char* D_00872F48;
extern "C" f32 sqrtf(f32);
extern "C" C_0084A2C0 func_000ED2F0(C_0084A2C0*, C_0084A2C0*);
extern "C" C_0084A2C0 func_001F93C0(C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6D0(C_0084A2C0*, f32);
extern "C" C_0084A2C0 func_000DB420(void*, C_0084A2C0*);
extern "C" int func_00435F70(void*, char* s) {
    C_0084A2C0 a(D_00872F48 + 0xF0);
    C_0084A2C0 b(D_00872F48 + 0x100);
    C_0084A2C0 c = func_000ED2F0(&a, &b);
    f32 dz = a.z - b.z;
    f32 t = sqrtf(dz * dz);
    f32 r = 0.0f;
    if (t > 0.0f) {
        f32 v = (1.0f < t) ? 1.0f : t;
        f32 w = (0.0f > v) ? 0.0f : v;
        r = 30.0f * w;
    }
    C_0084A2C0 d = func_001F93C0(&c);
    C_0084A2C0 e = func_0016F6D0(&d, r);
    func_000DB420(*(void**)(s + 0x10), &e);
    return 1;
}
