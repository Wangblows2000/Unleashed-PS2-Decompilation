#include "common.h"
struct E { char p[0x30]; s32 v; char q[0x50 - 0x34]; };
struct A { s32 n; E* e; };
struct O { char p[0x14]; A* a; };
struct R { s32 n; E* e; };
extern "C" s32 func_00509E00(O* t, R* o) {
    A* a = t->a;
    if (a) {
        s32 n = a->n;
        if (n == o->n) {
            E* ea = a->e;
            E* eb = o->e;
            s32 i = 0;
            goto test;
        body:
            if (ea[i].v != eb[i].v) return 0;
            i++;
        test:
            if (i < n) goto body;
            return 1;
        }
    }
    return 0;
}
