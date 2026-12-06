#include "common.h"
extern "C" u8 D_0084B2D0[];
extern "C" u8 D_0084B2E8[];
extern "C" u8 D_0084B310[];
extern "C" u8 D_0084B320[];
struct VT { void (*manager)(void* a, void* b, s32 op); };
struct Fn {
    VT* vt;
    u8 functor[0x10];
    void clear() {
        if (vt) {
            if (vt->manager) vt->manager(functor, functor, 1);
            vt = 0;
        }
    }
};
static inline void dfn(Fn* f) { if (f) f->clear(); }
struct Pair { Fn a; Fn b; };
static inline void dpair(Pair* p) { if (p) { dfn(&p->b); dfn(&p->a); } }
struct S {
    void* vt0;
    u8 p4[0xE4 - 4];
    void* vtE4;
    u8 pE8[0x160 - 0xE8];
    void* vt160;
    u8 p164[0x1D0 - 0x164];
    void* vt1D0;
    u8 p1D4[0x1F0 - 0x1D4];
    u8 m1F0[0x228 - 0x1F0];
    Pair m228;
};
extern "C" void func_0015EA20(S* s);
extern "C" void func_0029BB80(void* p, s32 f);
extern "C" void NNTexList_Destruct(void* p, s32 f);
extern "C" void CSonicMotionExtend_Destruct(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" S* CSonicAnimation_Destruct(S* s, s16 flag) {
    if (s) {
        s->vt0 = D_0084B2D0;
        s->vtE4 = D_0084B2E8;
        s->vt160 = D_0084B310;
        s->vt1D0 = D_0084B320;
        func_0015EA20(s);
        dpair(&s->m228);
        func_0029BB80(s->m1F0, -1);
        NNTexList_Destruct(&s->vt1D0, 0);
        CSonicMotionExtend_Destruct(s, 0);
        if (flag > 0) func_000D6BF0(s);
    }
    return s;
}
/* CSonicAnimation_Destruct was func_0015E710 (address 0x0015E710); evidence: analysis/naming/names.csv */
