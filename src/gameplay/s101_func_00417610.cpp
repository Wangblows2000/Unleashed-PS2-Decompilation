#include "common.h"
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_0039C850(void*, u32, int, int);
extern "C" void func_0039C910(void*, int, int, int);
extern "C" void func_00278550();
extern "C" void func_00417610(char* self, char* a, char* idx, u32 n) {
    if (*(int*)(self + 0x590) != 0) {
        func_0039C850(self + 0x5A0, n, *(int*)(a + 0x14), 0);
        u32 i = 0;
        goto test;
    body:
        {
            int* q = (int*)(idx + (i << 2));
            int s6 = *(int*)(func_000FDA10(func_000FDA10(a, 2), *q) + 0x18);
            func_0039C910(self + 0x5A0, *q, *(int*)(func_000FDA10(func_000FDA10(a, 2), *q) + 0x14), s6);
        }
        i++;
    test:
        if (i < n) goto body;
    } else {
        func_00278550();
    }
}
