#include "common.h"
extern s32 D_008735EC;
extern "C" s32 func_004043B0(void*, void*);
extern "C" void func_00405D20(s32* a0) {
    if (D_008735EC != 0) {
        if (func_004043B0((void*)D_008735EC, a0) != 0) {
            *a0 = 1;
        } else {
            *a0 = 2;
        }
    }
}
