#include "common.h"
struct B { u8 h:1; u8 len:7; char sb[3]; };
struct S { B b; int n; char* p; };
extern "C" void func_00312120(S* s) {
    if (!(*(u32*)s & 1)) {
        int n = s->b.len - 1;
        s->b.sb[n] = 0;
        s->b.len = n;
    } else {
        int n = s->n - 1;
        s->p[n] = 0;
        s->n = n;
    }
}
