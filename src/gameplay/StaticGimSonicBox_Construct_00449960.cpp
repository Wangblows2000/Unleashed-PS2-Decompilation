#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_00897B80[];
extern "C" u8 D_008597A0[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, s32);
extern "C" void TObject_Construct(void*, void*);
extern "C" void func_00449A70(void*);
extern "C" void* StaticGimSonicBox_Construct(void* self) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897B80);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 3));
    *(void**)((char*)self + 0x1C) = D_008597A0;
    func_00449A70(self);
    return self;
}
/* StaticGimSonicBox_Construct was func_00449960 (address 0x00449960); evidence: analysis/naming/names.csv */
