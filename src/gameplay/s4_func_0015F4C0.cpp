#include "common.h"
struct B { char pad[0x14]; int a; int b; };
struct A { char pad[0x1F0]; char o[1]; };
extern "C" void func_0029BE30(void*, int, int);
extern "C" void func_0029BBE0(void*, int);
extern "C" void func_0015F4C0(A* s, B* b) {
    func_0029BE30(s->o, b->a, b->b);
    func_0029BBE0(s->o, 1);
}
