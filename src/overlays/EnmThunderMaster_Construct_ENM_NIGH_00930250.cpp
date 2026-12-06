#include "common.h"
extern "C" u8 D_00869540[];
extern "C" u8 D_00869570[];
extern "C" u8 D_008695F0[];
extern "C" u8 D_00866548[];
extern "C" s32 D_0097CAA8[];
extern "C" void EnmMaster_Construct_ENM_NIGH(void* p);
extern "C" void CStateMachineBase_Construct(void* p);
extern "C" void func_001F94C0(void* p);
extern "C" void func_0041BBA0(void* p, s32 a, s32 b, s32 c);
extern "C" char* EnmThunderMaster_Construct_ENM_NIGH(char* p) {
    EnmMaster_Construct_ENM_NIGH(p);
    *(void**)(p + 0x1C) = D_00869540;
    *(void**)(p + 0x48) = D_00869570;
    char* m = p + 0xF74;
    *(u8*)(p + 0xF70) = 0;
    CStateMachineBase_Construct(m);
    *(void**)m = D_008695F0;
    *(void**)(p + 0xFDC) = D_00866548;
    func_001F94C0(p + 0xFD0);
    *(s32*)p = D_0097CAA8[0];
    func_0041BBA0(p + 0xA88, 0x11, *(s32*)(p + 0x9D8), 0);
    return p;
}
