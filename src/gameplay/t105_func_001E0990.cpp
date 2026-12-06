#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* p);
extern "C" void func_001F9760(CVector* p, const CVector* o);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" char D_0087F7B0[];
extern "C" s32 func_0010DDD0(void* p);
extern "C" s32 func_0010D330(void* p);
extern "C" s32 func_001E6A50(void* o);
extern "C" s32 func_00184920(void* o);
extern "C" void* func_00182E40(void* o);
extern "C" CVector func_001F9C80(void* p);
extern "C" CVector func_0016FF70(const CVector& v);
extern "C" CVector func_000DB420(CVector& a, const CVector& b);
extern "C" void Vec3_Normalize(CVector* v);
extern "C" void func_0016E880(void* o, CVector* v);
extern "C" f32 func_001F93B0(CVector* v);
extern "C" CVector func_0016E680(void* o);
static inline bool ok(void* o) {
    if (!func_0010DDD0(D_0087F7B0)) return false;
    if (func_001E6A50(o) || func_00184920(o) || func_0010D330(D_0087F7B0)) return false;
    return true;
}
extern "C" CVector func_001E0990(void* o) {
    CVector v;
    if (ok(o)) {
        CVector a;
        func_000DB420(a, func_0016FF70(func_001F9C80(func_00182E40(o))));
        func_000DB420(v, CVector(a.x, 0.0f, a.z));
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
