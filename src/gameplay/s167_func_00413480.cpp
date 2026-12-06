#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimSonicPulley_Construct(void* o, void* p);
struct P { int w[15]; };
extern "C" void* func_00413480(void* a) {
    P p;
    func_00265B20(&p, 0x3C, 0x10020011, a);
    p.w[14] = 0x3F800000;
    p.w[11] = 0;
    p.w[12] = 0;
    p.w[13] = 0;
    void* q = func_000D6BD0(0x2A0);
    if (q) q = GimSonicPulley_Construct(q, &p);
    return q;
}
