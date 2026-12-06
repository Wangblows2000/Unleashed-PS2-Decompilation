#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct S {
    char pad[0x60]; CVector v60; char pad2[0x110 - 0x70]; f32 f110;
    bool near(const CVector& p, f32 r);
};
extern "C" f32 func_001F94F0(const CVector&, const CVector&);
inline bool S::near(const CVector& p, f32 r) {
    CVector b(v60);
    f32 d = func_001F94F0(b, p);
    if (r == 0.0f) r = f110;
    return d <= r;
}
extern "C" s32 func_002AEC70(S*, CVector*, f32);
extern "C" s32 func_002AED80(S* s, const CVector& v, f32 r, f32 k) {
    CVector a(v);
    a.y = s->v60.y;
    if (s->near(a, r)) {
        if (func_002AEC70(s, &a, k)) return 1;
    }
    return 0;
}
