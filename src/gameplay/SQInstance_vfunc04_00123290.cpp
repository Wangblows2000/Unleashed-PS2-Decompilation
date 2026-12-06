#include "common.h"
class RC36 { public: virtual void v0(); virtual void v1(); s32 rc; };
struct Hd36 { u32 flags; f32 val; };
struct L36 { char pad[0x38]; Hd36* arr; };
struct S36A { char pad[0x1C]; L36* l; };
static inline RC36* P(f32* v) { return *(RC36**)v; }
static inline void inc(f32* v) { P(v)->rc++; }
static inline void dec(f32* v) { RC36* p = P(v); if (--p->rc == 0) p->v1(); }
extern "C" s32 SQInstance_vfunc04(S36A* self, s32 a1, s32 idx, Hd36* out) {
    Hd36* e = self->l->arr + idx;
    if (e->flags != 0x01000001) {
        f32 ov = out->val;
        u32 of = out->flags;
        out->val = e->val;
        out->flags = e->flags;
        if (out->flags & 0x08000000) inc(&out->val);
        if (of & 0x08000000) dec(&ov);
        return 1;
    }
    return 0;
}
/* SQInstance_vfunc04 was func_00123290 (address 0x00123290); evidence: analysis/naming/names.csv */
