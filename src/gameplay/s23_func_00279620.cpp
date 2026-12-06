#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" char D_007C2DD0[];
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, void*);
class ChkaBoneSpring {
public:
    int a, b, c;
    int d[5];
    CVector m;
    ChkaBoneSpring();
    virtual void v0() {}
};
ChkaBoneSpring::ChkaBoneSpring() : a(0), b(0), c(0x80000000) {
    d[0] = 0; d[1] = 0; d[2] = 0; d[3] = 0; d[4] = 0;
    func_000DB420(&m, D_007C2DD0);
}
