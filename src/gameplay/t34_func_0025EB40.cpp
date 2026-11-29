#include "common.h"
struct S { char pad[0x1C]; s8* p; };
extern "C" s32 func_0025EB40(S* s, s32 i, s8 m) { return m & s->p[i]; }
