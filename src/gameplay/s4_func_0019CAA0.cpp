#include "common.h"
extern "C" char D_0084A2C0[];
struct E { char pad[0x1C]; void* vp; char pad2[0x10]; };
struct A { char pad[4]; int n; E* e; };
extern "C" void func_0019CAA0(A* a) {
    E* base = a->e;
    for (E* p = base + a->n; base < p; ) {
        p--;
        if (p) { char* s = (char*)p + 0x10; if (s) p->vp = D_0084A2C0; }
    }
    a->n = 0;
}
