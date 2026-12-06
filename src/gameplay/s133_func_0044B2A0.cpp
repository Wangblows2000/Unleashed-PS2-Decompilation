#include "common.h"
extern "C" char* func_000FDA10(void* o, int i);
extern "C" void* func_000D6BE0(unsigned n);
extern "C" void* func_00539830(void* m, void* c, void* d, int sz, unsigned n);
extern "C" void NNModel_Construct();
extern "C" void NNModel_Destruct();
extern "C" void func_003D7B70(void* o, int a, int b);
extern "C" void func_000DA540(void* o, void* b, void* c);
extern "C" int func_0044B2A0(char* self, char* src) {
    int v = *(int*)(func_000FDA10(src, 0) + 0x1C);
    if (v < 2) return 0;
    unsigned n = *(int*)(func_000FDA10(src, 0) + 0x1C) - 1;
    *(unsigned*)(self + 0x170) = n;
    if (n > 1) *(unsigned*)(self + 0x170) = n >> 1;
    unsigned c = *(unsigned*)(self + 0x170);
    *(void**)(self + 0x178) = func_00539830(func_000D6BE0(c * 32 + 0x10), (void*)NNModel_Construct, (void*)NNModel_Destruct, 0x20, c);
    unsigned i = 0;
    goto test;
body:
    func_003D7B70(*(char**)(self + 0x178) + (i << 5), *(int*)(func_000FDA10(func_000FDA10(src, 0), i + 1) + 0x14), 0);
    i++;
test:
    if (i < *(unsigned*)(self + 0x170)) goto body;
    func_000DA540(self + 0x17C, *(void**)(self + 0x178), func_000FDA10(src, 1));
    return 1;
}
