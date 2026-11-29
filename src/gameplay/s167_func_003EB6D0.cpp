#include "common.h"
extern "C" int D_007F5130[];
struct S { int v; int m; };
extern "C" void func_003EB6D0(S* s, int a) {
    if (a == 2) {
        int m = s->m;
        if (m != 2 && m != 1) a = 1;
    }
    s->v = D_007F5130[a];
}
