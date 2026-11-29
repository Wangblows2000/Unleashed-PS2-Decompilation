#include "common.h"
extern "C" void func_0027F9D0(void* p, int b);
extern "C" void func_000D6BF0(void* p);
extern struct S* D_00873148;
struct S { int a; int b; };
static inline void mid(S* t) { if (t) { int b = t->b; if (b) func_0027F9D0(t, b); } }
static inline void dd(S* t) { if (t) { mid(t); func_000D6BF0(t); } }
extern "C" void func_0027F770() {
    S* t = D_00873148;
    if (t) { dd(t); D_00873148 = 0; }
}
