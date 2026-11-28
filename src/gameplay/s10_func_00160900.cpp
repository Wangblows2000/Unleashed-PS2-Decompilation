#include "common.h"
extern "C" void func_00160980(void*, void*, void*);
extern "C" void func_00160900(void* a0, void* p, char* base, unsigned n) {
    if (p) {
        unsigned i = 0;
        goto test;
    body:
        func_00160980(a0, p, base + (i * 8 - i) * 4);
        i++;
    test:
        if (i < n) goto body;
    }
}
