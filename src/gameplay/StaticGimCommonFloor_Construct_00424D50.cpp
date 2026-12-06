#include "common.h"
extern "C" char D_00872C48;
extern "C" void* D_00872CD8;
extern "C" char D_00877120[];
extern "C" char D_008977B0[];
extern "C" char D_00897800[];
extern "C" char D_00858C80[];
extern "C" void TMainTask_Destruct();
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void TObject_Construct(void*, void*);
extern "C" void func_00424E60(void*);
extern "C" void* StaticGimCommonFloor_Construct(char* self) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897800);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 3));
    *(void**)(self + 0x1C) = D_00858C80;
    func_00424E60(self);
    return self;
}
/* StaticGimCommonFloor_Construct was func_00424D50 (address 0x00424D50); evidence: analysis/naming/names.csv */
