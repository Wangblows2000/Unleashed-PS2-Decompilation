#include "common.h"
extern "C" void func_003D82F0(u8* self, s32 flag) {
    if (flag != 0) {
        *(u16*)(self + 0x1A) = *(u16*)(self + 0x1A) | 4;
    } else {
        *(u16*)(self + 0x1A) = *(u16*)(self + 0x1A) & 0xFFFB;
    }
}
