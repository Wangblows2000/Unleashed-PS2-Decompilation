#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Blk { u32 d[15]; };
extern "C" u8 D_008576D0[];
extern "C" u8 D_00857700[];
extern S509 D_00877120;
extern W19B D_00891510;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_002F3960(void*);
extern "C" void* GimCommonItemBox_Construct(char* t, Blk* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891510);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)a, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_008576D0;
    *(void**)(t + 0x48) = D_00857700;
    *(Blk*)(t + 0x170) = *a;
    NNModel_Construct(t + 0x1AC);
    NNTexList_Construct(t + 0x1CC);
    *(u8*)(t + 0x1E4) = 0;
    *(u8*)(t + 0x1E5) = 0;
    *(s16*)(t + 0x1E6) = 0;
    *(int*)(t + 0x1E8) = 0;
    func_002F3960(t + 0x1EC);
    if (*(u32*)(t + 0x1A0) >= 10) *(u32*)(t + 0x1A0) = 0;
    return t;
}
/* GimCommonItemBox_Construct was func_003EEB20 (address 0x003EEB20); evidence: analysis/naming/names.csv */
