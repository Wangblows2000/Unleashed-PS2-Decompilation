#include "common.h"
struct B { char pad[0x70]; void* p; };
struct A { char pad[0x830]; int n; };
struct S { char pad[0x78]; A* a[4]; };
extern "C" B* func_001F35B0(A*, int);
extern "C" void func_000DBC20(void*, int);
extern "C" void func_00112080(S* s, int x, int idx) {
    int n = s->a[idx]->n;
    int i = 0;
    do {
        B* b = func_001F35B0(s->a[idx], i);
        if (b) {
            if (b->p) func_000DBC20(b->p, x);
        }
        i++;
    } while (i < n);
}
