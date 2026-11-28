#include "common.h"
struct S { u8 p0; s8 b; u8 pad[0x12]; s32 x; };
extern "C" s32 func_000FD720(S* s) { s32 r = s->x != 0; if (!r) r = s->b == 2; return r; }
