// Family template: writes 0x17000000,0,0,0 at arg2; returns arg2+16.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u32* func_@SELF@(void* a, u32* p) {
    p[0] = 0x17000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    return p + 4;
}
