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
extern "C" s32 func_004FC9D0(void* s, s32 a) {
    if (a < 0 || a >= 6) return -20;
    if (!func_004F73E0()) return -100;
    void* p = func_004F73E0();
    s32 u = func_0034E1B0(D_00873380);
    s32 v = func_0034E1A0(D_00873380);
    func_004F7630(p, u, 0xC, v);
    void* p2 = func_004F73E0();
    s32 x = func_0034E240(D_00873380, a);
    s32 y = func_0034E1E0(D_00873380, a);
    func_004F7630(p2, x, 0x5488, y);
    func_004FDC90(s, a, 2);
    func_004FDCE0(s);
    return 0;
}
