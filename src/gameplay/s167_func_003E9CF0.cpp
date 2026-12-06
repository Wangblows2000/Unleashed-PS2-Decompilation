#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimEvilColumn2_Construct(void* o, void* p);
struct P { int w[19]; };
extern "C" void* func_003E9CF0(void* a) {
    P p;
    func_00265B20(&p, 0x4C, 0x1003000C, a);
    p.w[12] = 1;
    p.w[11] = 0;
    void* q = func_000D6BD0(0x270);
    if (q) q = GimEvilColumn2_Construct(q, &p);
    return q;
}
