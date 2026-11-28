#include "common.h"
struct L { char pad[8]; int n; };
struct A { char pad[4]; L* l; char* r; };
extern "C" int func_00115EA0(A* a, int key) {
    char* r = a->r;
    int n = a->l->n;
    for (int i = 0; i < n; i++, r += 0xA0) {
        if (*(s16*)(r + 0x5C) == key) return *(s16*)r;
    }
    return 9;
}
