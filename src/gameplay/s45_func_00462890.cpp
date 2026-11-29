#include "common.h"
extern "C" s32 func_00462610(void* p);
extern "C" s32 func_00462790(void* p);
extern "C" s32 func_00462890(u8* p) {
    s32 r = 0;
    switch (p[0x58]) {
    case 0:
        if (func_00462610(p)) {
            p[0x59] = 0;
            p[0x58] = p[0x58] + 1;
        }
        break;
    case 1:
        if (func_00462790(p)) {
            p[0x59] = 0;
            r = 1;
            p[0x58] = p[0x58] + 1;
        }
        break;
    default:
        r = 1;
        break;
    }
    return r;
}
