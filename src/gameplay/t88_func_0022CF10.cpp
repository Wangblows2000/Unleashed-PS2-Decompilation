#include "common.h"
extern "C" void func_001F94C0(void* a);
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
class UnkVirt_0022CF10 {
public:
    virtual void v0(); virtual s32 v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual void v12(s32 i, CVector* a, CVector* b, CVector* c);
};
extern "C" CVector func_001F9310(const CVector& a, const CVector& b);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" f32 func_001F9300(const CVector& a, const CVector& b);
extern "C" s32 func_0022CF10(UnkVirt_0022CF10* o, const CVector& t) {
    s32 n = o->v1();
    for (s32 i = 0; i < n; i++) {
        CVector a, b, c;
        o->v12(i, &a, &b, &c);
        CVector d = func_001F9310(b, c);
        f32 x = func_001F9300(d, func_000ED2F0(t, a));
        x *= -1.0f;
        if (x > 0.0f) { n = i; break; }
    }
    return n;
}
