#include "common.h"
extern "C" s32 func_001D77B0(void* self, u32 f) {
    if (f & 1) return 1;
    if (f & 2) return 2;
    if (f & 4) return 3;
    if (f & 8) return 4;
    if (f & 0x10) return 5;
    if (f & 0x20) return 6;
    if (f & 0x40) return 7;
    if (f & 0x80) return 8;
    return 0;
}
