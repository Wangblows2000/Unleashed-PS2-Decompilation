#include "common.h"
extern "C" void func_00534E70(u32 mode, u32 lo, u32 hi, u32* outLo, u32* outHi, u32 lim) {
    if (lo == hi) {
        *outLo = lo;
        *outHi = hi;
        return;
    }
    u32 y = mode;
    u32 x = lim;
    switch (mode) {
    case 4: x = 0x80; y = x; break;
    case 8: x = 0x80; y = 0x40; break;
    case 0x10: x = 0x40; y = x; break;
    case 0x20: y = 0x20; x = 0x40; break;
    }
    if (lo < hi) {
        if (lo < x) { *outLo = x; *outHi = hi; } else { *outLo = lo; *outHi = hi; }
    } else if (hi < lo) {
        if (lo < x) *outLo = x; else *outLo = lo;
        if (hi < y) *outHi = y; else *outHi = hi;
    }
}
