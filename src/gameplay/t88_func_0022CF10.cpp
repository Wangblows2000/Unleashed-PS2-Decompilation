#include "common.h"
extern "C" void func_001F94C0(void* a);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
class UnkVirt_0022CF10 {
public:
    virtual void v0(); virtual s32 v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual void v12(s32 i, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* c);
};
extern "C" C_0084A2C0 func_001F9310(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F9300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" s32 func_0022CF10(UnkVirt_0022CF10* o, const C_0084A2C0& t) {
    s32 n = o->v1();
    for (s32 i = 0; i < n; i++) {
        C_0084A2C0 a, b, c;
        o->v12(i, &a, &b, &c);
        C_0084A2C0 d = func_001F9310(b, c);
        f32 x = func_001F9300(d, func_000ED2F0(t, a));
        x *= -1.0f;
        if (x > 0.0f) { n = i; break; }
    }
    return n;
}
