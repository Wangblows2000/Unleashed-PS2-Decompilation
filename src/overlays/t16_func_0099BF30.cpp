#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0086BA78 {
public:
    f32 x, y, z;
    C_0086BA78(const C_0086BA78& o) { func_001F9760(this, &o); }
    virtual ~C_0086BA78() {}
};
struct V4 { f32 x, y, z, w; V4(const V4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
extern "C" V4 D_007C2DC0;
extern "C" const C_0086BA78 D_007C2DD0;
class T16K9BF30 {
public:
    V4 q;
    C_0086BA78 a, b, c, d;
    s32 z0, z1, z2, z3, z4, z5;
    T16K9BF30();
};
T16K9BF30::T16K9BF30() : q(D_007C2DC0), a(D_007C2DD0), b(D_007C2DD0), c(D_007C2DD0), d(D_007C2DD0) {
    z0 = 0; z1 = 0; z2 = 0; z3 = 0; z4 = 0; z5 = 0;
}
