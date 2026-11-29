#include "common.h"
struct S{char pad[0x34]; u32 n;};
extern "C" void func_0025F880(S* p, u32 a) { if (a < p->n) return; }
