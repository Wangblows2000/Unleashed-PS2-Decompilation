#include "common.h"
extern "C" int func_001F8160(int t);
struct S12B { char pad[0x1A4]; int t; char pad2[0x2A0-0x1A8]; char m0; char m1; };
extern "C" void func_004DF820(S12B* s) {
    if (s->t) {
        if (func_001F8160(s->t + 0xBB8)) {
            s->m0 = 2;
            s->m1 = 0;
            return;
        }
    }
    s->m0 = 0;
    s->m1 = 0;
}
