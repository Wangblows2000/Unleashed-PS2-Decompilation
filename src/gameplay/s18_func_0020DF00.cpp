#include "common.h"
extern "C" u8 D_0084B4B0[]; extern "C" u8 D_0084BD20[]; extern "C" u8 D_008500F0[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_00176C80(void*, s32);
extern "C" void* func_0020DF00(char* p) {
    CStateMachineBase_CStateBase_Construct(p);
    *(void**)p = D_0084B4B0;
    *(void**)p = D_0084BD20;
    *(s64*)(p + 0x60) = 0;
    *(void**)p = D_008500F0;
    func_00176C80(p, 1);
    func_00176C80(p, 3);
    return p;
}
