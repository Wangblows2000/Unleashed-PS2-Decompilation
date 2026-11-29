#include "common.h"
class CO_000FE1A0_000FD0C0 { public: char pad[0x30]; CO_000FE1A0_000FD0C0(void* src); ~CO_000FE1A0_000FD0C0(); };
extern "C" u8 D_0087F7B0[];
extern "C" s32 func_000E7490(void*);
extern "C" s32 func_0010D330(void*);
extern "C" s32 func_000E7D50(void*);
extern "C" void func_000FD460(void*, s32, s32, s32, s32);
extern "C" s32 func_000FD610(void*);
extern "C" void func_000EB260(void*, void*, void*);
extern "C" void func_000E8D80(void*, s32);
struct S { char pad0[0x24]; s32 st; char pad1[0x48-0x28]; s32 f48; char pad2[0xCC-0x4C]; char a[0x2C]; char b[0x2C]; char c[0x2C]; };
extern "C" void func_000E9260(S* s) {
    s32 st = s->st;
    if (st == 0) {
        s32 idx;
        if (func_000E7490(D_0087F7B0) == 0x58) idx = 3;
        else if (func_0010D330(D_0087F7B0) != 0) idx = 2;
        else if (func_000E7D50(D_0087F7B0) == 1) idx = 1;
        else idx = 0;
        s32 tab[4] = { 0xB31, 0xB30, 0xB2F, 0xB32 };
        func_000FD460(s->c, tab[idx], 0xB, 0, 0);
        s->st++;
    } else if (st == 1) {
        if (func_000FD610(s->c)) s->st++;
    } else if (st == 2) {
        s32 id;
        id = 0xB4E;
        switch (s->f48) {
        case 0x1: id = 0xB56; break;
        case 0xB: id = 0xB60; break;
        case 0xC: id = 0xB6E; break;
        case 0xF: id = 0xB83; break;
        case 0x15: id = 0xB90; break;
        case 0x16: id = 0xBA2; break;
        case 0x1F: id = 0xBAE; break;
        case 0x20: id = 0xBC0; break;
        case 0x21: id = 0xBD2; break;
        case 0x23: id = 0xBDE; break;
        case 0x29: id = 0xBEB; break;
        case 0x2A: id = 0xBFD; break;
        case 0x33: id = 0xC30; break;
        case 0x34: id = 0xC43; break;
        case 0x3D: id = 0xC54; break;
        case 0x3E: id = 0xC64; break;
        case 0x41: id = 0xC76; break;
        case 0x47: id = 0xC83; break;
        case 0x48: id = 0xC99; break;
        case 0x6F: id = 0xCB7; break;
        case 0x79: id = 0xCE7; break;
        case 0x7A: id = 0xCFA; break;
        case 0x7D: id = 0xD0D; break;
        case 0x83: id = 0xD22; break;
        case 0x8D: id = 0xD3F; break;
        case 0x8E: id = 0xD58; break;
        case 0x91: id = 0xD71; break;
        case 0x97: id = 0xD86; break;
        case 0x98: id = 0xD9D; break;
        case 0x9B: id = 0xDC6; break;
        case 0xA1: id = 0xDDB; break;
        case 0xA2: id = 0xDF3; break;
        case 0xAB: id = 0xE15; break;
        case 0xAC: id = 0xE2F; break;
        case 0xAE: id = 0xE49; break;
        case 0x74: id = 0xCDD; break;
        case 0x7E: id = 0xD18; break;
        case 0x88: id = 0xD35; break;
        case 0x92: id = 0xD7C; break;
        case 0x9C: id = 0xDD1; break;
        case 0xA6: id = 0xE0B; break;
        case 0xB0: id = 0xE5D; break;
        case 0x4B: id = 0xCA3; break;
        case 0xAF: id = 0xE53; break;
        }
        func_000FD460(s->a, id, 0xB, 0, 0);
        s->st++;
    } else if (st == 3) {
        if (func_000FD610(s->a)) s->st++;
    } else if (st == 4) {
        s32 id;
        id = 0xB4E;
        switch (s->f48) {
        case 0x1: id = 0xB57; break;
        case 0xB: id = 0xB61; break;
        case 0xC: id = 0xB6F; break;
        case 0xF: id = 0xB84; break;
        case 0x15: id = 0xB91; break;
        case 0x16: id = 0xBA3; break;
        case 0x1F: id = 0xBAF; break;
        case 0x20: id = 0xBC1; break;
        case 0x21: id = 0xBD3; break;
        case 0x23: id = 0xBDF; break;
        case 0x29: id = 0xBEC; break;
        case 0x2A: id = 0xBFE; break;
        case 0x33: id = 0xC31; break;
        case 0x34: id = 0xC44; break;
        case 0x3D: id = 0xC55; break;
        case 0x3E: id = 0xC65; break;
        case 0x41: id = 0xC77; break;
        case 0x47: id = 0xC84; break;
        case 0x48: id = 0xC9A; break;
        case 0x6F: id = 0xCB8; break;
        case 0x70: id = 0xCCB; break;
        case 0x79: id = 0xCE8; break;
        case 0x7A: id = 0xCFB; break;
        case 0x7D: id = 0xD0E; break;
        case 0x83: id = 0xD23; break;
        case 0x8D: id = 0xD40; break;
        case 0x8E: id = 0xD59; break;
        case 0x91: id = 0xD72; break;
        case 0x97: id = 0xD87; break;
        case 0x98: id = 0xD9E; break;
        case 0x9B: id = 0xDC7; break;
        case 0xA1: id = 0xDDC; break;
        case 0xA2: id = 0xDF4; break;
        case 0xAB: id = 0xE16; break;
        case 0xAC: id = 0xE30; break;
        case 0xAE: id = 0xE4A; break;
        case 0x74: id = 0xCDE; break;
        case 0x7E: id = 0xD19; break;
        case 0x88: id = 0xD36; break;
        case 0x92: id = 0xD7D; break;
        case 0x9C: id = 0xDD2; break;
        case 0xA6: id = 0xE0C; break;
        case 0xB0: id = 0xE5E; break;
        case 0x4B: id = 0xCA4; break;
        case 0xAF: id = 0xE54; break;
        }
        func_000FD460(s->b, id, 0xB, 0, 0);
        s->st++;
    } else if (st == 5) {
        if (func_000FD610(s->b)) {
            {
                CO_000FE1A0_000FD0C0 x(s->a);
                CO_000FE1A0_000FD0C0 y(s->b);
                func_000EB260(s, &x, &y);
            }
            func_000E8D80(s, 3);
        }
    }
}
