#include "common.h"
struct W19M { u32 d[8]; };
struct W19B { u32 d[4]; };
extern W19M D_00877120;
extern W19B D_00886940;
extern W19M* D_00872CD8;
extern s8 D_00872C48;
extern "C" u8 D_00854540[];
extern "C" u8 D_00854570[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void TMainTask_Construct(W19M* m);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(W19M* m, int a);
extern "C" void Gimmick_Construct2(void* t, void* s, int a);
extern "C" void NNModel_Construct(void* t);
extern "C" void NNTexList_Construct(void* t);
extern "C" void func_003D8560(void* t);
extern "C" void func_001F9760(void* d, void* s);
struct Q { int d[17]; };
extern "C" void* GimSonicJumpStand_Construct(char* t, Q* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00886940);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00854540;
    *(void**)(t + 0x48) = D_00854570;
    *(Q*)(t + 0x170) = *s;
    NNModel_Construct(t + 0x1B4);
    NNTexList_Construct(t + 0x1D4);
    func_003D8560(t + 0x1EC);
    *(void**)(t + 0x20C) = D_0084A2C0;
    func_001F9760(t + 0x200, D_007C2DD0);
    *(void**)(t + 0x21C) = D_0084A2C0;
    func_001F9760(t + 0x210, D_007C2DD0);
    t[0x220] = 0;
    return t;
}
/* GimSonicJumpStand_Construct was func_0032DAE0 (address 0x0032DAE0); evidence: analysis/naming/names.csv */
