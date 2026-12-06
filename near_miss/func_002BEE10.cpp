// near miss: 17/26, second compare gives bc1t+xori, original bc1t+nop+b layout
#include "common.h"
extern "C" int func_002BEE10(char* p, int a) {
    int r;
    if (!a) {
        f32 v = *(f32*)(p + 0x174);
        if (*(f32*)(p + 0x154) <= 0.001f + (0.39999998f + v)) {
            r = 1;
        } else {
            r = 0;
        }
    } else {
        f32 v = *(f32*)(p + 0x170);
        r = (*(f32*)(p + 0x154) < (-1.1999999f + v) - 0.001f) ? 0 : 1;
    }
    return r;
}
