#include "common.h"
struct D64 { s32 w[16]; };
struct E { s32 a, b; s32 pad[2]; D64 d; };
struct S { char pad[0x200]; E e[4]; s32 n; };
extern "C" void func_0025BF80(S* self, E* src) {
    E* e = &self->e[self->n];
    e->a = src->a;
    e->b = src->b;
    e->d = src->d;
}
