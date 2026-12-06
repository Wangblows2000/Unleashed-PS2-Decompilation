#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" CVector func_000DB420(CVector*, void*);
extern "C" u8 D_007C2DD0[];
struct A { int a, b, c, d; A() { d = 0; c = 0; b = 0; a = 0; } };
class ChkaLookAtIKChain {
public:
    char pad[0x10];
    A q;
    char pad2[0x20];
    int e, f;
    u32 g;
    int h, i, j;
    char pad3[0x60 - 0x58];
    CVector m1;
    CVector m2;
    ChkaLookAtIKChain();
    virtual ~ChkaLookAtIKChain() {}
};
ChkaLookAtIKChain::ChkaLookAtIKChain() : e(0), f(0), g(0x80000000) {
    h = 0; i = 0; j = 0;
    func_000DB420(&m1, D_007C2DD0);
}
