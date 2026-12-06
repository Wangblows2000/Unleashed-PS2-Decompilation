#include "common.h"
extern "C" s32 D_00873E48;
extern "C" s32 func_00528330(char* p) {
    s32 n = 0x10;
    s32 big = D_00873E48;
    if (big == 1) {
        n = 0x40;
        n += 0x20;
    } else {
        n += 4;
    }
    return ((n + 0x3F) & -0x40) + *(s32*)(p + 0x3C);
}
