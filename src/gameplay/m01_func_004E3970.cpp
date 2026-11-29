#include "common.h"
struct S004E3970 { s32 a; s32 b; u32 f; };
extern "C" S004E3970* D_00873994;
extern "C" u32 func_004E3970(s32 bit) {
    S004E3970* s = D_00873994;
    switch (s->a) {
    default:
        return 0;
    case 0x6E: case 0x6F: case 0x70: case 0x71: case 0x72: case 0x73:
    case 0x74: case 0x75: case 0x76: case 0x77: case 0x78:
        s->f |= 1 << bit;
        return D_00873994->f;
    }
}
