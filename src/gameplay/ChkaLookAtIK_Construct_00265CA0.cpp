#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" char D_007C2DD0[];
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, void*);
struct Z { int d[4]; Z() { d[3] = 0; d[2] = 0; d[1] = 0; d[0] = 0; } };
class ChkaLookAtIK {
public:
    char p0[0x10];
    Z z;
    char p1[0x20];
    int a, b;
    char p2[8];
    CVector m;
    ChkaLookAtIK();
    virtual void v0() {}
};
ChkaLookAtIK::ChkaLookAtIK() {
    a = 0; b = -1;
    func_000DB420(&m, D_007C2DD0);
}
