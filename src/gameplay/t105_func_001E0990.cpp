#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* p);
extern "C" void func_001F9760(C_0084A2C0* p, const C_0084A2C0* o);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" char D_0087F7B0[];
extern "C" s32 func_0010DDD0(void* p);
extern "C" s32 func_0010D330(void* p);
extern "C" s32 func_001E6A50(void* o);
extern "C" s32 func_00184920(void* o);
extern "C" void* func_00182E40(void* o);
extern "C" C_0084A2C0 func_001F9C80(void* p);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void Vec3_Normalize(C_0084A2C0* v);
extern "C" void func_0016E880(void* o, C_0084A2C0* v);
extern "C" f32 func_001F93B0(C_0084A2C0* v);
extern "C" C_0084A2C0 func_0016E680(void* o);
static inline bool ok(void* o) {
    if (!func_0010DDD0(D_0087F7B0)) return false;
    if (func_001E6A50(o) || func_00184920(o) || func_0010D330(D_0087F7B0)) return false;
    return true;
}
extern "C" C_0084A2C0 func_001E0990(void* o) {
    C_0084A2C0 v;
    if (ok(o)) {
        C_0084A2C0 a;
        func_000DB420(a, func_0016FF70(func_001F9C80(func_00182E40(o))));
        func_000DB420(v, C_0084A2C0(a.x, 0.0f, a.z));
        Vec3_Normalize(&v);
    } else {
        func_0016E880(o, &v);
        if (func_001F93B0(&v) < 0.01f) {
            func_000DB420(v, func_0016E680(o));
        } else {
            Vec3_Normalize(&v);
        }
    }
    return v;
}
