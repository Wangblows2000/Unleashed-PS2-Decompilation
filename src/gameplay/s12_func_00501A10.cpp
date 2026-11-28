#include "common.h"
extern "C" void* func_00501AF0(int n, void* a, void* b);
extern "C" void* func_0067ECC8(void* p, int v, int n);
extern "C" int D_00873BD8;
extern "C" int D_00873BDC;
extern "C" void* func_00501A10(int a, int b) {
    int n = a * b;
    void* p = func_00501AF0((n + 0x7F) & -0x20, &D_00873BD8, &D_00873BDC);
    if (p) func_0067ECC8(p, 0, n);
    return p;
}
