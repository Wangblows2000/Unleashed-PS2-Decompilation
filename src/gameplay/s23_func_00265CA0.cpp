#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" char D_007C2DD0[];
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
struct Z { int d[4]; Z() { d[3] = 0; d[2] = 0; d[1] = 0; d[0] = 0; } };
class C_008519F8 {
public:
    char p0[0x10];
    Z z;
    char p1[0x20];
    int a, b;
    char p2[8];
    C_0084A2C0 m;
    C_008519F8();
    virtual void v0() {}
};
C_008519F8::C_008519F8() {
    a = 0; b = -1;
    func_000DB420(&m, D_007C2DD0);
}
