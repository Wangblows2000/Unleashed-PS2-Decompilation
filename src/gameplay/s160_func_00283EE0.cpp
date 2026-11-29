#include "common.h"
struct Z {};
extern "C" void func_002865A0(void* p, int a);
extern "C" void func_002863D0(void* p, s8 c);
struct S { char pad[8]; void* p; int x; };
static inline void h(void* p, int a, Z z) { func_002865A0(p, a); }
extern "C" void func_00283EE0(S* s, int x, int a, int c) {
    h((char*)s + 4, a, Z());
    if (s->p) func_002863D0(s->p, (s8)c);
    s->x = x;
}
