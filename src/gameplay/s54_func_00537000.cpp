#include "common.h"
extern void (*D_00873F54)(void*);
extern void* D_00873F58;
extern s32 D_00873F64;
extern "C" s32 func_006732E8(s32 a);
extern "C" s32 func_00537000(s32 a) {
    if (a == 0) {
        s32 s1 = func_006732E8(0xFF00);
        u64 s0 = *(volatile u64*)0x12001000;
        if (s0 & 2) {
            if (D_00873F54) D_00873F54(D_00873F58);
            *(volatile u64*)0x12001000 = 2;
            D_00873F64 = 0;
        }
        if (s0 & 1) {
            *(volatile u64*)0x12001000 = 1;
        }
        func_006732E8(s1);
    }
    asm("sync");
    asm("ei");
    return 0;
}
