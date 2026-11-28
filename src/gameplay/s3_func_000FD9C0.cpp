#include "common.h"
struct S { char p[0x1C]; int n; char* a; };
extern "C" void* func_000FD9C0(S* s, int i) { if (i >= s->n || s->a == 0) return s; return s->a + i * 44; }
