#include "common.h"
struct S { int a; int b; int c; };
extern "C" void func_000DA580(void* a, int b, int c, int x, int y);
extern "C" void func_000DA560(void* a, S* s, int x, int y) { func_000DA580(a, s->b, s->c, x, y); }
