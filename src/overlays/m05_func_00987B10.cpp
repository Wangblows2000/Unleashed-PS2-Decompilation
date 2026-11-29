#include "common.h"
struct S {
    u8 p0[0xD70]; u8 uD70[0x1048 - 0xD70]; s32 w1048; u8 p1[0x11C4 - 0x104C]; s32 w11C4;
    u8 p2[0x11F0 - 0x11C8]; s32 w11F0; u8 p3[0x1200 - 0x11F4]; u8 u1200[0x1224 - 0x1200]; s32 w1224;
};
extern "C" f32 func_001F96E0(void*, void*);
extern "C" s32 func_00680488();
extern "C" s32 func_00987B10(S* s) {
    u32 r = 0;
    f32 d = func_001F96E0(s->u1200, s->uD70);
    switch (s->w11F0) {
    case 0:
        r = 0;
        break;
    case 1:
        if (d > 0.0f) r = 50;
        else r = 70;
        break;
    case 2:
        if (d > 0.0f) r = 70;
        else r = 90;
        break;
    }
    if (s->w1224 == 1) r = 100;
    if (s->w11C4 == 3 || s->w1224 == 2) r = 0;
    bool lt = r < (u32)(func_00680488() % 100 + 1);
    if (!lt && s->w1048 == -1) return 1;
    return 0;
}
