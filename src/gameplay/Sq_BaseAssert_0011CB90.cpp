#include "common.h"
struct A { char pad[0x34]; int n; };
extern "C" int func_00157790(A*, int);
extern "C" int func_00150980(A*, int);
extern "C" int sq_throwerror(A*, void*);
extern "C" char D_007AAE20[];
extern "C" int Sq_BaseAssert(A* a) {
    int v = func_00157790(a, a->n + 1);
    if (!func_00150980(a, v)) return 0;
    return sq_throwerror(a, D_007AAE20);
}
/* Sq_BaseAssert was func_0011CB90 (address 0x0011CB90); evidence: analysis/naming/names.csv */
