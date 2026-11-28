#include "common.h"
extern "C" void func_000D6BF0(u32 a0);
extern "C" void func_002CDF50(u8* self) {
    if (*(u8*)(self + 0x20) != 0) {
        func_000D6BF0(*(u32*)(self + 4));
    }
    *(u8*)(self + 0x20) = 0;
    *(u32*)(self + 4) = 0;
    *(u32*)(self + 8) = 0;
    *(u32*)(self + 0xC) = 0;
    *(u32*)(self + 0x14) = 0;
    *(u32*)(self + 0x10) = 0;
    *(u32*)(self + 0x18) = 0;
    *(u32*)(self + 0x1C) = 0;
}
