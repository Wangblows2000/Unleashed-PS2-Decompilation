#include "common.h"
extern "C" void TObject_Construct(void* t);
extern "C" void DisplayerBase_Construct2(void* t);
extern "C" void NNTexList_Construct(void* t);
extern "C" void func_0020EDC0(void* t);
extern "C" void CStageChip_Initialize(void* t, int a, int b, int c, int d, int e);
extern "C" void func_000DA920(void* t, int a, int b, int c, int d, int e);
extern "C" u8 D_0084B070[];
extern s32 D_00870A5C;
extern char* D_00872D94;
extern "C" char* CStageChip_Construct2(char* t, int a1, int a2, int a3, int a4, int a5, int a6, int a7) {
    TObject_Construct(t);
    *(void**)(t + 0x1C) = D_0084B070;
    *(s16*)(t + 0x34) = 0;
    *(s32*)(t + 0x40) = -1;
    DisplayerBase_Construct2(t + 0x74);
    DisplayerBase_Construct2(t + 0xA0);
    DisplayerBase_Construct2(t + 0xCC);
    NNTexList_Construct(t + 0xF8);
    func_0020EDC0(t + 0x110);
    *(s32*)(t + 0x194) = 1;
    *(s32*)t = D_00870A5C;
    CStageChip_Initialize(t, a2, a3, a4, a5, a6);
    func_000DA920(t + 0xF8, *(s32*)(t + 0x68), a5, *(s32*)(D_00872D94 + 0x694), *(s32*)(D_00872D94 + 0x698), a7);
    *(s32*)(t + 0x190) = 1;
    return t;
}
/* CStageChip_Construct2 was func_001127D0 (address 0x001127D0); evidence: analysis/naming/names.csv */
