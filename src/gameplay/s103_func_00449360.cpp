#include "common.h"
extern "C" char* func_000FDA10(char*, int);
extern "C" void* func_000D6BE0(int);
extern "C" void* func_00539830(void*, void*, void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNModel_Destruct(void*);
extern "C" void func_003D7B70(char*, int, int);
extern "C" void func_000DA540(char*, char*, char*);
extern "C" int func_00449360(char* self, char* x) {
    if (*(int*)(func_000FDA10(x, 0) + 0x1C) < 2) return 0;
    int n = *(int*)(func_000FDA10(x, 0) + 0x1C) - 1;
    *(int*)(self + 0x170) = n;
    *(void**)(self + 0x178) = func_00539830(func_000D6BE0((n << 5) + 0x10), (void*)NNModel_Construct, (void*)NNModel_Destruct, 0x20, n);
    unsigned i = 0;
    goto test;
body:
    func_003D7B70(*(char**)(self + 0x178) + (i << 5), *(int*)(func_000FDA10(func_000FDA10(x, 0), i + 1) + 0x14), 0);
    i++;
test:
    if (i < *(unsigned*)(self + 0x170)) goto body;
    func_000DA540(self + 0x17C, *(char**)(self + 0x178), func_000FDA10(x, 1));
    return 1;
}
