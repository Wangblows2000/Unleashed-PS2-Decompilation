#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct S { char pad[0x5C]; f32 f5C; };
extern "C" void* func_00164070(S*);
extern "C" V func_0016E060(void*);
extern "C" f32 func_001F93A0(const V*);
extern "C" void func_001F94C0(V*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" f32 func_001F93B0(const V*);
extern "C" V func_0016E680(void*);
extern "C" V func_000DB420(const V&, const V&);
extern "C" void Vec3_Normalize(V*);
extern "C" V func_00182EA0(void*, const V&);
extern "C" f32 func_001646F0(S*);
extern "C" V func_0016F6D0(f32, const V&);
extern "C" void func_0016E840(void*, const V&);
extern "C" void func_002429F0(S* s) {
    V a = func_0016E060(func_00164070(s));
    V v(-a.x, 0.0f, a.y);
    if (func_001F93A0(&v) <= s->f5C) func_001F94C0(&v);
    void* p = func_00164070(s);
    if (func_001856C0(p, 0x14)) {
        if (func_001F93B0(&v) < 0.01f) {
            func_000DB420(v, func_0016E680(p));
        } else {
            Vec3_Normalize(&v);
            func_000DB420(v, func_00182EA0(p, v));
        }
    } else {
        func_000DB420(v, func_00182EA0(p, v));
    }
    func_0016E840(p, func_0016F6D0(func_001646F0(s), v));
}
