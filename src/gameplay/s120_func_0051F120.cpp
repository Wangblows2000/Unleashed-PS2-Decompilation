#include "common.h"
struct S { char pad0[0x30]; int f30; int f34; int f38; char pad3c[4]; int f40; int f44; short f48; short f4a; unsigned f4c; };
extern "C" int func_00535680();
extern "C" void func_0067ECC8(void*, int, int);
extern "C" int func_0051F120(S* s) {
    if (s->f4c & 1) {
        if (func_00535680() < 0) return -1;
        s->f4c &= ~1u;
    } else {
        if (s->f30 == 0) func_0067ECC8(s, 0, 0x30);
    }
    if (s->f30 == 0) {
        s->f38 = 0;
        s->f40 = -1;
        s->f44 = 0;
        s->f48 = 0;
        s->f4a = 0;
        s->f4c = 0;
    } else {
        s->f4c &= ~0x700u;
    }
    s->f34 = 0;
    return 1;
}
