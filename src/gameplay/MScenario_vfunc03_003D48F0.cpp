#include "common.h"
struct S94W { char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 x); };
struct S94X { char pad[0x24]; s32 f24; };
extern "C" {
void TMainTask_Construct(void* p);
void func_000D0230(void* p);
void func_00539F80(void* p, void* a, void* b);
void TMainTask_Destruct();
void func_000D02D0();
void func_003D4B00(void* p);
}
extern u8 D_00877120[]; extern u8 D_008913A0[]; extern u8 D_00874500[]; extern u8 D_008913C0[];
extern S94W* D_00872CD8;
extern s8 D_00872C48;
extern S94X* D_00872C08;
extern s8 D_00872C04;
extern f32 D_008709A8;
struct S94A { char pad[8]; s32 f8; s32 fC; };
extern "C" void MScenario_vfunc03(S94A* self) {
    if (self->fC != self->f8) self->f8 = self->fC;
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008913A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = (S94W*)D_00877120;
    }
    D_00872CD8->v3(D_008709A8);
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_008913C0);
            D_00872C04 = 1;
        }
        D_00872C08 = (S94X*)D_00874500;
    }
    D_00872C08->f24 = D_00872C08->f24 + 1;
    func_003D4B00(self);
}
/* MScenario_vfunc03 was func_003D48F0 (address 0x003D48F0); evidence: analysis/naming/names.csv */
