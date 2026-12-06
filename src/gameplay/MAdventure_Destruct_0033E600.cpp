#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct M { s32 w0; s32 w4; s32 w8; };
extern "C" M* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" u8 D_00874A00[];
extern "C" u8 D_00886A20[];
extern "C" u8 D_00854870[];
extern "C" u8 D_008548C0[];
extern "C" s32 D_0087C32C[];
extern "C" s32 D_0087C334[];
extern "C" void* D_00872F48;
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void func_002C4C20(s32);
extern "C" void func_002C1FC0(s32, s32, s32);
extern "C" void func_0033D180(s32, s32);
extern "C" void func_000D91A0(void*, s32);
extern "C" void func_001ECED0(void*);
extern "C" void func_002A6A30();
extern "C" void func_001FF550();
extern "C" void CMessageActor_Destruct(void*, s32);
extern "C" void MObjectSq_DeletingDestruct(void*, s32);
extern "C" void func_000D6BF0(void*);
inline M* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            __register_global_object(D_00874A00, (void*)func_002C2570, D_00886A20);
            D_00872C2C = 1;
        }
        D_00873264 = (M*)D_00874A00;
    }
    return D_00873264;
}
struct S {
    void* vt;
    char pad4[0xC - 0x4];
    char mC[0x34 - 0xC];
    void* vt34;
    s32 m38;
};
extern "C" S* MAdventure_Destruct(S* self, s16 flag) {
    if (self) {
        self->vt = D_00854870;
        self->vt34 = D_008548C0;
        if (inst()->w4) func_002C4C20(inst()->w4);
        if (inst()->w8) func_002C1FC0(inst()->w8, 9, 0);
        func_0033D180(self->m38, 1);
        func_000D91A0(self, 0x3C);
        D_0087C32C[0] = D_0087C334[0];
        func_001ECED0(D_00872F48);
        func_002A6A30();
        func_001FF550();
        CMessageActor_Destruct(self->mC, 0);
        MObjectSq_DeletingDestruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* MAdventure_Destruct was func_0033E600 (address 0x0033E600); evidence: analysis/naming/names.csv */
