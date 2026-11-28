#include "common.h"
extern "C" void func_003BFAE0(u8* self) {
    for (u32 i = 0; i < 16; i++) {
        *(s32*)(self + 0x210 + 4 * i) = 0;
    }
}
