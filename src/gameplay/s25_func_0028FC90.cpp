#include "common.h"
struct S25E { s32 a; s32 b; };
struct S25T { s32 z; u32 n; S25E* tab; };
struct S25Hd { char tag; char pad[7]; s32 off; };
struct S25Ob { char pad[0x10]; S25T* t; };
extern "C" void func_0028FC90(S25Ob* o, S25Hd* h) {
    if (h->tag == 'N') {
        u32 i = 0;
        h->tag = 'M';
        S25T* t = (S25T*)((char*)h + h->off);
        o->t = t;
        t->tab = (S25E*)((char*)t->tab + (s32)h);
        goto test;
body:
        {
            S25E* e = &o->t->tab[i];
            i++;
            e->b = e->b + (s32)h;
        }
test:
        if (i < o->t->n) goto body;
    }
}
