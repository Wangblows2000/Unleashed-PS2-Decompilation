#include "common.h"
struct P { char pad[0xD8]; u8 bD8; };
struct S { char pad[0x20]; P* p20; char pad2[8]; int v2C; };
extern "C" void func_005CF460(P* p);
extern "C" void func_005CF570(P* p);
extern "C" void func_001FC110(S* s, int a, int b) {
    if (s->v2C == a && b == 0) return;
    if (a != 0) {
        func_005CF460(s->p20);
    } else {
        P* p = s->p20;
        bool r = p->bD8 == 7;
        if (r == false) func_005CF570(p);
    }
    s->v2C = a;
}
