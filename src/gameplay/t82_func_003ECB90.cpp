#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector() {}
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
extern "C" f32 func_001F96E0(const CVector*, const CVector*);
extern "C" CVector func_001F93C0(const CVector*);
extern "C" CVector func_0016F6E0(const CVector*, f32);
extern "C" void func_001F92F0(CVector*, const CVector*);
struct A_003ECB90 { s32 on; f32 x, z, r; };
extern "C" void func_003ECB90(A_003ECB90* a, CVector* p, CVector* v, s32 flag) {
    if (!a->on) return;
    CVector d(p->x - a->x, 0.0f, p->z - a->z);
    if (d.x * d.x + d.z * d.z < a->r * a->r) return;
    if (func_001F96E0(&d, v) < 0.0f) return;
    if (flag) return;
    CVector n = func_001F93C0(&d);
    CVector s = func_0016F6E0(&n, func_001F96E0(&n, v));
    func_001F92F0(v, &s);
}
