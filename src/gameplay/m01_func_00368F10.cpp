#include "common.h"
extern "C" s32 D_007605D8[];
extern "C" s32 D_007605DC[];
extern "C" void func_00368F10(char* p, s32 v) {
    if (v < D_007605D8[0] || v > D_007605DC[0]) return;
    *(s32*)(p + 0xA04C) = v;
}
