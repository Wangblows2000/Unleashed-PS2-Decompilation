#include "common.h"
extern "C" void func_000D2760(void* p, s32 f);
extern "C" void DisplayerBase_Destruct(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000D6C10(void* p);
extern "C" void TObject_Destruct(void* p, s32 f);
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void* p, s32 f);
extern "C" void func_00222E30(void* p, s32 f);
extern "C" u8 D_00859900[];
struct Ref_0044EF70 { u32 unk0; u16 flags; };
struct TItemGet_0044EF70 {
    u8 pad0[0x1C];
    void* vptr;
    u8 m20[0x10];
    u8 m30[0x2C];
    u8 m5C[0x3C];
    void* p98;
    u8 pad9C[8];
    u8 mA4[0x18];
    u8 mBC[0xC];
    u8 mC8[0xC];
    u8 mD4[0x18];
    u8 mEC[0xC];
    u8 mF8[0xC];
    Ref_0044EF70* p104;
    u8 pad108[4];
    Ref_0044EF70* p10C;
};
static inline void freeP(void** pp) {
    if (*pp) {
        func_000D6C10(*pp);
        *pp = 0;
    }
}
static inline void releaseRef(Ref_0044EF70** pp) {
    if (*pp) {
        (*pp)->flags |= 1;
    }
    *pp = 0;
}
extern "C" TItemGet_0044EF70* TItemGet_Destruct(TItemGet_0044EF70* self, s32 flags) {
    if (self) {
        *(void**)&self->vptr = D_00859900;
        if (self->p98) {
            freeP(&self->p98);
        }
        self->p98 = 0;
        releaseRef(&self->p104);
        releaseRef(&self->p10C);
        func_000D2760(self->mF8, -1);
        func_000D2760(self->mEC, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self->mD4, -1);
        func_000D2760(self->mC8, -1);
        func_000D2760(self->mBC, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self->mA4, -1);
        DisplayerBase_Destruct(self->m5C, -1);
        DisplayerBase_Destruct(self->m30, -1);
        func_00222E30(self->m20, -1);
        TObject_Destruct(self, 0);
        if ((s16)flags > 0) {
            func_000D6BF0(self);
        }
    }
    return self;
}
/* TItemGet_Destruct was func_0044EF70 (address 0x0044EF70); evidence: analysis/naming/names.csv */
