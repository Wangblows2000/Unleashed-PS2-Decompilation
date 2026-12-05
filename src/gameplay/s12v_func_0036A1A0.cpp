#include "common.h"
struct Ent { u16 id; char pad[0x12]; };
struct Grp { Ent e[30]; };
struct Tbl { char pad[0x41A4]; Grp g[8]; };
extern "C" {
u16 func_0036ADB0(void* p, s32 a, s32 b, s32 hi);
Tbl* func_00420340();
}
extern "C" void func_0036A1A0(void* p, u16 id, s32* outA, u16* outC, s32* outB) {
    bool found = false;
    switch (id) {
    case 0x0A: case 0x0B: case 0x0C: *outA = 0; *outB = 0; break;
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: *outA = 0; *outB = 1; break;
    case 0x1F: case 0x20: case 0x21: *outA = 2; *outB = 0; break;
    case 0x3C: case 0x3D: *outA = 2; *outB = 1; break;
    case 0x2E: case 0x2F: case 0x30: case 0x31: *outA = 3; *outB = 0; break;
    case 0x25: case 0x26: *outA = 3; *outB = 1; break;
    case 0x35: case 0x36: case 0x37: case 0x38: *outA = 4; *outB = 0; break;
    case 0x2A: case 0x2B: *outA = 4; *outB = 1; break;
    case 0x43: case 0x44: *outA = 5; *outB = 0; break;
    case 0x49: case 0x4A: *outA = 5; *outB = 1; break;
    case 0x55: case 0x56: case 0x57: case 0x58: *outA = 6; *outB = 0; break;
    case 0x4F: case 0x50: *outA = 6; *outB = 1; break;
    case 0x5C: *outA = 7; *outB = 0; break;
    case 0x62: case 0x63: case 0x64: *outA = 7; *outB = 1; break;
    case 0x65: *outA = 1; *outB = 2; break;
    case 0x66: *outA = 3; *outB = 2; break;
    case 0x67: *outA = 6; *outB = 2; break;
    case 0x68: *outA = 4; *outB = 2; break;
    case 0x69: *outA = 2; *outB = 2; break;
    case 0x6A: *outA = 5; *outB = 2; break;
    case 0x6B: case 0x6C: case 0x6D: *outA = 7; *outB = 2; break;
    default: {
        for (s32 i = 0; i < 8; i++) {
            for (s32 j = 0; j < 2; j++) {
                u16 lo = func_0036ADB0(p, i, j, 0);
                u16 hi = func_0036ADB0(p, i, j, 1);
                if (lo <= id && id <= hi) {
                    *outA = i;
                    found = true;
                    *outB = j;
                    break;
                }
            }
            if (found) break;
        }
        break;
    }
    }
    for (u16 k = 0; k < 30; k++) {
        if (func_00420340()->g[*outA].e[k].id == id) {
            *outC = k;
            return;
        }
    }
}
