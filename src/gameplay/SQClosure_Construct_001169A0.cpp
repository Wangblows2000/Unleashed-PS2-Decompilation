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
extern "C" void func_00149E70(void*, void*);
extern "C" u8 D_0084B1E0[], D_0084B0A0[], D_0084B150[];
struct O { void* vt; int a4, a8, aC, a10; char* a14; int a18, a1C; H h20; int a28, a2C, a30; };
extern "C" O* SQClosure_Construct(O* t, char* s0, RC* a2) {
    t->vt = D_0084B1E0; t->a4 = 0; t->a8 = 0;
    t->vt = D_0084B0A0;
    t->vt = D_0084B150;
    t->a18 = 0x1000001; t->a1C = 0;
    t->h20.flags = 0x1000001; t->h20.pf = 0;
    t->a28 = 0; t->a2C = 0; t->a30 = 0;
    {
    H h; h.flags = 0x8002000; *(RC**)&h.pf = a2;
    if (h.flags & 0x8000000) a2->rc++;
    asg(t->h20, h);
    }
    t->aC = 0; t->a10 = 0; t->a14 = s0;
    func_00149E70(s0 + 0x3C, t);
    return t;
}
/* SQClosure_Construct was func_001169A0 (address 0x001169A0); evidence: analysis/naming/names.csv */
