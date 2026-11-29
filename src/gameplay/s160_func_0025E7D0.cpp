#include "common.h"
struct S0 { char pad[0x1C]; s8* p; };
extern "C" void func_0025E7D0(S0* s, int i, s8 m) { s->p[i] &= ~m; }
