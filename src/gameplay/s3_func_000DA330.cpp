#include "common.h"
struct X { int p; char* base; };
struct S { char p[0xC]; X* o; };
extern "C" void func_00504520(int, void*, int, int, int, int, int);
extern "C" void func_000DA330(S* s, int i, int a, int b) {
    func_00504520(a, s->o->base + i * 80, b, 0, 1, 1, 0);
}
