#include "common.h"
extern "C" u8* func_0053A0D0(u8* p, u32* out) {
    u32 b = p[0];
    if ((b & 1) == 0) { *out = b >> 1; return p + 1; }
    u32 b1 = p[1];
    if ((b & 2) == 0) { *out = ((b >> 2) << 8) | b1; return p + 2; }
    u32 b2 = p[2];
    if ((b & 4) == 0) { *out = ((b >> 3) << 16) | (b1 << 8) | b2; return p + 3; }
    *out = ((b >> 3) << 24) | (b1 << 16) | (b2 << 8) | p[3];
    return p + 4;
}
