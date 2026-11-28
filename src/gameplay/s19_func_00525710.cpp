#include "common.h"
extern s32 D_00873D94; extern s32 D_00873DA0; extern s32 D_00873D98; extern s32 D_00873D9C; extern u64 D_00873DA8;
extern "C" void func_00525710(s32 a, s32 b, s32 c, s32 d) {
    D_00873DA0 = b; D_00873D94 = a; u64 f = 0; D_00873D98 = c; D_00873D9C = d;
    if (c == 1) f |= 1;
    if ((s64)d == 1) f |= 4;
    D_00873DA8 = f;
}
