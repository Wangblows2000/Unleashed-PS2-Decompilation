#include "common.h"
extern "C" s32 func_004682D0(u8* p) {
    s32 r = 0;
    switch (p[0x2E]) {
    case 1: r = 0; break;
    case 6: r = 1; break;
    case 4: r = 2; break;
    case 3: r = 3; break;
    case 0: r = 4; break;
    case 5: r = 5; break;
    case 2: r = 6; break;
    case 7: break;
    }
    return r;
}
