#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct S {
    char pad[0x60]; C_0084A2C0 v60; char pad2[0x110 - 0x70]; f32 f110;
    bool near(const C_0084A2C0& p, f32 r);
};
extern "C" f32 func_001F94F0(const C_0084A2C0&, const C_0084A2C0&);
inline bool S::near(const C_0084A2C0& p, f32 r) {
    C_0084A2C0 b(v60);
    f32 d = func_001F94F0(b, p);
    if (r == 0.0f) r = f110;
    return d <= r;
}
extern "C" s32 func_002AEC70(S*, C_0084A2C0*, f32);
extern "C" s32 func_002AED80(S* s, const C_0084A2C0& v, f32 r, f32 k) {
    C_0084A2C0 a(v);
    a.y = s->v60.y;
    if (s->near(a, r)) {
        if (func_002AEC70(s, &a, k)) return 1;
    }
    return 0;
}
