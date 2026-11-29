#include "common.h"
extern "C" void func_0051C600(u32 a, u32 b, s32* o);
extern "C" void func_0051B150(u32 a, u32 b, s32* o);
extern "C" void func_0051A5E0(u32 a, u32 b, s32* o);
extern "C" void func_0051A980(u32 a, u32 b, s32* o);
extern "C" void func_0051C720(u32 a, u32 b, s16* o);
extern "C" void func_0051A6D0(u32 a, u32 b, s16* o);
extern "C" void func_0051AB90(u32 a, u32 b, s16* o);
extern "C" void func_00522340(u32* p, s32* out) {
    s16 s;
    u32 b = p[9];
    u32 a = p[7];
    if (p[0] & 8) {
        switch (p[1] & 0xE77) {
        case 1:
            break;
        case 2:
            func_0051A980(b, a, out);
            break;
        case 4:
            func_0051A5E0(b, a, out);
            break;
        case 0x200:
            break;
        case 0x400:
            break;
        case 0x800:
            break;
        case 0x10:
            func_0051B150(b, a, out);
            break;
        case 0x20:
            func_0051C600(b, a, out);
            break;
        }
    } else if (p[0] & 0x10) {
        switch (p[1] & 0xE77) {
        case 1:
            break;
        case 2:
            func_0051AB90(b, a, &s);
            break;
        case 4:
            func_0051A6D0(b, a, &s);
            break;
        case 0x200:
            break;
        case 0x400:
            break;
        case 0x800:
            break;
        case 0x10:
            break;
        case 0x20:
            func_0051C720(b, a, &s);
            break;
        }
        *out = s;
    }
}
