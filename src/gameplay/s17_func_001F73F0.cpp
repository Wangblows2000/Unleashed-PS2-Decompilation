#include "common.h"
struct A { int pad; char* d; unsigned n; };
extern "C" int func_001F76B0(void*);
extern "C" void func_001F76A0(void*, int);
static inline void h(void* p) { if (p) func_001F76A0(p, 0); }
extern "C" int func_001F73F0(A* a, int key) {
    void* p;
    unsigned i = 0;
    for (; i < a->n; i++) {
        int j = i << 3;
        int r = func_001F76B0(a->d + j); if (r == key) {
            p = a->d + j;
            goto L;
        }
    }
    p = 0;
L:  h(p);
    return 0;
}
