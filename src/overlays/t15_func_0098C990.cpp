#include "common.h"
struct G { u8 p0[0x1C]; f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; };
struct S { u8 p0[0xA50]; s32 wA50; u8 pA54[0xCF8 - 0xA54]; u32 wCF8; };
extern "C" u32 func_0098CAE0(S*);
extern "C" G* func_002EFB60();
extern "C" f32 func_0098C990(S* s) {
    f32 r = 0.0f;
    if (s->wCF8 >= func_0098CAE0(s)) {
        switch (s->wA50) {
        case 0: r = 60.0f * func_002EFB60()->f1C; break;
        case 1: r = 60.0f * func_002EFB60()->f20; break;
        case 2: r = 60.0f * func_002EFB60()->f24; break;
        }
    } else {
        switch (s->wA50) {
        case 0: r = 60.0f * func_002EFB60()->f28; break;
        case 1: r = 60.0f * func_002EFB60()->f2C; break;
        case 2: r = 60.0f * func_002EFB60()->f30; break;
        }
    }
    return r;
}
