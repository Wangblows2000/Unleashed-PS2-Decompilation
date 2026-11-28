#include "common.h"
struct A { char p0[8]; f32 f8; };
struct B { char p0[0x13D0]; f32 f13D0; f32 f13D4; };
extern "C" int func_003EB3B0(A*);
extern "C" int func_003EB3C0(A*);
extern "C" void func_003EB340(A* a, B* b) {
    if (func_003EB3B0(a)) {
        a->f8 = a->f8 - b->f13D0;
    } else if (func_003EB3C0(a)) {
        a->f8 = a->f8 - b->f13D4;
    }
}
