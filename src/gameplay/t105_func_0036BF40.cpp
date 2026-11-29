#include "common.h"
extern "C" void func_0036BF40(void* self, s32* out, s32 a, s32 b) {
    switch (a) {
    case 0:
        switch (b) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: *out = 7; break;
        case 9: case 10: case 11: case 12: *out = 0x30; break;
        case 16: *out = 0x35; break;
        case 0: case 13: case 14: case 15: default: *out = 6; break;
        }
        break;
    case 2: case 3: case 4: case 5: case 6:
        switch (b) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: *out = a * 6; break;
        case 9: case 10: case 11: case 12: *out = (a - 1) * 6 + 0x30; break;
        case 16: *out = (a - 1) * 6 + 0x35; break;
        case 0: case 13: case 14: case 15: default: *out = 6; break;
        }
        break;
    case 1:
        switch (b) {
        case 16: *out = 0x59; break;
        case 13: *out = 10; break;
        default: *out = 0x18; break;
        }
        break;
    case 7:
        switch (b) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: *out = a * 6; break;
        case 9: case 10: case 11: case 12: *out = (a - 1) * 6 + 0x30; break;
        case 13: *out = 0x57; break;
        case 0: default: *out = 0x54; break;
        }
        break;
    case 12:
        *out = 6;
        break;
    case 8: case 9: case 10: case 11: default:
        *out = 0x1E;
        break;
    }
}
