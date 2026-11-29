#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() {}
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
extern "C" f32 func_001F96E0(const C_0084A2C0*, const C_0084A2C0*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0*, f32);
extern "C" void func_001F92F0(C_0084A2C0*, const C_0084A2C0*);
struct A_003ECB90 { s32 on; f32 x, z, r; };
extern "C" void func_003ECB90(A_003ECB90* a, C_0084A2C0* p, C_0084A2C0* v, s32 flag) {
    if (!a->on) return;
    C_0084A2C0 d(p->x - a->x, 0.0f, p->z - a->z);
    if (d.x * d.x + d.z * d.z < a->r * a->r) return;
    if (func_001F96E0(&d, v) < 0.0f) return;
    if (flag) return;
    C_0084A2C0 n = func_001F93C0(&d);
    C_0084A2C0 s = func_0016F6E0(&n, func_001F96E0(&n, v));
    func_001F92F0(v, &s);
}
