#include "common.h"
struct E { u32 k; int f; char pad[12]; };
struct A { char pad[4]; E* e; int n; };
struct B { char pad[4]; int f; };
extern "C" int func_00137740(A* a, B* b) {
    for (int c = a->n; c > 0; c--) {
        int i = c - 1;
        E* e = &a->e[i];
        if (e->k == 0x08000010 && e->f == b->f) return i;
    }
    return -1;
}
