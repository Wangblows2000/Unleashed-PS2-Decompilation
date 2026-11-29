#include "common.h"
struct S3 { char pad[0x40]; int* tab; char pad2[8]; int idx[1]; char pad3[0x5C-0x50]; int n; };
extern "C" void func_0025FE00(S3* s, int a, f32 f) {
    int i = 0;
    goto test;
    body:
    ((f32*)s->tab[s->idx[i]])[0x34/4] = f;
    i++;
    test:
    if (i < s->n) goto body;
}
