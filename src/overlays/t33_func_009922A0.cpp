#include "common.h"
struct G { u8 p[0x70]; s32 u70; };
struct S { u8 p0[0xB8]; s32 uB8; s32 uBC; s32 uC0; u8 p1[0xE4 - 0xC4]; s32 uE4; };
extern G* D_00872CE8;
extern "C" s32 func_009922A0(S* s) {
    if (s->uB8 != 0 || s->uC0 == 0) return 0;
    s->uB8 = 1;
    s->uE4 = 1;
    D_00872CE8->u70 = 1;
    return 1;
}
