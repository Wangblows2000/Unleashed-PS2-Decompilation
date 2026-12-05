#include "common.h"
extern "C" s32 D_0087F7BC[];
extern "C" void func_0036BAE0(void* self, s32 n, s32* a, s32* b) {
    s32 v;
    switch (D_0087F7BC[0]) {
    case 0: v = 9; break;
    case 1: v = 10; break;
    case 2: v = 11; break;
    case 3: v = 12; break;
    default: v = 12; break;
    }
    if (n >= 6 && n < 7) {
        *a = 12;
        *b = 0;
    } else if (n >= 7 && n < 10) {
        *a = 0;
        *b = 4;
    } else if (n >= 12 && n < 16) {
        *a = 2;
        *b = 4;
    } else if (n >= 18 && n < 22) {
        *a = 3;
        *b = 4;
    } else if (n >= 24 && n < 28) {
        *a = 4;
        *b = 4;
    } else if (n >= 30 && n < 34) {
        *a = 5;
        *b = 4;
    } else if (n >= 36 && n < 40) {
        *a = 6;
        *b = 4;
    } else if (n >= 42 && n < 46) {
        *a = 7;
        *b = 4;
    } else if (n >= 48 && n < 52) {
        *a = 0;
        *b = v;
    } else if (n >= 54 && n < 58) {
        *a = 2;
        *b = v;
    } else if (n >= 60 && n < 64) {
        *a = 3;
        *b = v;
    } else if (n >= 66 && n < 70) {
        *a = 4;
        *b = v;
    } else if (n >= 72 && n < 76) {
        *a = 5;
        *b = v;
    } else if (n >= 78 && n < 82) {
        *a = 6;
        *b = v;
    } else if (n >= 84 && n < 88) {
        *a = 7;
        *b = v;
    } else {
        switch (n) {
        case 0x35: *a = 0; *b = 0x10; break;
        case 0x3B: *a = 2; *b = 0x10; break;
        case 0x41: *a = 3; *b = 0x10; break;
        case 0x47: *a = 4; *b = 0x10; break;
        case 0x4D: *a = 5; *b = 0x10; break;
        case 0x53: *a = 6; *b = 0x10; break;
        case 0x59: *a = 1; *b = 0x10; break;
        case 0xA: *a = 1; *b = 0xD; break;
        case 0x16: *a = 3; *b = 0xD; break;
        case 0x28: *a = 6; *b = 0xD; break;
        case 0x46: *a = 4; *b = 0xD; break;
        case 0x3A: *a = 2; *b = 0xD; break;
        case 0x4C: *a = 5; *b = 0xD; break;
        case 0x57: case 0x2E: case 0x58: *a = 7; *b = 0xD; break;
        default: *a = 12; *b = 0; break;
        }
    }
}
