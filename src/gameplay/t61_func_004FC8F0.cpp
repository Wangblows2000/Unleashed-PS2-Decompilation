#include "common.h"
extern "C" void* D_00873380;
extern "C" void* func_004F73E0();
extern "C" s32 func_0034E1B0(void* p);
extern "C" s32 func_0034E1A0(void* p);
extern "C" void func_004F7630(void* p, s32 a, s32 b, s32 c);
extern "C" void func_004FDC90(void* s, s32 a, s32 b);
extern "C" void func_004FDCE0(void* s);
extern "C" s32 func_004FC8F0(void* s) {
    if (!func_004F73E0()) return -100;
    void* p = func_004F73E0();
    s32 a = func_0034E1B0(D_00873380);
    func_004F7630(p, a, 0xC, func_0034E1A0(D_00873380));
    func_004FDC90(s, 6, 2);
    func_004FDCE0(s);
    return 0;
}
