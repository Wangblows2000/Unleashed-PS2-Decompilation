#include "common.h"
extern "C" void func_000DB830(void*, unsigned);
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_000DB920(void*, int, int);
extern "C" void func_00278550(char* self, void* b, int* c, unsigned n) {
    func_000DB830(self + 0xF0, n);
    unsigned i = 0;
    goto test;
body:
    {
        int* q = (int*)((char*)c + (i << 2));
        char* r = func_000FDA10(b, 2);
        char* t = func_000FDA10(r, *q);
        func_000DB920(self + 0xF0, *q, *(int*)(t + 0x14));
        i++;
    }
test:
    if (i < n) goto body;
}
