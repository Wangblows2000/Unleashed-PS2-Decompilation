#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimEvilFieldWall_Construct(void* o, void* p);
struct P { int w[15]; };
extern "C" void* func_003C47A0(void* a) {
    P p;
    func_00265B20(&p, 0x3C, 0x1003000A, a);
    p.w[12] = 1;
    p.w[11] = 0;
    p.w[13] = 0x41C80000;
    p.w[14] = 0;
    void* q = func_000D6BD0(0x2A0);
    if (q) q = GimEvilFieldWall_Construct(q, &p);
    return q;
}
