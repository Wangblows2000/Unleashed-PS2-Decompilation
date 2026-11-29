#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, void*);
extern "C" u8 D_007C2DD0[];
struct A { int a, b, c, d; A() { d = 0; c = 0; b = 0; a = 0; } };
class C_00851D40 {
public:
    char pad[0x10];
    A q;
    char pad2[0x20];
    int e, f;
    u32 g;
    int h, i, j;
    char pad3[0x60 - 0x58];
    C_0084A2C0 m1;
    C_0084A2C0 m2;
    C_00851D40();
    virtual ~C_00851D40() {}
};
C_00851D40::C_00851D40() : e(0), f(0), g(0x80000000) {
    h = 0; i = 0; j = 0;
    func_000DB420(&m1, D_007C2DD0);
}
