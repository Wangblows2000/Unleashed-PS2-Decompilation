#include "common.h"
struct S { u8 p0[0xA50]; s32 uA50; u8 p1[0xC80 - 0xA54]; s32 uC80; u8 p2[0xDAC - 0xC84]; s32 uDAC; };
extern "C" u8* func_002EFB60();
extern "C" f32 func_0098D120(S* s) {
    f32 r = 0.0f;
    switch (s->uDAC) {
    case 0:
        switch (s->uA50) {
        case 0: r = 60.0f * *(f32*)(func_002EFB60() + 0x58); break;
        case 1: r = 60.0f * *(f32*)(func_002EFB60() + 0x5C); break;
        case 2: r = 60.0f * *(f32*)(func_002EFB60() + 0x60); break;
        }
        break;
    }
    if (s->uC80 == 1) r = 0.0f;
    return r;
}
