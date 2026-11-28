#include "common.h"
class O38 { public: virtual void v0(); virtual void v1(); int rc; };
struct H38 {
    u32 flags; O38* p;
    H38() : flags(0x01000001), p(0) {}
    ~H38() { if (flags & 0x08000000) { if (--p->rc == 0) p->v1(); } }
};
struct S38 { char pad[0x24]; H38* arr; s32 n; };
struct C38 { u16 cnt; };
extern "C" void func_0014F640(S38* s, C38* c) {
    for (s32 i = 0; i < c->cnt; i++) {
        s32 k = --s->n;
        H38* e = s->arr + k;
        e->~H38();
    }
}
