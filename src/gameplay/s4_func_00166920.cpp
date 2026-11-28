#include "common.h"
struct A { int a; int b; int c; };
struct Z {};
extern "C" void func_00165770(A*, int, char*);
static inline void g(A* a, int x, char* y, Z) { func_00165770(a, x, y); }
extern "C" A* func_00166920(A* a, char* o) {
    a->a = 0;
    a->c = (int)((char*)a + 4);
    a->b = (int)((char*)a + 4);
    g(a, *(int*)(o + 8), o + 4, Z());
    return a;
}
