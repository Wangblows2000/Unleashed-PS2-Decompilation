#include "common.h"
extern "C" void func_0034C980(char* self, s32 a1) {
    if (*(s32*)(self + 0x4) != a1) {
        *(s32*)(self + 0x4) = a1;
        *(u8*)(self + 0x8) = 1;
    }
}
