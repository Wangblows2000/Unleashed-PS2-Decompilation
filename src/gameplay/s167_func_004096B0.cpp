#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimCommonDoor_Construct(void* o, void* p);
struct P { int w[15]; };
extern "C" void* func_004096B0(void* a) {
    P p;
    func_00265B20(&p, 0x3C, 0x10010004, a);
    p.w[12] = 0x40000000;
    p.w[13] = 0x40000000;
    p.w[11] = 0;
    p.w[14] = 0;
    void* q = func_000D6BD0(0x220);
    if (q) q = GimCommonDoor_Construct(q, &p);
    return q;
}
