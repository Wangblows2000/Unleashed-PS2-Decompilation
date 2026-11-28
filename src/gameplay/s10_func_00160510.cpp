#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void func_000D6C10(void*);
extern "C" void func_0067D008(int, char*);
extern "C" void func_0067B560();
struct G { char pad[0xC]; int a; };
extern "C" G* D_0077F760[];
extern char D_007AD3D0[];
struct T { int* p0; int* p4; };
extern "C" T* func_00160510(T* t, int* a) {
    t->p0 = a;
    t->p4 = 0;
    if (t->p0) {
        int* c = (int*)func_000D6BD0(4);
        if (c) *c = 1;
        t->p4 = c;
        if (!c) {
            func_000D6C10(t->p0);
            func_0067D008(D_0077F760[0]->a, D_007AD3D0);
            func_0067B560();
        }
    }
    return t;
}
