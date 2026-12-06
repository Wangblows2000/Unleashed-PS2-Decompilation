#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimRingGenerator2_Construct(void* o, void* p);
struct P { int w[14]; };
extern "C" void* func_004A0830(void* a) {
    P p;
    func_00265B20(&p, 0x38, 0x10000003, a);
    p.w[11] = 10;
    p.w[12] = 0x3F800000;
    p.w[13] = 0x41200000;
    void* q = func_000D6BD0(0x5B0);
    if (q) q = GimRingGenerator2_Construct(q, &p);
    return q;
}
