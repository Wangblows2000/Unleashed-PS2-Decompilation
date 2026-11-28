#include "common.h"
extern "C" int func_00505280(void* s, int a, int b);
struct E { int a, b; };
struct S { char pad[0x194]; int n; E e[0x13]; };
extern "C" int func_00505240(S* s) {
    s->n = 0;
    for (int i = 0; i < 0x13; i++) { s->e[i].a = -1; s->e[i].b = -1; }
    return func_00505280(s, 0x1000, 0xF000);
}
