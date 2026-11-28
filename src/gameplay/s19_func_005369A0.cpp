#include "common.h"
extern s32 D_00873F48;
extern "C" void func_00537D40(s32, s32, s32, s32);
extern "C" void func_005369A0(s32 a, s32 b, s32 c) {
    if (c < 0x1D) func_00537D40(D_00873F48, (b << 2) + 0x180, a, ((u32)c << 6) >> 4);
}
