#include "common.h"
struct E { int a, b; void (*f8)(); int (*fC)(); };
extern "C" E D_00753FD0[];
extern "C" int D_008709C4;
extern "C" u8 D_008776C0[];
extern "C" void func_000DFAD0(void*, int, int, int, f32, f32);
extern "C" void func_000DEB10() {
    u8* p = D_008776C0;
    if (p) func_000DFAD0(p, 0, 3, 0, 1.0f, 0.0f);
    unsigned i = 0;
    goto test;
body:
    {
        E* e = &D_00753FD0[i];
        D_008709C4 = e->fC();
        e->f8();
    }
    i++;
test:
    if (i < 4) goto body;
    D_008709C4 = -1;
}
