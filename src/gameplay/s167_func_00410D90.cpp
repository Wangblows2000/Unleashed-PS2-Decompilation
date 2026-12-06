#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimEvilCrank_Construct(void* o, void* p);
struct P { int w[17]; };
extern "C" void* func_00410D90(void* a) {
    P p;
    func_00265B20(&p, 0x44, 0x1003000E, a);
    p.w[11] = 0;
    p.w[12] = 0;
    p.w[14] = 0;
    p.w[13] = 0;
    p.w[15] = 0;
    void* q = func_000D6BD0(0x2A0);
    if (q) q = GimEvilCrank_Construct(q, &p);
    return q;
}
