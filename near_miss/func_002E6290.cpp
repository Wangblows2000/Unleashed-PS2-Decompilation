// near miss: 27/33, original tests a0 before copying to s1; MW copies first
#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" void func_002E7190(void* p, void* q);
struct Z { char p0[4]; void* m4; };
struct Y { char p0[4]; Z z; };
struct X { Y* y; };
static inline void z3(Z* z) {
    if (z) {
        if (z->m4) func_002E7190(z, z->m4);
    }
}
static inline void z2(Z* z) {
    if (z) z3(z);
}
static inline void y1(Y* y) {
    if (y) {
        z2(&y->z);
        func_000D6BF0(y);
    }
}
static inline void x1(X* x) {
    if (x) {
        y1(x->y);
        func_000D6BF0(x);
    }
}
extern "C" int func_002E6290(X* x) {
    if (x) x1(x);
    return 0;
}
