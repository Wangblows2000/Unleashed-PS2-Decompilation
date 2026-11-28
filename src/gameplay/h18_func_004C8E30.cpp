#include "common.h"
extern "C" void func_004C8E30(u8* self) {
    for (u32 i = 0; i < *(u32*)(self + 0x19C); i++) {
        u8* p = *(u8**)(self + 0x1B0 + i * 4);
        if (p != 0) {
            *(u16*)(p + 4) = *(u16*)(p + 4) | 1;
            *(void**)(self + 0x1B0 + i * 4) = 0;
        }
    }
}
