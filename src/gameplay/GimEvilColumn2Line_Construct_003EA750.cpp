#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Blk { u32 d[19]; };
extern "C" u8 D_008574F0[];
extern "C" u8 D_00857520[];
extern "C" u8 D_00857470[];
extern "C" u8 D_008574A0[];
extern "C" void MoveLineSystem_Construct(void*);
extern S509 D_00877120;
extern W19B D_008914D0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNModel_Destruct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNTexList_Destruct(void*);
extern "C" void __construct_array(void*, void (*)(void*), void (*)(void*), int, int);
extern "C" void* GimEvilColumn2Line_Construct(char* t, Blk* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008914D0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)a, func_000E5540(D_00872CD8, 5));
    *(void**)(t + 0x1C) = D_008574F0;
    *(void**)(t + 0x48) = D_00857520;
    *(Blk*)(t + 0x170) = *a;
    __construct_array(t + 0x1BC, NNModel_Construct, NNModel_Destruct, 0x20, 3);
    __construct_array(t + 0x21C, NNTexList_Construct, NNTexList_Destruct, 0x18, 3);
    *(int*)(t + 0x264) = 0;
    *(int*)(t + 0x268) = 0;
    *(void**)(t + 0x1C) = D_00857470;
    *(void**)(t + 0x48) = D_008574A0;
    MoveLineSystem_Construct(t + 0x270);
    return t;
}
/* GimEvilColumn2Line_Construct was func_003EA750 (address 0x003EA750); evidence: analysis/naming/names.csv */
