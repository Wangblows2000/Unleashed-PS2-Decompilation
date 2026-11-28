#include "common.h"
extern "C" void func_004CD470(u8* self) {
    for (s32 i = 0; i < 0x80; i++) {
        *(s32*)(self + 0x1AC + i * 4) = 0;
    }
    *(s32*)(self + 0x3AC) = 1;
}
