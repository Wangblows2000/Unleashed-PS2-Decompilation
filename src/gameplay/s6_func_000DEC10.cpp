#include "common.h"
struct E16 { int a, b; void (*f8)(); int (*fC)(); };
extern E16 D_00754030[];
extern int D_008709C4;
extern "C" void func_000DEC10() {
    unsigned i = 0;
    goto test;
body:
    D_008709C4 = D_00754030[i].fC();
    D_00754030[i].f8();
    i++;
test:
    if (i < 2) goto body;
    D_008709C4 = -1;
}
