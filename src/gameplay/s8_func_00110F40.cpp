#include "common.h"
struct B { char pad[0x28]; unsigned char f; };
struct A { char pad[0x20]; int key; char pad2[0x80C]; int n; };
struct S { char pad[0x88]; A* a[3]; };
extern "C" B* func_001F35B0(A*, int);
extern "C" int func_00110F40(S* s, int key) {
    for (int i = 0; i < 3; i++) {
        A* a = s->a[i];
        if (a) {
            if (key == a->key) {
                int n = a->n;
                for (int j = 0; j < n; j++) {
                    if (func_001F35B0(s->a[i], j)->f) return 1;
                }
                return 0;
            }
        }
    }
    return 0;
}
