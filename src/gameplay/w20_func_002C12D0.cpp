// Resets entry i of a 24-byte array that starts at +8: three words to -1, three words to zero.
// Names unknown.
#include "common.h"
struct E { int a, b, c; int d, e, f; };
struct O { u8 p[8]; E e[1]; };
extern "C" void func_002C12D0(O* o, int i) {
    o->e[i].a = -1;
    o->e[i].b = -1;
    o->e[i].c = -1;
    o->e[i].d = 0;
    o->e[i].e = 0;
    o->e[i].f = 0;
}
