#include "common.h"
extern "C" u16 func_0036ADB0(void* self, int a, int b, int c);
extern "C" int func_0036CAC0(void* self, u16 id);
extern "C" u16 func_0036AE90(void* self, int a, int b, int c);
extern "C" int func_0036BA80(void* self);
extern "C" int func_0036B9F0(void* self);
extern "C" u16 func_0010CF30(u16 v);
extern "C" u16 D_0087F838[];
static inline bool isSpecial(u16 v) {
    switch (v) {
    case 0x0A: case 0x0B: case 0x0C: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19:
    case 0x1A: case 0x1F: case 0x20: case 0x21: case 0x25: case 0x26: case 0x2A: case 0x2B:
    case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x35: case 0x36: case 0x37: case 0x38:
    case 0x3C: case 0x3D: case 0x43: case 0x44: case 0x49: case 0x4A: case 0x4F: case 0x50:
    case 0x55: case 0x56: case 0x57: case 0x58: case 0x5C: case 0x62: case 0x63: case 0x64:
        return true;
    }
    return false;
}
extern "C" u16 func_0036A800(void* self, int a, int b, int c) {
    u16 r = func_0036ADB0(self, a, b, 0);
    bool all = true;
    u16 start = func_0036ADB0(self, a, b, 0);
    u16 end = func_0036ADB0(self, a, b, 1);
    for (u16 i = start; i <= end; i++) {
        if (func_0036CAC0(self, i) != 2) {
            r = i;
            all = false;
            break;
        }
    }
    if (all) {
        switch ((u16)c) {
        case 0:
            if (a == 4 && b == 1 && func_0036CAC0(self, 0x68) != 2) {
                r = 0x68;
            } else {
                r = func_0036AE90(self, a, b, c);
            }
            break;
        case 1:
            if (func_0036BA80(self)) {
                r = 0x6D;
            } else {
                r = func_0036AE90(self, a, b, c);
            }
            break;
        default:
            r = 0x6D;
            break;
        }
    } else if (func_0036B9F0(self) == 1) {
        if (isSpecial(func_0010CF30(D_0087F838[0]))) r = 0x6D;
    }
    return r;
}
