#include "common.h"
struct E { char b[16]; };
extern "C" f32 func_003D8800(void* p);
extern "C" void func_003D8760(void* p);
struct S { char pad[0x258]; E e[3]; f32 f; char pad3[2]; u8 st; };
extern "C" void func_0040CBE0(S* s) {
    s->st = 2;
    s->f = func_003D8800(s->e);
    for (unsigned int i = 0; i < 3; i++) func_003D8760(&s->e[i]);
}
