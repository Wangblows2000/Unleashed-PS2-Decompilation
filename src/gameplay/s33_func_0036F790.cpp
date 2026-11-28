#include "common.h"
extern "C" char* func_00420340();
extern "C" void func_0036F790(char* self, u8 b) {
    if (b == 0) {
        s32 k = *(s32*)(func_00420340() + 0x3CC0);
        if (k == 2) return;
        if (k == 1) return;
    }
    *(u8*)(self + 0x10000 - 0x5FF8) = b;
}
