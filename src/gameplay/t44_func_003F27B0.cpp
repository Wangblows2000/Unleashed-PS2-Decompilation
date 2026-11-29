#include "common.h"
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct M { char b[0x40]; };
extern "C" void func_001FA2C0(M*, int);
extern "C" void func_001FA590(void*, M*, C_0084A2C0*);
extern "C" int func_003F27B0(void* s, f32 a) {
    M m;
    C_0084A2C0 v(0.0f, 0.0f, 1.0f);
    func_001FA2C0(&m, (int)(65536.0f / 360.0f * a));
    func_001FA590(s, &m, &v);
    return 0;
}
