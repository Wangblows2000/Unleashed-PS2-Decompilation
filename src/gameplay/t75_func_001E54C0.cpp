#include "common.h"
extern "C" char D_007BDE88[];
extern "C" char D_007BDE90[];
extern "C" char D_007BDE98[];
extern "C" char D_007BDEA0[];
extern "C" s32 D_00872F48;
extern "C" void func_001E5600(void* self, s32 b);
extern "C" void* func_001ED970(s32 a);
extern "C" void CsdDisp_HandleEvent(void* p, char* a, char* b);
extern "C" void func_001E54C0(char* self, s32 v, s32 mode, s32 b) {
    func_001E5600(self, b);
    switch (mode) {
    case 0:
        CsdDisp_HandleEvent(func_001ED970(D_00872F48), D_007BDE88, D_007BDE90);
        break;
    case 1:
        CsdDisp_HandleEvent(func_001ED970(D_00872F48), D_007BDE88, D_007BDE98);
        break;
    case 2:
        CsdDisp_HandleEvent(func_001ED970(D_00872F48), D_007BDE88, D_007BDEA0);
        break;
    }
    *(s32*)(self + 0x1124) = v;
}
