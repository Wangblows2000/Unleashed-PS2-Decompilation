#include "common.h"
struct E { s16 a; s16 b; };
struct G { char p[0x30]; E e[6]; };
extern G* D_00873BC4;
extern "C" int func_00501410() {
    E t[6];
    E* s = D_00873BC4->e;
    E* d = t;
    int n = 6;
    do {
        d->a = s->a;
        n--;
        d->b = s->b;
        s++;
        d++;
    } while (n > 0);
    int r;
    switch ((u16)t[0].b) {
    case 2: r = 0; break;
    case 3: r = 1; break;
    case 0x50: r = 2; break;
    default: r = 3; break;
    }
    return r;
}
