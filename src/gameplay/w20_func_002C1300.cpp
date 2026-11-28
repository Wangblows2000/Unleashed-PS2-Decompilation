// Resets the sixteen 24-byte entries that start at +8 (three words to -1, three to zero) and clears the word at +0x188.
// Names unknown.
#include "common.h"
struct E { int a, b, c; int d, e, f; };
struct O { u8 p[8]; E e[16]; int w188; };
extern "C" void func_002C1300(O* o) {
    for (int i = 0; i < 16; i++) {
        o->e[i].a = -1;
        o->e[i].b = -1;
        o->e[i].c = -1;
        o->e[i].d = 0;
        o->e[i].e = 0;
        o->e[i].f = 0;
    }
    o->w188 = 0;
}
