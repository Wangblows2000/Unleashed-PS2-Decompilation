#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimCommonFloor6_Construct(void* o, void* p);
struct P { int w[20]; };
extern "C" void* func_00484F60(void* a) {
    P p;
    func_00265B20(&p, 0x50, 0x1001000C, a);
    p.w[11] = 0;
    p.w[12] = 0;
    p.w[13] = 0;
    p.w[14] = 0;
    p.w[15] = 0;
    p.w[16] = 0;
    void* q = func_000D6BD0(0x2D0);
    if (q) q = GimCommonFloor6_Construct(q, &p);
    return q;
}
