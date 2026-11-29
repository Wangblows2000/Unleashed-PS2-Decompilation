#include "common.h"
extern "C" int func_005011D0(int a, int w, int x, int k) {
    int r = 0;
    switch (k) {
    case 0:
    case 1:
    case 0x30:
    case 0x31:
        r = (w * ((x + 0x1F) & 0x3E0)) << 2;
        break;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        r = (w * ((x + 0x3F) & 0x3C0)) << 1;
        break;
    }
    return r;
}
