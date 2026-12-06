#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Cp { u32 d[12]; };
extern "C" u8 D_00859CD0[];
extern "C" u8 D_00859D00[];
extern S509 D_00877120;
extern W19B D_00897D50;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void* GimCommonDecoration_Construct(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00897D50);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00859CD0;
    *(void**)(t + 0x48) = D_00859D00;
    *(Cp*)(t + 0x170) = *(Cp*)s;
    NNModel_Construct(t + 0x1A0);
    NNTexList_Construct(t + 0x1C0);
    return t;
}
/* GimCommonDecoration_Construct was func_00461260 (address 0x00461260); evidence: analysis/naming/names.csv */
