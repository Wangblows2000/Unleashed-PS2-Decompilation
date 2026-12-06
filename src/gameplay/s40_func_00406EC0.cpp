#include "common.h"
struct S { int a, b, c, d, e, f; int arr[3]; char g; };
extern "C" char D_007F6AE0[];
extern "C" void BasicString_AssignCStr(int*, char*);
extern "C" S* func_00406EC0(S* s) {
    int* q = s->arr;
    unsigned int i = 0;
    do { q[i] = 0; i++; } while (i < 3);
    s->a = 0; s->b = 0; s->c = 0; s->d = 0; s->e = -1; s->f = 0;
    BasicString_AssignCStr(s->arr, D_007F6AE0);
    s->g = 0;
    return s;
}
