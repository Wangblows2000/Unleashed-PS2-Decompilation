#include "common.h"
extern "C" void func_0051A890(u32 a, u32 b, u8* c);
extern "C" void func_0051A560(u32 a, u32 b, u8* c);
extern "C" void func_0051A7E0(u32 a, u32 b, u8* c);
extern "C" void func_0051A4F0(u32 a, u32 b, u8* c);
extern "C" void func_0051B010(u32 a, u32 b, u8* c);
extern "C" void func_0051C500(u32 a, u32 b, u8* c);
struct Desc { u32 f0; u32 f4; u32 pad8[5]; u32 f1C; u32 f20; u32 f24; };
extern "C" s32 func_00519F50(Desc* d, u8* buf) {
    u32 a = d->f24;
    u32 b = d->f1C;
    u32 m = d->f0 & 0x700;
    s32 r = 0;
    if (m == 0x700) {
        switch (d->f4 & 0xE77) {
        case 1: break;
        case 2: func_0051A890(a, b, buf); r = 1; break;
        case 4: func_0051A560(a, b, buf); r = 1; break;
        case 0x10: break;
        }
    } else {
        u8* p = 0;
        switch (m) {
        case 0x100: p = buf; break;
        case 0x200: p = buf + 4; break;
        case 0x400: p = buf + 8; break;
        }
        if (p) {
            switch (d->f4 & 0xE77) {
            case 1: break;
            case 2: func_0051A7E0(a, b, p); r = 1; break;
            case 4: func_0051A4F0(a, b, p); r = 1; break;
            case 0x10: func_0051B010(a, b, p); r = 1; break;
            case 0x20: func_0051C500(a, b, p); r = 1; break;
            }
        }
    }
    return r;
}
