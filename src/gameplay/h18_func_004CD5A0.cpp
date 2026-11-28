#include "common.h"
extern "C" void func_004CD5A0(u8* self) {
    for (u32 i = 0; i < *(u32*)(self + 0x19C); i++) {
        u8* p = *(u8**)(self + 0x1AC + i * 4);
        if (p != 0) {
            if ((*(u16*)(p + 4) & 1) != 0) {
                *(void**)(self + 0x1AC + i * 4) = 0;
                *(s32*)(self + 0x3AC) = 1;
            }
        }
    }
}
