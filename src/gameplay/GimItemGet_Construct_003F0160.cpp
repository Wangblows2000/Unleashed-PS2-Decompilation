#include "common.h"
struct W { u32 d[4]; };
struct S { u32 d[8]; };
extern S* D_00872CD8;
extern s8 D_00872C48;
extern S D_00877120;
extern W D_00891510;
extern "C" u8 D_00857660[];
extern "C" u8 D_00857690[];
extern "C" void TMainTask_Construct(S*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S* m, void (*d)(), W* b);
extern "C" void* func_000E5540(S*, s32);
extern "C" void Gimmick_Construct(void*, void*);
extern "C" void func_003F02F0(void*);
extern "C" u8* GimItemGet_Construct(u8* self) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891510);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct(self, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_00857660;
    *(void**)(self + 0x48) = D_00857690;
    *(s32*)(self + 0x170) = 0;
    *(s32*)(self + 0x174) = -1;
    func_003F02F0(self);
    return self;
}
/* GimItemGet_Construct was func_003F0160 (address 0x003F0160); evidence: analysis/naming/names.csv */
