#include "common.h"
struct E { f32 a, b, c, d; };
struct S { char pad[0x104]; E e[5]; };
extern "C" void func_005150B0(S* s) {
    for (unsigned i = 0; i < 4; i++) { s->e[i].b = 1.0f; s->e[i].a = 0.0f; }
    s->e[4].b = 1.0f;
    s->e[4].a = 0.0f;
}
