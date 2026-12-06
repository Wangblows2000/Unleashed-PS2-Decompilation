#include "common.h"
struct RB { virtual void v0(); virtual void destroy(); };
struct RefObj : RB { int ref; };
struct Val { u32 flags; RefObj* obj; };
struct Pair { Val a; Val b; };
static inline void dVal(Val* v) {
    if (v) { if (v->flags & 0x08000000) { if (--v->obj->ref == 0) v->obj->destroy(); } }
}
static inline void dPair(Pair* p) {
    if (p) { dVal(&p->b); dVal(&p->a); }
}
struct VecV { Val* p; u32 n; u32 cap; };
struct VecP { Pair* p; u32 n; u32 cap; };
class V36 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
struct S { void* vp; u32 f4; char pad8[0x14 - 8]; char* f14; char pad18[0x20 - 0x18]; VecP v20; VecP v2C; VecV v38; Val v44; };
extern "C" u8 D_0084B0E0[];
extern "C" u8 D_0084B0A0[];
extern "C" void func_00149EA0(char*, void*);
extern "C" void __dla__FPv_thunk(void*, u32);
extern "C" void SQRefCounted_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
#define DVEC(name, fn, sz) \
        if (&self->name) { \
            if (self->name.cap) { \
                for (u32 i = 0; i < self->name.n; i++) fn(&self->name.p[i]); \
                __dla__FPv_thunk(self->name.p, self->name.cap * sz); \
            } \
        }
extern "C" S* SQCollectable_Destruct4(S* self, s16 flag) {
    if (self) {
        self->vp = D_0084B0E0;
        if (!(self->f4 & 0x80000000)) func_00149EA0(self->f14 + 0x3C, self);
        ((V36*)self)->v3();
        dVal(&self->v44);
        DVEC(v38, dVal, 8)
        DVEC(v2C, dPair, 16)
        DVEC(v20, dPair, 16)
        if (self) {
            self->vp = D_0084B0A0;
            SQRefCounted_Destruct(self, 0);
        }
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* SQCollectable_Destruct4 was func_00121CA0 (address 0x00121CA0); evidence: analysis/naming/names.csv */
