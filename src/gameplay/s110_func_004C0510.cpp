#include "common.h"
extern s32 D_0087F7B0[];
extern s32 D_00803420[];
extern "C" s32 func_004C0510(void* self, s32 idx) {
    s32 j = idx - 3;
    s32 base = 0;
    if (idx < 0) return -1;
    switch (D_0087F7B0[0]) {
    case 0x35: idx = 3; break;
    case 0x3B: base = 0xA; idx = 0xD; break;
    case 0x41: base = 0xD; idx = 0x11; break;
    case 0x47: base = 6; idx = 0xA; break;
    case 0x4D: base = 0x11; idx = 0x15; break;
    case 0x53: base = 0x15; idx = 0x19; break;
    case 0x59: base = 3; idx = 6; break;
    }
    if (j < idx) return D_00803420[base + j];
    return idx - 1;
}
