#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_008771D0;
extern S509 D_00877120;
extern W19B D_00891390;
extern W19B D_008913A0;
extern S509* D_00872C64;
extern s8 D_00872C54;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void func_004CA960(void*);
extern "C" void func_00215B80(int);
extern "C" void func_000D2F60(S509*);
extern "C" void func_000D2F90();
extern "C" void DisplayerListArray_Create(S509*);
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000E5300(S509*);
extern "C" void func_000E52F0(S509*, int);
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void MScenario_vfunc00(char* t) {
    func_004CA960(t);
    func_00215B80(0);
    *(int*)(t + 8) = 0;
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_00891390);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    DisplayerListArray_Create(D_00872C64);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008913A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    func_000E5300(D_00872CD8);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008913A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    func_000E52F0(D_00872CD8, 2);
}
/* MScenario_vfunc00 was func_003D44C0 (address 0x003D44C0); evidence: analysis/naming/names.csv */
