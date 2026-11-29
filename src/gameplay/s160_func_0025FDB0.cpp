#include "common.h"
struct S2 { char pad[0x40]; int* tab; int pad2; int cur; int idx[1]; };
extern "C" void func_0025FDB0(S2* s, int a, f32* v, int n) {
    if (s->cur == a) {
        int i = 0;
        goto test;
        body:
        ((f32*)s->tab[s->idx[i]])[0x30/4] = v[i];
        i++;
        test:
        if (i < n) goto body;
    }
}
