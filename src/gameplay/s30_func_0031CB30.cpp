#include "common.h"
struct E { char pad[0x1C]; int h; int sz; };
struct S { char pad[0xC]; E e[1]; };
extern "C" int func_006B0AB0(int a, int b, int c, int d);
extern "C" int func_0031CB30(S* s, int i) {
    if (s->e[i].sz) {
        s->e[i].h = func_006B0AB0(2, 2, s->e[i].sz, 0xB0388);
    }
    return s->e[i].h;
}
