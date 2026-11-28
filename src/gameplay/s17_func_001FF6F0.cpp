#include "common.h"
struct G { char p[0xC]; void* f; };
struct A { int p0; unsigned n; char* d; };
extern G* D_0077F760[];
extern char D_007C3180[];
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" char* func_001FF6F0(A* a, unsigned i) {
    if (!(i < a->n)) {
        func_0067D008(D_0077F760[0]->f, D_007C3180);
        func_0067B560();
    }
    return a->d + (i << 5);
}
