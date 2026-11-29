#include "common.h"
struct T { char pad[0x15]; u8 b; };
struct S { char pad[0x1B4]; T* t; };
extern "C" s32 func_0029BA90(S* s) { T* t = s->t; if (t == 0) return -1; else return t->b; }
