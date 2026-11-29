#include "common.h"
struct P { u8 p0[0x7C]; f32 f7C; f32 f80; f32 f84; f32 f88; f32 f8C; f32 f90; };
extern "C" P* func_002EFB60();
struct T {
    u8 p0[0xA50]; s32 unkA50;
    u8 pA54[0xDE0 - 0xA54]; s32 unkDE0;
};
extern "C" s32 func_0098D4D0(T* s) {
    s32 r = 1;
    if (s->unkDE0 == 1) {
        switch (s->unkA50) {
        case 0: r = func_002EFB60()->f7C; break;
        case 1: r = func_002EFB60()->f80; break;
        case 2: r = func_002EFB60()->f84; break;
        }
    } else {
        switch (s->unkA50) {
        case 0: r = func_002EFB60()->f88; break;
        case 1: r = func_002EFB60()->f8C; break;
        case 2: r = func_002EFB60()->f90; break;
        }
    }
    return r;
}
