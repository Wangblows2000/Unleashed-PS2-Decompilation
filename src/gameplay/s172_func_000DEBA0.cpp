#include "common.h"
struct E { int a, b; void (*f8)(); int (*fC)(); };
extern "C" E D_00754010[];
extern "C" int D_008709C4;
extern "C" void func_000DEBA0() {
    unsigned i = 0;
    goto test;
body:
    {
        E* e = &D_00754010[i];
        D_008709C4 = e->fC();
        e->f8();
    }
    i++;
test:
    if (i < 2) goto body;
    D_008709C4 = -1;
}
