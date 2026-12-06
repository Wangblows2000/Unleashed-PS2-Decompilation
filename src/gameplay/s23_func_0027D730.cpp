#include "common.h"
extern "C" u8 D_00850390[];
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
struct E { void* vp; int x; };
struct A { int pad; unsigned n; E* b; };
static inline void h1(E* p) { if (p) { p->vp = D_00850390; CSDLIB_RCPtrAbs_Construct2(p, 0); } }
extern "C" void func_0027D730(A* a) {
    E* b = a->b;
    E* p = b + a->n;
    while (b < p) {
        p--;
        if (p) h1(p);
    }
    a->n = 0;
}
