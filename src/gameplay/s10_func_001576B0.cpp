#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { int flags; union { f32 f; R* p; } u; };
struct T { char pad[0x18]; E* arr; char pad2[0x30-0x1C]; int n; };
extern "C" void SQVM_Push(T* t, E* s) {
    int i = t->n++;
    E* e = (E*)((char*)t->arr + (i << 3));
    f32 of = e->u.f;
    f32 nf = s->u.f;
    int old = e->flags;
    e->u.f = nf;
    int nfl = s->flags;
    e->flags = nfl;
    if (nfl & 0x8000000) e->u.p->rc++;
    if (old & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
}
/* SQVM_Push was func_001576B0 (address 0x001576B0); evidence: analysis/naming/names.csv */
