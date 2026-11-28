#include "common.h"
struct E { int a, b; };
struct S { char pad[0x194]; int n; E e[0x13]; };
extern "C" int func_00505280(S* s, int a, int b) {
    if (s->n >= 0x13) return 0;
    s->e[s->n].a = a;
    s->e[s->n].b = b;
    s->n++;
    return 1;
}
