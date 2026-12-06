#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct M_0027DD00;
extern "C" void func_001FA490(M_0027DD00*, const M_0027DD00*);
struct M_0027DD00 { f32 m[16]; M_0027DD00(const M_0027DD00& o) { func_001FA490(this, &o); } };
extern "C" const M_0027DD00 D_007C2DE0;
extern "C" void func_001F9F50(M_0027DD00*, int);
extern "C" void func_001F9EC0(M_0027DD00*, int);
extern "C" CVector func_001FA620(const M_0027DD00*, const CVector*);
extern "C" CVector func_000DB420(CVector*, const CVector*);
extern "C" CVector func_000ED2F0(void*, const CVector*);
static inline void asg_0027DD00(CVector* d, const CVector& s) { func_000DB420(d, &s); }
extern "C" CVector func_0027DD00(void* o, f32 x, f32 y, f32 z) {
    M_0027DD00 m(D_007C2DE0);
    func_001F9F50(&m, (int)(182.04444885253906f * y));
    func_001F9EC0(&m, (int)(182.04444885253906f * x));
    CVector t(0.0f, 0.0f, z);
    asg_0027DD00(&t, func_001FA620(&m, &t));
    CVector r = func_000ED2F0(o, &t);
    return r;
}
