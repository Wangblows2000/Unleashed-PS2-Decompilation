#include "common.h"
extern "C" void* func_00545270(char* self, s32 a1);
extern "C" void* func_0025EAF0(char* self, s32 a1) {
    s8 f = *(s8*)(*(u32*)(self + 0x1C) + a1);
    if ((f & 2) != 0) {
        return func_00545270(self, a1);
    }
    char* base = *(char**)(self + 0x10);
    return base + ((a1 * 3) << 4);
}
