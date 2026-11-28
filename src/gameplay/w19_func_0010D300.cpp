#include "common.h"
struct S { s32 t; u8 pad[0x14]; s32 f; };
extern "C" s32 func_0010D300(S* s) { s32 r; if (s->t == 0x57) r = 1; else r = (s->f == 4); return r; }
