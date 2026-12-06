#include "common.h"
struct RB { virtual ~RB(); virtual void Release(); };
struct RC : RB { u32 ref; };
struct Obj { u32 type; RC* p; };
struct Ent { Obj key; Obj val; u32 x; };
struct T { void* vt; u32 f4; char pad[0xC]; char* f14; char pad2[0x8]; Ent* f20; s32 f24; };
extern "C" u8 D_0084B200[];
extern "C" u8 D_0084B1B0[];
extern "C" u8 D_0084B0A0[];
extern "C" void func_0013EF10(void*, s32);
extern "C" void func_00149EA0(char*, void*);
extern "C" void __dla__FPv_thunk(void*, s32);
extern "C" void SQRefCounted_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
static inline void rel(Obj* o) {
    if (o) {
        if (o->type & 0x08000000) {
            if (--o->p->ref == 0) o->p->Release();
        }
    }
}
extern "C" T* SQCollectable_Destruct3(T* self, s16 flag) {
    if (self) {
        self->vt = D_0084B200;
        func_0013EF10(self, 0);
        if (!(self->f4 & 0x80000000)) func_00149EA0(self->f14 + 0x3C, self);
        for (s32 i = 0; i < self->f24; i++) {
            Ent* e = &self->f20[i];
            if (e) { rel(&e->val); rel(&e->key); }
        }
        __dla__FPv_thunk(self->f20, self->f24 * sizeof(Ent));
        if (self) {
            self->vt = D_0084B1B0;
            if (self) {
                self->vt = D_0084B0A0;
                SQRefCounted_Destruct(self, 0);
            }
        }
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* SQCollectable_Destruct3 was func_00121AA0 (address 0x00121AA0); evidence: analysis/naming/names.csv */
