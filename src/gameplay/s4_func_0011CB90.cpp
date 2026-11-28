#include "common.h"
struct A { char pad[0x34]; int n; };
extern "C" int func_00157790(A*, int);
extern "C" int func_00150980(A*, int);
extern "C" int func_0011AB80(A*, void*);
extern "C" char D_007AAE20[];
extern "C" int func_0011CB90(A* a) {
    int v = func_00157790(a, a->n + 1);
    if (!func_00150980(a, v)) return 0;
    return func_0011AB80(a, D_007AAE20);
}
