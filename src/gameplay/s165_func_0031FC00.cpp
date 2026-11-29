#include "common.h"
struct E0031FC00 { u8 a; u8 x : 7; u8 flag : 1; };
extern "C" E0031FC00 D_007D3F10[];
extern "C" u32 func_0031FC00(u32 i) {
    E0031FC00* t = D_007D3F10;
    u32 r;
    if (i < 0x162) r = t[i].flag;
    else r = 0;
    return r;
}
