#include "common.h"
struct E { char p[0x44]; int id; char q[0x0C]; };
extern "C" E D_007BFE10[0x91];
struct S { int a; int id; };
extern "C" E* func_001F84C0(S* s) {
    E* e = D_007BFE10;
    for (int i = 0; i < 0x91; i++, e++)
        if (e->id == s->id) return e;
    return 0;
}
