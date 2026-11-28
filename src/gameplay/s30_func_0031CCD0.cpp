#include "common.h"
struct E { int f0; int v; int a[2]; int ch[2]; int m1; int h; int tail; };
struct S { char pad[0xC]; E e[1]; };
extern "C" int D_00873324;
extern "C" void func_006B2CD0(int h, int v);
extern "C" void func_006B2E70(int h, int c, int v);
extern "C" void func_0031CCD0(S* s, int i) {
    E* e = &s->e[i];
    e->f0 = D_00873324;
    e->v = D_00873324;
    e->m1 = -1;
    func_006B2CD0(e->h, e->v);
    for (int j = 0; j < 2; j++) {
        e->a[j] = 0;
        e->ch[j] = 0;
        func_006B2E70(e->h, j, e->a[j]);
    }
}
