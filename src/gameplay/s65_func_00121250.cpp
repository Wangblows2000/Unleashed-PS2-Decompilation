#include "common.h"
class RC { public: virtual void v0(); virtual void v1(); int rc; };
struct H {
    u32 flags; f32 pf;
    RC* ptr() { return *(RC**)&pf; }
    ~H() { if (flags & 0x8000000) { RC* r = ptr(); if (--r->rc == 0) r->v1(); } }
};
static inline void asg(H& d, const H& s) {
    u32 of = d.flags; f32 op = d.pf;
    d.pf = s.pf; d.flags = s.flags;
    if (d.flags & 0x8000000) d.ptr()->rc++;
    if (of & 0x8000000) { RC* r = *(RC**)&op; if (--r->rc == 0) r->v1(); }
}
struct P { H a; H b; };
extern "C" P* func_00121250(P* t, P* o) {
    t->a.flags = 0x1000001; *(int*)&t->a.pf = 0; t->b.flags = 0x1000001; *(int*)&t->b.pf = 0;
    asg(t->a, o->a);
    asg(t->b, o->b);
    return t;
}
