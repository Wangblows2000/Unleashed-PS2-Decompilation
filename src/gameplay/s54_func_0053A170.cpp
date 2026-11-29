#include "common.h"
extern "C" u8* func_0053A170(s8* p, s32* out) {
    s32 b = p[0];
    if ((b & 1) == 0) { *out = b >> 1; return (u8*)p + 1; }
    u32 b1 = ((u8*)p)[1];
    if ((b & 2) == 0) { *out = ((b >> 2) << 8) | b1; return (u8*)p + 2; }
    u32 b2 = ((u8*)p)[2];
    if ((b & 4) == 0) { *out = ((b >> 3) << 16) | (b1 << 8) | b2; return (u8*)p + 3; }
    *out = ((b >> 3) << 24) | (b1 << 16) | (b2 << 8) | ((u8*)p)[3];
    return (u8*)p + 4;
}
