#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_00858690[];
extern "C" u8 D_008586C0[];
extern S509 D_00877120;
extern W19B D_00892270;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void func_0041B450(void*, int, int, int, int);
extern "C" void* GimTrigger_Construct(char* t, int a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00892270);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, a, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00858690;
    *(void**)(t + 0x48) = D_008586C0;
    func_0041B450(t, 0xFF, 0xFF, 0xFF, 0xFF);
    return t;
}
/* GimTrigger_Construct was func_0041B310 (address 0x0041B310); evidence: analysis/naming/names.csv */
