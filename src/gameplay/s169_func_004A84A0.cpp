#include "common.h"
extern "C" void func_00265B20(void* p, int n, int f, void* a);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* func_004A8540(void* o, void* p);
struct P { int w[13]; };
extern "C" void* func_004A84A0(void* a) {
    P p;
    func_00265B20(&p, 0x34, 0x1002001E, a);
    void* q = func_000D6BD0(0x1C0);
    if (q) q = func_004A8540(q, &p);
    return q;
}
