#include "common.h"
class RC36 { public: virtual void v0(); virtual void v1(); s32 rc; };
struct Hd36 { u32 flags; f32 val; };
struct S36A { char pad[0x40]; Hd36 h; char pad2[0x80-0x48]; s32 hnd; };
extern "C" RC36* func_0013EB80(s32, s32, s32);
static inline RC36* P(f32* v) { return *(RC36**)v; }
static inline void inc(f32* v) { P(v)->rc++; }
static inline void dec(f32* v) { RC36* p = P(v); if (--p->rc == 0) p->v1(); }
extern "C" s32 sq_throwerror(S36A* self, s32 a1) {
    Hd36 t;
    RC36* p = func_0013EB80(self->hnd, a1, -1);
    *(RC36**)&t.val = p;
    t.flags = 0x08000010;
    if (t.flags & 0x08000000) inc(&t.val);
    f32 oldv = self->h.val;
    u32 oldf = self->h.flags;
    self->h.val = t.val;
    self->h.flags = t.flags;
    if (t.flags & 0x08000000) inc(&self->h.val);
    if (oldf & 0x08000000) dec(&oldv);
    if (t.flags & 0x08000000) dec(&t.val);
    return -1;
}
/* sq_throwerror was func_0011AB80 (address 0x0011AB80); evidence: analysis/naming/names.csv */
