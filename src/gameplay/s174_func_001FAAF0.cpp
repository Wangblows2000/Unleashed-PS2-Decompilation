#include "common.h"
struct Q { char pad[4]; u16 hu4; s16 h6; };
struct S { char pad[0x24]; void* p24; char pad2[0xC]; Q* p34; };
extern "C" void func_005F4410(void* p);
extern "C" void func_005F4340(void* p);
extern "C" void func_001FAAF0(S* s) {
    if (s->p24 != 0) {
        func_005F4410(s->p24);
        Q* q = s->p34;
        if (q->h6 > 0 && q->hu4 != 0) q->h6 = q->h6 + 1;
        if (s->p24 != 0) {
            func_005F4340(s->p24);
            s->p24 = 0;
        }
    }
}
