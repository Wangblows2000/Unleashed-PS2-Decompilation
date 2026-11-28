#include "common.h"
extern "C" void func_000FD190(void*);
struct En { char pad[0x2C]; int a, b; char pad2[0]; };
struct S { char pad[0x6FC]; En e[1]; };
extern "C" void func_000F10B0(S* s, int i) {
    if (s->e[i].a >= 0) {
        func_000FD190(&s->e[i]);
        s->e[i].a = -1;
        s->e[i].b = 9;
    }
}
