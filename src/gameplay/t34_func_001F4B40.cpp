#include "common.h"
struct S { char pad[4]; s32 v; };
extern "C" bool func_001F4B40(S* s) { return s->v == 0x1000001; }
