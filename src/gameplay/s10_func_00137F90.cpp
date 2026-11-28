#include "common.h"
extern "C" void* func_0013EAE0(void*, int, int);
struct T { void* p; int a; int n; };
extern "C" void func_00137F90(T* t, int n) {
    int c = n ? n : 4;
    t->p = func_0013EAE0(t->p, t->n * 5 * 4, c * 5 * 4);
    t->n = c;
}
