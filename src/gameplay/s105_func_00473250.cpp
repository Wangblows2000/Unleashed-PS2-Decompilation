#include "common.h"
extern "C" void func_000DB830(void* a, u32 n);
extern "C" char* func_000FDA10(void* a, s32 b);
extern "C" void func_000DB920(void* a, s32 b, s32 c);
extern "C" void func_00473250(char* self, void* p, s32* arr, u32 n) {
    func_000DB830(self + 0x180, n);
    u32 i = 0;
    goto test;
body:
    {
        s32* e = (s32*)((char*)arr + (i << 2));
        char* x = func_000FDA10(p, 2);
        char* y = func_000FDA10(x, *e);
        func_000DB920(self + 0x180, *e, *(s32*)(y + 0x14));
        i++;
    }
test:
    if (i < n) goto body;
}
