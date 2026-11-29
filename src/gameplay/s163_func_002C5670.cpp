#include "common.h"
struct S { char pad[6]; s8 x6; char p7; u16 f8; };
extern "C" void func_002C5670(S* s, s8 v) {
    if (s->f8) {
        s->x6 = v;
        if (v > 100) s->x6 = 100;
        if (s->x6 < -100) s->x6 = -100;
        s->f8 |= 0x100;
    }
}
