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
struct Ob { char pad[0x40]; H h; };
struct HH { f32 a; f32 b; };
extern "C" HH* func_00157790(void*, int);
extern "C" HH* func_00157770(void*, int);
extern "C" void* func_0013EB80(void*, int, int);
extern "C" int sq_throwerror(void*, void*);
extern "C" u8 D_007AAAE0[];
extern "C" int sq_setnativeclosurename(char* self, int idx, int a2) {
    HH* r;
    if (idx >= 0) r = func_00157790(self, idx + *(int*)(self + 0x34) - 1);
    else r = func_00157770(self, idx);
    HH l = *r;
    if (*(u32*)&l.a == 0x8000200) {
        Ob* s0 = *(Ob**)&l.b;
        H t; *(RC**)&t.pf = (RC*)func_0013EB80(*(void**)(self + 0x80), a2, -1); t.flags = 0x8000010;
        if (t.flags & 0x8000000) t.ptr()->rc++;
        asg(s0->h, t);
        return 0;
    }
    return sq_throwerror(self, D_007AAAE0);
}
/* sq_setnativeclosurename was func_00118070 (address 0x00118070); evidence: analysis/naming/names.csv */
