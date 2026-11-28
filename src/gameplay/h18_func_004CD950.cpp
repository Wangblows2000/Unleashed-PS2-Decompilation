#include "common.h"
extern "C" void func_004CD950(u8* self) {
    u32 i = 0;
    for (; i < *(u32*)(self + 0x19C); i++) {
        u8* p = *(u8**)(self + 0x1AC + i * 4);
        if (p != 0) {
            *(u16*)(p + 4) = *(u16*)(p + 4) & 0xFFF7;
        }
    }
}
