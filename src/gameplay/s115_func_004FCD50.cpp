#include "common.h"
extern "C" void* D_00873380;
extern "C" void* func_004F73E0();
extern "C" void* func_0034E180(void*);
extern "C" void func_0034DDE0(void*);
extern "C" void func_004FDC90(void*, s32, s32);
extern "C" void func_004FDCE0(void*);
extern "C" s32 func_004F7930(void*);
extern "C" s32 func_004FCD50(char* s) {
    if (!func_004F73E0()) return -100;
    func_0034DDE0(func_0034E180(D_00873380));
    func_004FDC90(s, 6, 3);
    s32 i = 0;
    do {
        s32 idx = func_004F7930(func_004F73E0());
        if (*(u32*)(s + idx * 0x124 + i * 0x28 + 0x44) & 1) func_004FDC90(s, i, 3);
        i++;
    } while (i < 6);
    func_004FDCE0(s);
    return 0;
}
