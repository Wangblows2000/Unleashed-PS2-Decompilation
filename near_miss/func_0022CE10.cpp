// near miss: 44/64 words, collected from session-12 Phase 4 worker drafts
#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
class UnkVirt_0022CE10 {
public:
    virtual void v0();
    virtual s32 v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(s32, C_0084A2C0*);
};
extern "C" s32 func_0022CF10(UnkVirt_0022CE10*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_0022CE10(UnkVirt_0022CE10* o, const C_0084A2C0& p, s32 n) {
    if (n == 0) return p;
    s32 b = func_0022CF10(o, p);
    s32 e;
    if (n < 0) e = b + n;
    else e = b + n - 1;
    n = o->v1() - 1;
    n = (n < e) ? n : e;
    if (n < 0) n = 0;
    C_0084A2C0 t;
    o->v11(n, &t);
    return t;
}
