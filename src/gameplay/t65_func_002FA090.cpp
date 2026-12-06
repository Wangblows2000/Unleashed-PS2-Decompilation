#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o);
    virtual ~CVector() {}
};
extern "C" void func_001F9760(CVector* d, const CVector* s);
inline CVector::CVector(const CVector& o) { func_001F9760(this, &o); }
extern "C" f32 func_00518920(void* p);
extern "C" f32 func_005189C0(void* p);
extern "C" void func_001F94D0(void* v, f32 s);
extern "C" void func_001F92E0(void* v, void* a);
extern "C" CVector func_002FA090(void* in, void* p, f32 s) {
    f32 a = func_00518920(p);
    f32 b = func_005189C0(p);
    CVector v(b, 0.0f, a);
    func_001F94D0(&v, s);
    func_001F92E0(&v, in);
    return v;
}
