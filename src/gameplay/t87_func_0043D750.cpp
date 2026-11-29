#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); } virtual ~C_0084A2C0() {} };
extern "C" const C_0084A2C0 D_007C2DD0;
struct S3 {
    C_0084A2C0 p, q, r;
    S3() : p(D_007C2DD0), q(D_007C2DD0), r(D_007C2DD0) {}
};
struct S2 {
    int z0, z1, z2, z3;
    C_0084A2C0 v;
    u8 flag; f32 g1, g2, g3; int h0, h1;
    char pad[8];
    S2() : z0(0), z1(0), z2(0), z3(0), v(D_007C2DD0), flag(1), g1(0.15f), g2(0.15f), g3(0.03f), h0(0), h1(7) {}
};
class CC_0043D750 {
public:
    C_0084A2C0 a, b, c;
    S3 d;
    u8 e; char pad[0xF];
    S2 f;
    int g;
    CC_0043D750();
};
CC_0043D750::CC_0043D750() : a(D_007C2DD0), b(D_007C2DD0), c(D_007C2DD0), e(0), g(0) {}
