#include "common.h"
struct S { char pad[4]; u8 a : 1; u8 b : 1; };
extern "C" int func_00457CD0(S* s) { if (s->b && s->a) return 1; return 0; }
