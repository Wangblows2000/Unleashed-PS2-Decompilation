#include "common.h"
struct S { u16 f; char pad[6]; s32 v; };
extern "C" void func_003EBA80(S* s, s32 bit, s32 on, s32 val) {
    u16 m = 1 << (u16)bit;
    if (on) s->f |= m;
    else s->f &= ~m;
    if (bit == 0 || bit == 2 || bit == 6 || bit == 7) s->v = val;
}
