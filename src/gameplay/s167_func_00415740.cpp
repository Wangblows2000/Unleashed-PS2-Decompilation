#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimSonicReel_Construct(void* o, void* p);
struct P { int w[15]; };
extern "C" void* func_00415740(void* a) {
    P p;
    func_00265B20(&p, 0x3C, 0x10020010, a);
    p.w[11] = 0x40400000;
    p.w[12] = 0x42480000;
    p.w[13] = 0x40A00000;
    void* q = func_000D6BD0(0x240);
    if (q) q = GimSonicReel_Construct(q, &p);
    return q;
}
