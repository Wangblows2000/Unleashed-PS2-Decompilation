#include "common.h"
struct E { char p[0x50]; int f50; char p54[4]; f32 f58; f32 f5c; char pad[0x10]; };
struct O { int kind; E* e; };
struct I { char pad[0xA]; short idx; };
extern "C" void func_00530030(O* a, O* b, I* c) {
    switch (a->kind) {
    case 0x400:
        if (c->idx <= 0) {
            E* d = a->e;
            E* s = b->e;
            d->f50 = s->f50;
            d->f58 = s->f58;
            d->f5c = s->f5c;
        }
        break;
    case 0x800: {
        int i = c->idx;
        if (i < 2) {
            E* d = a->e;
            E* s = b->e;
            d[i].f50 = s[i].f50;
            E* s2 = &s[c->idx];
            E* d2 = &d[c->idx];
            d2->f58 = s2->f58;
            d2->f5c = s2->f5c;
        }
        break;
    }
    }
}
