#include "common.h"
extern "C" s32 func_00538760(s32 a, s32 b, s32 c, s32 d, s32 e);
struct S121A5344D0 { char p0[8]; u16 w8; u16 wA; u16 wC; u16 wE; };
extern "C" s32 func_005344D0(S121A5344D0* p) {
    s32 r = 0;
    s32 s = 0;
    u32 t = p->w8;
    u32 h = t & 0xFE00;
    u32 d = p->wC;
    u32 b = p->wE;
    u32 c = p->wA;
    switch (h) {
    case 0x6200: r = 4; break;
    case 0x6400: r = 8; break;
    case 0x6600:
    case 0x6800: r = 4; s = 0x100; break;
    case 0x6A00: r = 8; s = 0x200; break;
    case 0x6C00: r = 8; s = 0x400; break;
    default: {
        switch (t & 0xFF) {
        case 8: r = 0x10; break;
        case 9: r = 0x20; break;
        case 0xA: r = 0x18; break;
        }
    }
    }
    return s + func_00538760(d, b, r, c, 0);
}
