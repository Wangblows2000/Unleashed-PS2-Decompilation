#include "common.h"
struct S1 { char pad[0x34]; u32 n; };
extern "C" void func_0025F880(S1* s, u32 i);
extern "C" void func_0025ED30(S1* s) { u32 i = 0; goto test; body: func_0025F880(s, i); i++; test: if (i < s->n) goto body; s->n = 0; }
