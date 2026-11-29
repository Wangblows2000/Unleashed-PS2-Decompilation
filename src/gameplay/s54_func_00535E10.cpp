#include "common.h"
extern "C" u8* D_00873F40;
extern "C" u8* D_00873F00;
extern "C" s32 func_00535E10(u32* out, u16* p, int idx) {
    u8* t;
    switch (p[4] & 0xFF00) {
    case 0x6200:
    case 0x6300: t = D_00873F00; break;
    case 0x6400:
    case 0x6500: t = D_00873F40; break;
    default: return -1;
    }
    int j = idx << 8;
    u8* q = (u8*)(j + (int)t);
    out[0] = *(u32*)(q + 0xC);
    out[1] = *(u16*)(q + 4);
    return 0;
}
