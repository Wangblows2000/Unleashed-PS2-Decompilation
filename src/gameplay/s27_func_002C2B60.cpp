#include "common.h"
extern "C" int func_006AADE0(int, int, int);
struct E { int a, b, c, h, d; };
struct S { int mode; int pad[2]; E e[2]; };
extern "C" int func_002C2B60(S* self, int i) {
    if (self->e[i].d) {
        if (self->mode == 1) self->e[i].h = func_006AADE0(2, self->e[i].d, 0x581E4);
        else if (self->mode == 2) self->e[i].h = func_006AADE0(1, self->e[i].d, 0x18124);
    }
    return self->e[i].h;
}
