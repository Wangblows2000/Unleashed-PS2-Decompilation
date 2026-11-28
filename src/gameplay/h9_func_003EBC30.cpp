#include "common.h"
extern "C" u8* func_003EBC30(u8* a0) {
    *(s32*)(a0 + 0x0) = 0;
    *(s32*)(a0 + 0x4) = 0;
    *(s32*)(a0 + 0x8) = 0;
    for (s32 i = 0; i < 8; i++) {
        *(s32*)(a0 + 0x3C + i * 4) = -1;
        *(u8*)(a0 + 0x34 + i) = 0;
    }
    return a0;
}
