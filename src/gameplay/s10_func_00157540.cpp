#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { int flags; union { f32 f; R* p; } u; };
struct T { char pad[0x18]; E* arr; char pad2[0x30-0x1C]; int n; };
extern "C" int D_00872DC0;
extern "C" f32 D_00872DC4;
extern "C" void func_00157540(T* t) {
    int i = --t->n;
    E* e = (E*)((char*)t->arr + (i << 3));
    f32 of = e->u.f;
    int old = e->flags;
    e->u.f = D_00872DC4;
    int nfl = D_00872DC0;
    e->flags = nfl;
    if (nfl & 0x8000000) e->u.p->rc++;
    if (old & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
}
