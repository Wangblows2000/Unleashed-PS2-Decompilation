#include "common.h"
extern "C" char D_00857830[];
extern "C" void func_000D2760(void*, s32);
extern "C" void DisplayerBase_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" void TObject_Destruct(void*, s32);
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void*, s32);
extern "C" void func_00222E30(void*, s32);
extern "C" void func_003DBE50(void*, s32);
extern "C" void func_00539630(void*, void*);
extern "C" void func_003F39B0();
struct R3F38A0 { char pad[4]; u16 h4; };
struct S3F38A0 {
    char pad0[0x1C];
    void* vt1C;
    char m20[0x10];
    char m30[0x2C];
    char m5C[0x10];
    R3F38A0* p6C;
    char m70[0x18];
    R3F38A0* p88;
    char pad8C[0xCC - 0x8C];
    char mCC[0x2C];
    char mF8[0xC];
    void* p104;
};
static inline void Rel3F38A0(void*& p) {
    if (p) {
        func_00539630(p, (void*)func_003F39B0);
        p = 0;
    }
}
extern "C" S3F38A0* TChipTalk_Destruct(S3F38A0* self, s16 flag) {
    if (self) {
        self->vt1C = D_00857830;
        if (self->p88) {
            self->p88->h4 |= 1;
        }
        self->p88 = 0;
        if (self->p6C) {
            self->p6C->h4 |= 1;
        }
        self->p6C = 0;
        if (self->p104) {
            Rel3F38A0(self->p104);
        }
        self->p104 = 0;
        func_000D2760(self->mF8, -1);
        func_000D2760(self->mCC, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self->m70, -1);
        func_003DBE50(self->m5C, -1);
        DisplayerBase_Destruct(self->m30, -1);
        func_00222E30(self->m20, -1);
        TObject_Destruct(self, 0);
        if (flag > 0) {
            func_000D6BF0(self);
        }
    }
    return self;
}
/* TChipTalk_Destruct was func_003F38A0 (address 0x003F38A0); evidence: analysis/naming/names.csv */
