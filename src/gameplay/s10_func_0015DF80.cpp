#include "common.h"
extern "C" void func_001192E0(void*, int, int*);
extern "C" int func_0015BE80(int, int*);
extern "C" int func_0011AB80(void*, int);
extern "C" void func_00119960(void*, int, int);
extern "C" void func_0011B2B0(void*, int, void*);
extern "C" void func_0015DB80();
extern "C" int func_0015DF80(void* a0) {
    int q, p;
    func_001192E0(a0, 2, &p);
    int r = func_0015BE80(p, &q);
    if (r == 0) return func_0011AB80(a0, q);
    func_00119960(a0, 1, r);
    func_0011B2B0(a0, 1, (void*)func_0015DB80);
    return 0;
}
