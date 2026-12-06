#include "common.h"
class O38 { public: virtual void v0(); virtual void v1(); int rc; };
struct H38 {
    u32 flags; O38* p;
    H38() : flags(0x01000001), p(0) {}
    ~H38() { if (flags & 0x08000000) { if (--p->rc == 0) p->v1(); } }
};
struct S38 { char pad[0x28]; H38* arr; u32 n; };
extern "C" void SQNativeClosure_vfunc03(S38* s) {
    H38 tmp;
    for (u32 i = 0; i < s->n; i++) {
        H38* e = s->arr + i;
        e->~H38();
    }
    s->n = 0;
}
/* SQNativeClosure_vfunc03 was func_00144D00 (address 0x00144D00); evidence: analysis/naming/names.csv */
