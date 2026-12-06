#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& s) { func_001F9760(this, &s); }
    virtual ~CVector() {}
};
extern "C" void* func_00170A40(void* a);
extern "C" s32 func_00182E50(void* p);
extern "C" CVector func_0016E610(void* p);
extern "C" f32 func_001F9300(const CVector* a, const CVector* b);
extern "C" CVector func_0016F6E0(const CVector& v, f32 s);
extern "C" void func_001F92F0(CVector* a, const CVector& b);
extern "C" CVector func_001F6B60(void* a, const CVector& v) {
    void* p = func_00170A40(a);
    if (func_00182E50(p)) {
        CVector n = func_0016E610(p);
        CVector r(v);
        const CVector& d = func_0016F6E0(n, func_001F9300(&r, &n));
        func_001F92F0(&r, d);
        return r;
    }
    return v;
}
