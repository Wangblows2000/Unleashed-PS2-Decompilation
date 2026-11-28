#include "common.h"
struct A { int a; char o[1]; };
struct Z {};
extern "C" void func_001660B0(void*, void*);
extern "C" void func_00165770(void*, int, void*);
static inline void g(void* a, int x, void* y, Z) { func_00165770(a, x, y); }
extern "C" void func_001628F0(A* a, int v, char* s) {
    char* o = a->o;
    a->a = v;
    func_001660B0(o, s);
    g(o, *(int*)(s + 8), s + 4, Z());
}
