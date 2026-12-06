#include "common.h"
class RC36 { public: virtual void v0(); virtual void v1(); s32 rc; };
class L36 { public: virtual void v0(); virtual void v1(); s32 rc; char pad[0x24-0x8]; u32 n; };
struct Hd36 { u32 flags; f32 val; };
struct S36A { char pad[0x1C]; L36* l; char pad2[0x2C-0x20]; Hd36 h[1]; };
extern Hd36 D_00872DC0;
static inline RC36* P(f32* v) { return *(RC36**)v; }
static inline void inc(f32* v) { P(v)->rc++; }
static inline void dec(f32* v) { RC36* p = P(v); if (--p->rc == 0) p->v1(); }
extern "C" void SQInstance_vfunc03(S36A* self) {
    u32 i;
    u32 n = self->l->n;
    if (self->l) {
        self->l->rc--;
        if (self->l->rc == 0) self->l->v1();
        self->l = 0;
    }
    for (i = 0; i < n; i++) {
        u32 of = self->h[i].flags;
        f32 ov = self->h[i].val;
        self->h[i].val = D_00872DC0.val;
        self->h[i].flags = D_00872DC0.flags;
        if (self->h[i].flags & 0x08000000) inc(&self->h[i].val);
        if (of & 0x08000000) dec(&ov);
    }
}
/* SQInstance_vfunc03 was func_001230B0 (address 0x001230B0); evidence: analysis/naming/names.csv */
