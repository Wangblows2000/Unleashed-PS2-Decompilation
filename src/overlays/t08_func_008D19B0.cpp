#include "common.h"
extern "C" void func_008D19B0(u8* self, s32 i) {
    if (i == 0) {
        *(u8*)(self + 0xA20) = 0;
        *(s32*)(self + 0xD8C) = 0;
    } else {
        *(u8*)(self + 0xA20) = 1;
        *(s32*)(self + 0xD8C) = *(s32*)(*(u8**)(self + 0xA78) + 0x28) + i * 4;
    }
}
