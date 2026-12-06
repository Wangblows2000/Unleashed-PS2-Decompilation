#include "common.h"
struct P { char pad[0x80]; int** q; };
struct A { char pad[0x18]; void* o; };
extern "C" int func_0014B650(void*, char*, int);
extern "C" int SQDelegable_vfunc04(A* a, P* p, int i, int c) {
    if (!a->o) return 0;
    return func_0014B650(a->o, (char*)**p->q + i * 8, c);
}
/* SQDelegable_vfunc04 was func_0013EED0 (address 0x0013EED0); evidence: analysis/naming/names.csv */
