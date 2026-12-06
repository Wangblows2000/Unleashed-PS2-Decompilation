#include "common.h"
class C_0084A2C0 { public: f32 x, y, z;
    bool operator==(const C_0084A2C0& o) const { return x == o.x && y == o.y && z == o.z; }
    virtual ~C_0084A2C0() {} };
struct Q { f32 x, y, z, w; Q(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" const Q D_007C2DC0;
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_001DA7A0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" f32 Vec3_Normalize(const C_0084A2C0*);
extern "C" f32 func_001F96E0(const C_0084A2C0*, const C_0084A2C0&);
extern "C" f32 func_00516E00(f32);
extern "C" double func_00688688(f32);
extern "C" double func_0067A730(double);
extern "C" f32 func_00689188(double);
static inline f32 F(f32 v) { return func_00689188(func_0067A730(func_00688688(v))); }
static inline bool chk(f32 s, f32 len) {
    bool r = false;
    if (F(s) > 0.0003f && F(len) < 0.0003f) r = true;
    return r;
}
extern "C" Q func_001F8BE0(const C_0084A2C0& a, const C_0084A2C0& b) {
    C_0084A2C0 na = func_001F93C0(a);
    C_0084A2C0 nb = func_001F93C0(b);
    if (na == nb) return D_007C2DC0;
    C_0084A2C0 c = func_001DA7A0(na, nb);
    f32 len = Vec3_Normalize(&c);
    f32 d = func_001F96E0(&na, nb);
    f32 t = (d < -1.0f) ? -1.0f : d;
    f32 u = (t > 1.0f) ? 1.0f : t;
    f32 h = 0.5f * u;
    f32 s = func_00516E00(0.5f - h);
    f32 cs = func_00516E00(0.5f + h);
    if (chk(s, len) == true) return D_007C2DC0;
    return Q(s * c.x, s * c.y, s * c.z, cs);
}
