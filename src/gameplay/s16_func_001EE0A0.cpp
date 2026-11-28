#include "common.h"
struct E { s16 a, b; };
struct S { char pad[0x1F4]; E e[0x20]; u16 n; };
extern "C" int func_001EE120();
extern "C" void func_001EE0A0(S* s, s16 a, s16 b) {
    if (s->n < 0x20) {
        if (func_001EE120() == 0) {
            s->e[s->n].a = a;
            s->e[s->n].b = b;
            s->n++;
        }
    }
}
