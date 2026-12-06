#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" void* func_00168CE0(void* p);
extern "C" s32 func_00182E50(void* p);
extern "C" CVector func_0016E610(void* p);
extern "C" f32 func_001F9300(const CVector& a, const CVector& b);
extern "C" CVector func_0016F6E0(const CVector& v, f32 f);
extern "C" void func_001F92F0(CVector& a, const CVector& b);
extern "C" CVector func_00483BA0(void* x, const CVector& v) {
    void* p = func_00168CE0(x);
    if (func_00182E50(p)) {
        CVector a = func_0016E610(p);
        CVector b(v);
        f32 d = func_001F9300(b, a);
        CVector c = func_0016F6E0(a, d);
        func_001F92F0(b, c);
        return b;
    }
    return v;
}
