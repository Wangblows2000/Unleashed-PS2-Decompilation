#include "common.h"
extern "C" s32 func_00538660(u32 n) {
    switch (n) {
    case 1: return 0;
    case 2: return 1;
    case 4: return 2;
    case 8: return 3;
    case 0x10: return 4;
    case 0x20: return 5;
    case 0x40: return 6;
    case 0x80: return 7;
    case 0x100: return 8;
    case 0x200: return 9;
    case 0x400: return 10;
    }
    if (n > 0x200) return 10;
    if (n > 0x100) return 9;
    if (n > 0x80) return 8;
    if (n > 0x40) return 7;
    if (n > 0x20) return 6;
    if (n > 0x10) return 5;
    if (n > 8) return 4;
    return -1;
}
