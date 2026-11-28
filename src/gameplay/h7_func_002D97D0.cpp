#include "common.h"
extern "C" s32 func_002D97D0(u32* a0) {
    s32 i = 0;
    while (i < 2) {
        u8* p = (u8*)a0[i + 1];
        if (*p == 1) {
            return 1;
        }
        i++;
    }
    return 0;
}
