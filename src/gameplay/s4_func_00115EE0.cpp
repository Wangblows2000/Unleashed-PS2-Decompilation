#include "common.h"
struct L { char pad[8]; int n; };
struct A { char pad[4]; L* l; char* r; };
extern "C" int func_00115EE0(A* a, int key) {
    char* r = a->r;
    int best = -1;
    int n = a->l->n;
    for (int i = 0; i < n; i++, r += 0xA0) {
        if (*(s16*)r == key) {
            if (best < 0 || *(s16*)(r + 0x5C) < best) best = *(s16*)(r + 0x5C);
        }
    }
    return best;
}
