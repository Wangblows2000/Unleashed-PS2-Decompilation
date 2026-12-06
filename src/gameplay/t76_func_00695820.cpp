#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" void* func_00164070(void* s);
extern "C" CVector func_0016DE60(void* p);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" f32 func_001F93A0(const CVector& v);
extern "C" CVector func_0016F6F0(const CVector& v, f32 f);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" f32 func_00164080(void* s);
extern "C" void func_00695820(char* s) {
    CVector a = func_0016DE60(func_00164070(s));
    CVector b(*(CVector*)(s + 0x70));
    f32 k = func_001F93A0(func_000ED2F0(b, a));
    k /= 42.0f;
    func_000DB420(s + 0xD0, func_0016F6F0(func_000ED2F0(b, a), k));
    *(f32*)(s + 0xA0) = k;
    *(f32*)(s + 0xA4) = func_00164080(s);
}
