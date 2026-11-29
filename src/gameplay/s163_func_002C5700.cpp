#include "common.h"
struct S { char pad[8]; u16 f8; char pa[0x30 - 0xA]; int x30; };
extern "C" void func_002C5700(S* s, int v) {
    s->x30 = v;
    if (v > 100) s->x30 = 100;
    if (s->x30 < -100) s->x30 = -100;
    s->f8 |= 0x400;
}
