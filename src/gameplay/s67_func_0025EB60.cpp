#include "common.h"
struct T { char pad0[4]; s16* tbl; char pad8[8]; int n; };
struct S { T* t; char pad[0x18]; s8* flags; char pad2[9]; u8 f29; };
extern "C" void func_00545270(S*, int);
extern "C" void func_0025EB60(S* s, int key) {
    int n = s->t->n;
    int i = key + 1;
    goto test;
body:
    int e = s->t->tbl[i];
    if (e == key) {
        if (s->flags[i] & 2) func_00545270(s, i);
        s->flags[i] = 1;
        s->f29 = 0;
    }
    i++;
test:
    if (i < n) goto body;
}
