#include "common.h"
// Table iteration (TENTATIVE): finds the next used slot from the start index, copies its value and key out.
class R { public: virtual void v0(); virtual void v1(); int rc; };
union U { f32 f; R* p; };
struct E { int flags; U u; };
struct El { E k; E v; int next; };
struct T { char pad[0x20]; El* els; int n; };
extern "C" int func_0013ECD0(void* key);
inline void T102Assign(E* d, const E* s) {
    U old = d->u;
    int of = d->flags;
    d->u.f = s->u.f;
    d->flags = s->flags;
    if (d->flags & 0x8000000) d->u.p->rc++;
    if (of & 0x8000000) {
        if (--old.p->rc == 0) old.p->v1();
    }
}
extern "C" int func_0014BD40(T* self, int raw, void* key, E* outK, E* outV) {
    for (int i = func_0013ECD0(key); i < self->n; i++) {
        El* el = &self->els[i];
        if (el->v.flags == 0x1000001) continue;
        T102Assign(outK, &el->v);
        T102Assign(outV, raw ? &el->k : (el->k.flags != 0x08010000 ? &el->k : (E*)((char*)el->k.u.p + 0xC)));
        return i + 1;
    }
    return -1;
}
