#include "common.h"
struct Q4 { f32 x, y, z, w; Q4() {} Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} Q4& operator=(const Q4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
class CVector;
extern "C" void func_001F94C0(CVector* v);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
extern "C" char* func_00164070();
extern "C" CVector func_001FA590(const void* m, const CVector& v);
extern "C" CVector func_000DB420(CVector& a, const CVector& b);
extern "C" CVector func_000ED2F0(const void* a, const void* b);
extern "C" void Vec3_Normalize(CVector* v);
extern "C" Q4 func_001F8BE0(const CVector& a, const CVector* b);
extern "C" void func_001F9E80(void* m, Q4* q);
extern "C" void EnmDarkGaiaFlyingHand_CStateFalling_vfunc06() {
    char* s = func_00164070();
    CVector v(0.0f, 0.0f, *(f32*)(s + 0x9FC));
    func_000DB420(v, func_001FA590(s + 0xAB0, v));
    func_000DB420(*(CVector*)(s + 0xAA0), func_000ED2F0(&v, s + 0x520));
    Vec3_Normalize((CVector*)(s + 0xAA0));
    CVector w;
    CVector b(0.0f, 1.0f, 0.0f);
    CVector u;
    func_000DB420(w, func_000ED2F0(s + 0x520, &v));
    Q4 q;
    q = func_001F8BE0(b, &w);
    func_001F9E80(s + 0xAF0, &q);
}
/* EnmDarkGaiaFlyingHand_CStateFalling_vfunc06 was func_004A68D0 (address 0x004A68D0); evidence: analysis/naming/names.csv */
