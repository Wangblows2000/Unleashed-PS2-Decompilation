#include "common.h"
extern "C" void func_0028F050(void* a0, s32 a1, void* a2, s32 a3);
extern "C" void func_0028F020(void* a0, u8* a1) {
    s32 v = *(s32*)(a1 + 8);
    if (v >= 0) {
        func_0028F050(a0, v, a1, 0);
    }
}
