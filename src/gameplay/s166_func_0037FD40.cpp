#include "common.h"
struct S { char p[0xA28]; s32 fA28; char p2[0xA3C - 0xA2C]; s32 fA3C; };
struct O { char p[0x10]; s32 f10; };
extern "C" s32 func_00278A50(S* s);
extern "C" s32 func_0037FD40(S* s, O* o) {
    if (!func_00278A50(s) || !s->fA3C || !s->fA28) { o->f10 = 0; return 0; }
    o->f10 = 1;
    return 1;
}
