#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector { public: f32 x, y, z; CVector() {} CVector(const void* s) { func_001F9760(this, s); } virtual ~CVector() {} };
extern "C" char* D_00872F48;
extern "C" f32 sqrtf(f32);
extern "C" CVector func_000ED2F0(CVector*, CVector*);
extern "C" CVector func_001F93C0(CVector*);
extern "C" CVector func_0016F6D0(CVector*, f32);
extern "C" CVector func_000DB420(void*, CVector*);
extern "C" int func_00435F70(void*, char* s) {
    CVector a(D_00872F48 + 0xF0);
    CVector b(D_00872F48 + 0x100);
    CVector c = func_000ED2F0(&a, &b);
    f32 dz = a.z - b.z;
    f32 t = sqrtf(dz * dz);
    f32 r = 0.0f;
    if (t > 0.0f) {
        f32 v = (1.0f < t) ? 1.0f : t;
        f32 w = (0.0f > v) ? 0.0f : v;
        r = 30.0f * w;
    }
    CVector d = func_001F93C0(&c);
    CVector e = func_0016F6D0(&d, r);
    func_000DB420(*(void**)(s + 0x10), &e);
    return 1;
}
