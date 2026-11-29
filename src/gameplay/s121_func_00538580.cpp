#include "common.h"
extern "C" void func_00538580(u32 mode, u32 lo, u32 hi, u32* outLo, u32* outHi) {
    u32 x = 0;
    u32 y = 0;
    switch (mode) {
    case 4: x = 0x80; y = x; break;
    case 8: x = 0x80; y = 0x40; break;
    case 0x10: x = 0x40; y = x; break;
    case 0x18:
    case 0x20: x = 0x40; y = 0x20; break;
    }
    if (lo == hi) {
        *outLo = lo;
        *outHi = hi;
        return;
    }
    if (lo < hi) {
        if (lo < x) { *outLo = x; *outHi = hi; } else { *outLo = lo; *outHi = hi; }
    } else if (hi < lo) {
        if (lo < x) *outLo = x; else *outLo = lo;
        if (hi < y) *outHi = y; else *outHi = hi;
    }
}
