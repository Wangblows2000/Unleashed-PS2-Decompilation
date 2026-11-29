#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
class CC_00163E30 { public: virtual void v0() {} CC_00163E30(); };
class C_0084AC40 : public CC_00163E30 { public: virtual void v0() {} C_0084AC40() {} };
class C_0084AC70 : public C_0084AC40 { public: virtual void v0() {} C_0084AC70() {} };
class C_00851D90 : public C_0084AC70 {
public:
    char pad[0x5C - 4];
    int a, b;
    f32 c;
    int d, e;
    f32 f, g;
    int h;
    f32 i, j;
    int k, l, m;
    C_0084A2C0 v1;
    C_0084A2C0 v2;
    C_0084A2C0 v3;
    C_0084A2C0 v4;
    char gap[0x10];
    C_0084A2C0 v5;
    virtual void v0() {}
    C_00851D90();
};
C_00851D90::C_00851D90() : a(0), b(0), c(30.0f), d(0), e(0), f(5.0f), g(10.0f), h(0), i(5.0f), j(10.0f), k(0), l(0), m(0) {}
