#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" char D_007C2DD0[];
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
class C_00851CD8 {
public:
    int a, b, c;
    int d[5];
    C_0084A2C0 m;
    C_00851CD8();
    virtual void v0() {}
};
C_00851CD8::C_00851CD8() : a(0), b(0), c(0x80000000) {
    d[0] = 0; d[1] = 0; d[2] = 0; d[3] = 0; d[4] = 0;
    func_000DB420(&m, D_007C2DD0);
}
