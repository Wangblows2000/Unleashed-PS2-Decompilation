#include "common.h"
struct A { char c; char pad[0xF]; char o[1]; };
struct It { int a; int b; };
extern "C" void func_0010CAD0(It* out, void* o, int* x);
extern "C" void func_0010BBD0(A*, void*);
extern "C" void func_0010BB80(A* a, void* b, int x) {
    It it;
    func_0010CAD0(&it, a->o, &x);
    a->c = 0;
    func_0010BBD0(a, b);
}
