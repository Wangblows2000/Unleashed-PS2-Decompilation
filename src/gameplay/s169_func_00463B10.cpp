#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimEvilCircleEdge_Construct(void* o, void* p);
struct P { int w[15]; };
extern "C" void* func_00463B10(void* a) {
    P p;
    func_00265B20(&p, 0x3C, 0x10030014, a);
    p.w[11] = 0x41200000;
    p.w[13] = 0x41200000;
    p.w[12] = 0;
    p.w[14] = 0;
    void* q = func_000D6BD0(0x270);
    if (q) q = GimEvilCircleEdge_Construct(q, &p);
    return q;
}
