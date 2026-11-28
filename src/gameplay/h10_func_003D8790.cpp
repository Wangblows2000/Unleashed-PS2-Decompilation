#include "common.h"
extern "C" void func_003D8790(u8* self, s32 flag) {
    if (flag != 0) {
        *(s32*)(self + 8) = *(s32*)(self + 8) | 2;
    } else {
        *(s32*)(self + 8) = *(s32*)(self + 8) & ~2;
    }
}
