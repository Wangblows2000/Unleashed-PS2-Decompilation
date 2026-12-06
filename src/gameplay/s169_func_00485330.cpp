#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* GimSonicDamagable2_Construct(void* o, void* p);
struct P { int w[17]; };
extern "C" void* func_00485330(void* a) {
    P p;
    func_00265B20(&p, 0x44, 0x1002001C, a);
    p.w[12] = 0x41A00000;
    p.w[11] = 0;
    p.w[13] = 0;
    void* q = func_000D6BD0(0x220);
    if (q) q = GimSonicDamagable2_Construct(q, &p);
    return q;
}
