#include "common.h"
struct B80 { int w[20]; };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00858BE0[];
extern "C" char D_00858C10[];
extern "C" char D_00897800[];
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void TMainTask_Destruct();
extern "C" int func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_00424D00();
extern "C" char* GimCommonFloor_Construct(char* self, B80* src) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00897800);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 5));
    *(void**)(self + 0x1C) = D_00858BE0;
    *(void**)(self + 0x48) = D_00858C10;
    *(B80*)(self + 0x170) = *src;
    NNModel_Construct(self + 0x1C0);
    NNTexList_Construct(self + 0x1E0);
    for (int i = 0; i < 2; i++) { *(int*)(self + 0x1F8 + i * 8) = -1; *(int*)(self + 0x1FC + i * 8) = -1; }
    func_00424D00();
    return self;
}
/* GimCommonFloor_Construct was func_00425360 (address 0x00425360); evidence: analysis/naming/names.csv */
