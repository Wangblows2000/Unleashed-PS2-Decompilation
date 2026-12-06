#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" CVector func_0016F6D0(f32, const CVector&);
extern "C" void func_001F92E0(CVector*, const CVector&);
extern "C" CVector func_002726C0(void* a, const CVector& p, const CVector& d, s32 flag) {
    CVector v(p);
    func_001F92E0(&v, func_0016F6D0(0.14999999105930328f, d));
    if (flag == 0) func_001F92E0(&v, CVector(0.0f, -1.5f, 0.0f));
    return v;
}
