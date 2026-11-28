#include "common.h"
extern "C" void func_003C3330(u8* self) {
    for (s32 i = 0; i < 4; i++) {
        s32* slot = (s32*)(self + 0x1D8 + 4 * i);
        u8* p = (u8*)*slot;
        if (p != 0) {
            *(u16*)(p + 4) = *(u16*)(p + 4) | 1;
            *slot = 0;
        }
    }
}
