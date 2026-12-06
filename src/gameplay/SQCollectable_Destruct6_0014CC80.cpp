#include "common.h"
struct RB { virtual void v0(); virtual void destroy(); };
struct RefObj : RB { int ref; };
struct Val { u32 flags; RefObj* obj; };
static inline void dVal(Val* v) {
    if (v) { if (v->flags & 0x08000000) { if (--v->obj->ref == 0) v->obj->destroy(); } }
}
struct VecV { Val* p; u32 n; u32 cap; };
struct Vec16 { char* p; u32 n; u32 cap; };
class V3c { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
struct S {
    void* vp; u32 f4; char pad8[0x18 - 8];
    VecV v18; VecV v24; char pad30[0x38 - 0x30];
    Val v38; Val v40; Val v48; Val v50; Val v58;
    char* p60; char pad64[4]; s32 n68;
    Vec16 v6C; char pad78[0x80 - 0x78]; char* p80;
};
extern "C" u8 D_0084B220[];
extern "C" u8 D_0084B0A0[];
extern "C" void func_00149EA0(char*, void*);
extern "C" void __dla__FPv_thunk_Forward(char*, s32);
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
extern "C" S* SQCollectable_Destruct6(S* self, s16 flag) {
    if (self) {
        self->vp = D_0084B220;
        ((V3c*)self)->v3();
        __dla__FPv_thunk_Forward(self->p60, self->n68 * 0x34);
        if (!(self->f4 & 0x80000000)) func_00149EA0(self->p80 + 0x3C, self);
        if (&self->v6C) {
            if (self->v6C.cap) __dla__FPv_thunk(self->v6C.p, self->v6C.cap * 16);
        }
        dVal(&self->v58);
        dVal(&self->v50);
        dVal(&self->v48);
        dVal(&self->v40);
        dVal(&self->v38);
        DVEC(v24, dVal, 8)
        DVEC(v18, dVal, 8)
        if (self) {
            self->vp = D_0084B0A0;
            SQRefCounted_Destruct(self, 0);
        }
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* SQCollectable_Destruct6 was func_0014CC80 (address 0x0014CC80); evidence: analysis/naming/names.csv */
