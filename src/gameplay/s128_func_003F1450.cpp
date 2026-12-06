#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Blk { u32 d[14]; };
extern "C" u8 D_00857770[];
extern "C" u8 D_008577A0[];
extern S509 D_00877120;
extern W19B D_00891540;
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
extern "C" void NNMotion_Construct(void*);
extern "C" void* GimCommonSwitch_Construct(char* t, Blk* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891540);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)a, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00857770;
    *(void**)(t + 0x48) = D_008577A0;
    *(Blk*)(t + 0x170) = *a;
    __construct_array(t + 0x1A8, NNModel_Construct, NNModel_Destruct, 0x20, 2);
    __construct_array(t + 0x1E8, NNTexList_Construct, NNTexList_Destruct, 0x18, 2);
    NNMotion_Construct(t + 0x218);
    *(int*)(t + 0x240) = 0;
    *(u8*)(t + 0x244) = 0;
    *(u8*)(t + 0x245) = 0;
    *(int*)(t + 0x248) = 0;
    *(int*)(t + 0x24C) = 0;
    *(int*)(t + 0x250) = -1;
    *(int*)(t + 0x254) = -1;
    return t;
}
/* GimCommonSwitch_Construct was func_003F1450 (address 0x003F1450); evidence: analysis/naming/names.csv */
