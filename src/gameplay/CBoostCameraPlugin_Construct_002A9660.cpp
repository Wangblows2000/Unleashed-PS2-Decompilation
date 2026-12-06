#include "common.h"
extern "C" void func_00168BD0(void*);
extern "C" void func_001F94C0(void*);
extern "C" void CStateMachineBase_Construct(void*);
extern "C" u8 D_008526F0[];
extern "C" u8 D_008526D0[];
extern "C" u8 D_00852690[];
extern "C" u8 D_008526B0[];
extern "C" u8 D_0084A2C0[];
extern "C" void* CBoostCameraPlugin_Construct(char* p) {
    func_00168BD0(p);
    *(void**)p = D_008526F0;
    *(void**)p = D_008526D0;
    *(void**)p = D_00852690;
    *(int*)(p + 0x14) = 0;
    *(void**)(p + 0x2C) = D_0084A2C0;
    func_001F94C0(p + 0x20);
    char* s0 = p + 0x3C;
    CStateMachineBase_Construct(s0);
    *(void**)s0 = D_008526B0;
    return p;
}
/* CBoostCameraPlugin_Construct was func_002A9660 (address 0x002A9660); evidence: analysis/naming/names.csv */
