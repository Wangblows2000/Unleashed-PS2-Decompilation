#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimSonicShrineRobo_Construct(void* o, void* p);
struct P { int w[12]; };
extern "C" void* func_00473E70(void* a) {
    P p;
    func_00265B20(&p, 0x30, 0x1002001B, a);
    p.w[11] = 0x3F800000;
    void* q = func_000D6BD0(0x6F0);
    if (q) q = GimSonicShrineRobo_Construct(q, &p);
    return q;
}
