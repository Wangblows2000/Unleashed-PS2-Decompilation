#include "common.h"
extern "C" u8 D_00874500[];
extern "C" u8 D_00874C10[];
extern "C" s8 D_00872C04;
extern "C" u8* D_00872C08;
extern "C" s8 D_00872C14;
extern "C" s8 D_00872C18;
extern "C" s8 D_00872C20;
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" s32 func_000D50B0();
static inline u8* inst() {
    if (D_00872C08 == 0) {
        if (D_00872C04 == 0) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00874C10);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}
extern "C" s32 func_000D06B0(s32) {
    if (*(s8*)(inst() + 0x18) != 0 || D_00872C18 != 0) return 0;
    if (func_000D50B0() > 0) return 0;
    return D_00872C14 | D_00872C20;
}
