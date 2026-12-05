#include "common.h"
struct CD_000FD0C0 { char pad[0x30]; CD_000FD0C0(const CD_000FD0C0&); ~CD_000FD0C0(); };
extern "C" s32 D_0087F7B0[];
extern "C" s32 D_007A7260[];
extern "C" void* func_000E77B0(void);
extern "C" void* func_001ED9C0(void*);
extern "C" void func_004632F0(void*, s32);
extern "C" s32 func_0010D330(void*);
extern "C" s32 func_000E7490(void*);
extern "C" s32 func_000E7D50(void*);
extern "C" void func_000FD460(void*, s32, s32, s32, s32);
extern "C" s32 func_000FD610(void*);
extern "C" void func_000FD190(void*);
extern "C" CD_000FD0C0 func_000FE1A0(void*);
struct S0E8DB0;
extern "C" void func_000E9890(S0E8DB0*, CD_000FD0C0*);
extern "C" void func_000EA5F0(S0E8DB0*, CD_000FD0C0*);
extern "C" u8 func_000EAF10(S0E8DB0*, CD_000FD0C0*);
extern "C" void func_000EA460(S0E8DB0*, CD_000FD0C0*);
extern "C" void func_000E8D80(S0E8DB0*, s32);
struct S0E8DB0 {
    char pad0[0x24];
    s32 state;
    s32 f28, f2C, f30, f34;
    char pad38[0x48 - 0x38];
    s32 stage;
    char pad4C[0x74 - 0x4C];
    char m74[0x2C];
    char mA0[0x2C];
};
extern "C" void func_000E8DB0(S0E8DB0* s) {
    if (s->state == 0) {
        func_004632F0(func_001ED9C0(func_000E77B0()), 1);
        s32 id;
        if (func_0010D330(D_0087F7B0)) {
            id = D_007A7260[0];
        } else if (func_000E7490(D_0087F7B0) == 0x58 || func_000E7490(D_0087F7B0) == 0x2E) {
            id = D_007A7260[1];
        } else if (!func_000E7D50(D_0087F7B0)) {
            id = D_007A7260[2];
        } else {
            id = D_007A7260[3];
        }
        if (id > 0) func_000FD460(s->mA0, id, 0xB, 1, 0);
        s->state = 1;
    } else if (s->state == 1) {
        if (func_000FD610(s->mA0)) {
            {
                CD_000FD0C0 x = func_000FE1A0(s->mA0);
                func_000E9890(s, &x);
            }
            func_000FD190(s->mA0);
            s->state++;
        }
    } else if (s->state == 2) {
        s32 id = 0xB4E;
        switch (s->stage) {
        case 0x1: id = 0xB55; break;
        case 0xB: id = 0xB5F; break;
        case 0xC: id = 0xB6D; break;
        case 0xF: id = 0xB82; break;
        case 0x15: id = 0xB8F; break;
        case 0x16: id = 0xBA1; break;
        case 0x1F: id = 0xBAD; break;
        case 0x20: id = 0xBBF; break;
        case 0x21: id = 0xBD1; break;
        case 0x23: id = 0xBDD; break;
        case 0x29: id = 0xBEA; break;
        case 0x2A: id = 0xBFC; break;
        case 0x2B: id = 0xC0D; break;
        case 0x2C: id = 0xC16; break;
        case 0x2D: id = 0xC25; break;
        case 0x33: id = 0xC2F; break;
        case 0x34: id = 0xC42; break;
        case 0x3D: id = 0xC53; break;
        case 0x3E: id = 0xC63; break;
        case 0x41: id = 0xC75; break;
        case 0x47: id = 0xC82; break;
        case 0x48: id = 0xC98; break;
        case 0x6F: id = 0xCB6; break;
        case 0x70: id = 0xCC9; break;
        case 0x79: id = 0xCE6; break;
        case 0x7A: id = 0xCF9; break;
        case 0x7D: id = 0xD0C; break;
        case 0x83: id = 0xD21; break;
        case 0x8D: id = 0xD3E; break;
        case 0x8E: id = 0xD57; break;
        case 0x91: id = 0xD70; break;
        case 0x97: id = 0xD85; break;
        case 0x98: id = 0xD9C; break;
        case 0x9B: id = 0xDC5; break;
        case 0xA1: id = 0xDDA; break;
        case 0xA2: id = 0xDF2; break;
        case 0xAB: id = 0xE14; break;
        case 0xAC: id = 0xE2E; break;
        case 0xAE: id = 0xE48; break;
        case 0x74: id = 0xCDC; break;
        case 0x7E: id = 0xD17; break;
        case 0x88: id = 0xD34; break;
        case 0x92: id = 0xD7B; break;
        case 0x9C: id = 0xDD0; break;
        case 0xA6: id = 0xE0A; break;
        case 0xB0: id = 0xE5C; break;
        case 0x4B: id = 0xCA2; break;
        case 0xAF: id = 0xE52; break;
        }
        func_000FD460(s->m74, id, 0xB, 1, 0);
        s->state = 3;
    } else if (s->state == 3) {
        if (func_000FD610(s->m74)) {
            {
                CD_000FD0C0 x = func_000FE1A0(s->m74);
                func_000EA5F0(s, &x);
            }
            s->f28 = 0;
            s->f2C = 0;
            s->f30 = 1;
            s->f34 = 0;
            s->state++;
        }
    } else if (s->state == 4) {
        u8 r;
        {
            CD_000FD0C0 x = func_000FE1A0(s->m74);
            r = func_000EAF10(s, &x);
        }
        if (r) s->state++;
    } else {
        if (func_000FD610(s->m74)) {
            {
                CD_000FD0C0 x = func_000FE1A0(s->m74);
                func_000EA460(s, &x);
            }
            func_000E8D80(s, 2);
            func_000FD190(s->m74);
        }
    }
}
