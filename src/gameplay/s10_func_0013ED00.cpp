#include "common.h"
extern "C" void* func_0013EAD0(int);
extern "C" u8 D_0084B1E0[];
extern "C" u8 D_0084B1D0[];
struct N { void* vp; int a; int b; int c; void* d; };
struct T { char pad[8]; N* n; };
extern "C" N* func_0013ED00(T* t, int x) {
    if (!t->n) {
        N* n = (N*)func_0013EAD0(0x14);
        t->n = n;
        if (n) {
            n->vp = D_0084B1E0;
            n->a = 0;
            n->b = 0;
            n->vp = D_0084B1D0;
        }
        t->n->c = x;
        t->n->d = t;
    }
    return t->n;
}
