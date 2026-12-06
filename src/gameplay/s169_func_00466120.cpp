#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimEvilBreakable2_Construct(void* o, void* p);
struct P { int w[14]; };
extern "C" void* func_00466120(void* a) {
    P p;
    func_00265B20(&p, 0x38, 0x10030016, a);
    p.w[12] = 10;
    p.w[11] = 0;
    p.w[13] = 0;
    void* q = func_000D6BD0(0x200);
    if (q) q = GimEvilBreakable2_Construct(q, &p);
    return q;
}
