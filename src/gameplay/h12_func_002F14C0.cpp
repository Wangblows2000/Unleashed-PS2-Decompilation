#include "common.h"
extern "C" u8* func_002F14C0(u8* p) {
    for (int i = 0; i < 2; i++) {
        *(s32*)(p + i * 16 + 0xC) = 0;
        *(s32*)(p + i * 16 + 0x18) = 0;
    }
    p[0] = 3;
    p[1] = 3;
    p[3] = 0;
    *(s32*)(p + 0x2C) = 0;
    p[4] = 3;
    return p;
}
