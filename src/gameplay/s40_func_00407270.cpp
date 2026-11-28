#include "common.h"
struct E { int a; char* s; };
struct L { int pad; int n; E* arr; };
struct R { char pad[0x14]; int v; };
extern "C" char D_007F6B00[];
extern "C" R* func_000FDA60(int, char*);
extern "C" void func_0029E480(L**, int);
extern "C" int func_00681890(char*, char*);
extern "C" int func_00407270(int* a, char* name) {
    L* l;
    func_0029E480(&l, func_000FDA60(*a, D_007F6B00)->v);
    if (!l) return 0;
    for (int i = 0; i < l->n; i++) {
        if (func_00681890(name, l->arr[i].s) == 0) return i;
    }
    return 0;
}
