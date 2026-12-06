#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Q { f32 x, y, z, w; };
extern "C" Q D_007C2DC0;
extern "C" double D_0086FF90;
extern "C" C_0084A2C0 func_001DA7A0(const void*, const void*);
extern "C" C_0084A2C0 func_001F93C0(const void*);
extern "C" f32 Vec3_Normalize(const void*);
extern "C" f32 func_001F96E0(const void*, const void*);
extern "C" f32 func_00516E00(f32);
extern "C" double func_00688688(f32);
extern "C" double func_0067A730(double);
extern "C" int func_005395E0(double, double);
extern "C" int func_00539590(double, double);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
inline f32 mx(f32 a, f32 b) { return (a < b) ? b : a; }
inline f32 mn(f32 a, f32 b) { return (a > b) ? b : a; }
inline void set(f32* o, f32 a, f32 b, f32 c, f32 d) { o[0] = a; o[1] = b; o[2] = c; o[3] = d; }
inline bool eq(const C_0084A2C0& a, const C_0084A2C0& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
extern "C" int func_001F8E60(f32* out, void* from, void* to, void* up) {
    C_0084A2C0 u = func_001F93C0(from);
    C_0084A2C0 v = func_001F93C0(to);
    if (eq(u, v)) {
        out[0] = D_007C2DC0.x;
        out[1] = D_007C2DC0.y;
        out[2] = D_007C2DC0.z;
        out[3] = D_007C2DC0.w;
        return 0;
    }
    C_0084A2C0 w = func_001DA7A0(&u, &v);
    f32 len = Vec3_Normalize(&w);
    f32 d = func_001F96E0(&u, &v);
    f32 h = 0.5f * mn(mx(d, -1.0f), 1.0f);
    f32 s = func_00516E00(0.5f - h);
    f32 co = func_00516E00(0.5f + h);
    if (func_005395E0(func_0067A730(func_00688688(s)), D_0086FF90) &&
        func_00539590(func_0067A730(func_00688688(len)), D_0086FF90)) {
        func_000DB420(&w, func_001F93C0(up));
    }
    set(out, s * w.x, s * w.y, s * w.z, co);
    return 0;
}
