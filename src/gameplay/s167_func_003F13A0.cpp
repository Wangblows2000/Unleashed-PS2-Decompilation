#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimCommonSwitch_Construct(void* o, void* p);
struct P { int w[14]; };
extern "C" void* func_003F13A0(void* a) {
    P p;
    func_00265B20(&p, 0x38, 0x10010003, a);
    p.w[11] = 0;
    p.w[12] = 0;
    p.w[13] = 0;
    void* q = func_000D6BD0(0x260);
    if (q) q = GimCommonSwitch_Construct(q, &p);
    return q;
}
