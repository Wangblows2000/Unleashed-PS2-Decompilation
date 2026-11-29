#include "common.h"
class CC_00163E30 { public: virtual void v0() {} char pad[0x58]; CC_00163E30(); };
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: char pad[0xC]; virtual void v0() {} C_0084A2C0() { func_001F94C0(this); } };
class C_0084AC40 : public CC_00163E30 { public: virtual void v0() {} };
class C_0084AC70 : public C_0084AC40 { public: virtual void v0() {} };
class C_00854410 : public C_0084AC70 {
public:
    int a, b, c; f32 d, e; int f; f32 g; int h, i, j, k, l; int pad8c;
    C_0084A2C0 m0, m1, m2;
    virtual void v0() {}
    C_00854410();
};
C_00854410::C_00854410() : a(0), b(0), c(0), d(5.0f), e(-5.0f), f(0), g(1.0f), h(0), i(0), j(0), k(0), l(0) {}
