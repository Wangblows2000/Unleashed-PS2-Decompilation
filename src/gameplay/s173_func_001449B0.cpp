#include "common.h"
class UnkVirt_001449B0 { public: virtual void v0(); virtual void v1(); int rc; };
struct S_001449B0 { char pad[0x18]; UnkVirt_001449B0* p; };
extern "C" void func_001449B0(S_001449B0* s) {
    S_001449B0* q = 0;
    while (q) {
        q = (S_001449B0*)q->p;
        if (q == s) return;
    }
    if (s->p) {
        s->p->rc--;
        if (s->p->rc == 0) s->p->v1();
        s->p = 0;
    }
    s->p = 0;
}
