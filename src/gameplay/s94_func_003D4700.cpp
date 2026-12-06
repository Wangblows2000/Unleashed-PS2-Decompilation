#include "common.h"
struct S94W { char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 x); };
extern "C" {
void TMainTask_Construct(void* p);
void func_00539F80(void* p, void* a, void* b);
void TMainTask_Destruct();
void func_000E5460(void* p);
}
extern u8 D_00877120[]; extern u8 D_008913A0[];
extern S94W* D_00872CD8;
extern s8 D_00872C48;
struct S94A { char pad[8]; s32 f8; };
extern "C" void func_003D4700(S94A* self) {
    if (self->f8 != 3) self->f8 = 3;
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008913A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = (S94W*)D_00877120;
    }
    D_00872CD8->v3(1.0f);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008913A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = (S94W*)D_00877120;
    }
    func_000E5460(D_00872CD8);
}
