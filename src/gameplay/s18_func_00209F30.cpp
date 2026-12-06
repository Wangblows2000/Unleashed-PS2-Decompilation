#include "common.h"
extern "C" u8 D_0084B4B0[]; extern "C" u8 D_0084BD20[]; extern "C" u8 D_0084FE50[];
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" void func_00176C80(void*, s32);
extern "C" void* func_00209F30(char* p) {
    CStateMachineBase_CStateBase_Construct(p);
    *(void**)p = D_0084B4B0;
    *(void**)p = D_0084BD20;
    *(s64*)(p + 0x60) = 0;
    *(void**)p = D_0084FE50;
    *(s32*)(p + 0x68) = 0;
    *(s32*)(p + 0x6C) = 0;
    *(u8*)(p + 0x70) = 0;
    func_00176C80(p, 5);
    func_00176C80(p, 10);
    return p;
}
