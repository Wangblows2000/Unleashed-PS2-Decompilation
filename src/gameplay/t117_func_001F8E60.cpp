#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct Q { f32 x, y, z, w; };
extern "C" Q D_007C2DC0;
extern "C" double D_0086FF90;
extern "C" CVector func_001DA7A0(const void*, const void*);
extern "C" CVector func_001F93C0(const void*);
extern "C" f32 Vec3_Normalize(const void*);
extern "C" f32 func_001F96E0(const void*, const void*);
extern "C" f32 func_00516E00(f32);
extern "C" double func_00688688(f32);
extern "C" double func_0067A730(double);
extern "C" int func_005395E0(double, double);
extern "C" int func_00539590(double, double);
extern "C" CVector func_000DB420(void*, const CVector&);
inline f32 mx(f32 a, f32 b) { return (a < b) ? b : a; }
inline f32 mn(f32 a, f32 b) { return (a > b) ? b : a; }
inline void set(f32* o, f32 a, f32 b, f32 c, f32 d) { o[0] = a; o[1] = b; o[2] = c; o[3] = d; }
inline bool eq(const CVector& a, const CVector& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
extern "C" int func_001F8E60(f32* out, void* from, void* to, void* up) {
    CVector u = func_001F93C0(from);
    CVector v = func_001F93C0(to);
    if (eq(u, v)) {
        out[0] = D_007C2DC0.x;
        out[1] = D_007C2DC0.y;
        out[2] = D_007C2DC0.z;
        out[3] = D_007C2DC0.w;
        return 0;
    }
    CVector w = func_001DA7A0(&u, &v);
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
