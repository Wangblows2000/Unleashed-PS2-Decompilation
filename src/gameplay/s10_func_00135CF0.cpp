#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct Src { int flags; f32 f; };
struct T { char pad[0x40]; int flags; union { f32 f; R* p; } u; };
extern "C" void func_00135CF0(T* t, Src* s) {
    f32 of = t->u.f;
    int old = t->flags;
    f32 nf = s->f;
    t->u.f = nf;
    int nfl = s->flags;
    t->flags = nfl;
    if (nfl & 0x8000000) t->u.p->rc++;
    if (old & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
}
