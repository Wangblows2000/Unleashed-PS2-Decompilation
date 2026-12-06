#include "common.h"
extern "C" {
void func_000E1670(void* p);
void TMainTask_Construct(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();void TMainTask_Destruct();
void func_000E1A70(void* p, f32 v);
void func_000E5140(void* p, f32 v);
s32 func_0027B030(void* self, f32 v);
void func_000D9250(void* a, int b);
}
extern u8 D_00874C40[]; extern u8 D_00881290[]; extern u8 D_008812B0[];
extern u8 D_00877120[];
extern void* D_00872CC0;
extern void* D_00872CD8;
extern s8 D_00872C34;
extern s8 D_00872C48;
extern f32 D_008709A8;
extern "C" s32 func_0027A9E0(void* self) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00881290);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    func_000E1A70(D_00872CC0, D_008709A8);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008812B0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_000E5140(D_00872CD8, D_008709A8);
    if ((s8)func_0027B030(self, D_008709A8) >= 2) {
        func_000D9250(*(void**)self, 0xC);
        return 2;
    }
    return 0;
}
