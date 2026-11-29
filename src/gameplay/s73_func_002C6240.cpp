#include "common.h"
extern "C" s32 func_00698220(s32 a, s32 b);
extern "C" s32 func_00698560(s32 a, s32 b);
extern "C" s32 func_006983A0(s32 a);
extern "C" s32 func_002C6240(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 id = (u8)(a0 + 1);
    if (func_00698220(id, a2) < 0) return -1;
    s32 v = (a3 * 127) / 100;
    if (v < 0) v = 0;
    else if (v > 127) v = 127;
    if (func_00698560(id, v) < 0) return -1;
    if (func_006983A0(id) < 0) return -1;
    return (u8)id;
}
