#include "common.h"
extern "C" void* D_00873380;
extern "C" void* func_004F73E0();
extern "C" s32 func_0034E240(void*, s32);
extern "C" s32 func_0034E1E0(void*, s32);
extern "C" s32 func_0034E1B0(void*);
extern "C" s32 func_0034E1A0(void*);
extern "C" void func_004F7630(void*, s32, s32, s32);
extern "C" void func_004FDC90(void*, s32, s32);
extern "C" void func_004FDCE0(void*);
extern "C" s32 func_004FC6F0(void* s, s32 a) {
    if (!func_004F73E0()) return -100;
    void* p = func_004F73E0();
    s32 x = func_0034E240(D_00873380, a);
    s32 y = func_0034E1E0(D_00873380, a);
    func_004F7630(p, x, 0x5488, y);
    func_004FDC90(s, a, 4);
    func_004FDCE0(s);
    return 0;
}
