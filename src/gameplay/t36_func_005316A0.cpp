#include "common.h"
extern "C" s32 func_0052CA90(s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 func_005239A0(s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 func_005316A0(s32 a, s32 b, s32 c, s32 d, s32 e) {
    if (e & ~2) return func_0052CA90(a, b, c, d, e);
    return func_005239A0(a, b, c, d, e);
}
