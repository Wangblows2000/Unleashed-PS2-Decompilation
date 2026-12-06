#include "common.h"
struct W { u32 d[4]; };
struct S { u32 d[8]; };
extern S* D_00872CD8;
extern s8 D_00872C48;
extern S D_00877120;
extern W D_00891510;
extern "C" u8 D_008575F0[];
extern "C" u8 D_00857620[];
extern "C" void TMainTask_Construct(S*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S* m, void (*d)(), W* b);
extern "C" void* func_000E5540(S*, s32);
extern "C" void Gimmick_Construct(void*, void*);
extern "C" void func_000E5580(void*, s32);
extern "C" u8* GimItemResult_Construct(u8* self, s32 a, s32 b) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891510);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct(self, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_008575F0;
    *(void**)(self + 0x48) = D_00857620;
    self[0x170] = 0;
    self[0x171] = 0;
    self[0x172] = a;
    self[0x173] = b;
    func_000E5580(self, 2);
    return self;
}
/* GimItemResult_Construct was func_003F0540 (address 0x003F0540); evidence: analysis/naming/names.csv */
