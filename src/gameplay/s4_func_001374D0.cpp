#include "common.h"
struct E20 { u32 v; char pad[16]; };
struct A { char pad[4]; E20* e; u32 n; };
extern "C" int func_001374D0(A* a, u32 i) {
    if (i >= a->n) return 0;
    return a->e[i].v != 0x01000001;
}
