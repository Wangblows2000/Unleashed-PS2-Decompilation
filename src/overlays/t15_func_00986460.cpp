#include "common.h"
struct S {
    u8 p0[0xA04]; s32 wA04; s32 wA08; u8 pA0C[0xAE8 - 0xA0C]; s32 wAE8; s32 wAEC;
    u8 pAF0[0xB30 - 0xAF0]; f32 fB30; f32 fB34; f32 fB38; f32 fB3C; f32 fB40; f32 fB44; f32 fB48;
    u8 pB4C[0xC80 - 0xB4C]; s32 wC80;
};
extern "C" void func_00986460(S* s) {
    switch (s->wA08) {
    case 0:
        if (s->wA04 == 8) s->wAE8 = 8;
        else if (s->wA04 == 0) s->wAE8 = 0;
        else if (s->wA04 == 1) s->wAE8 = 1;
        else if (s->wA04 == 2) s->wAE8 = 2;
        else if (s->wC80 == 2) s->wAE8 = 5;
        else s->wAE8 = 3;
        break;
    case 1:
        if (s->wA04 == 8) s->wAE8 = 8;
        else if (s->wA04 == 7) s->wAE8 = 7;
        else if (s->wA04 == 5) s->wAE8 = 6;
        else s->wAE8 = 4;
        break;
    }
    if (s->wAE8 != s->wAEC) {
        switch (s->wAE8) {
        case 0:
            s->fB40 = 0.0f;
            s->fB34 = 180.0f;
            s->fB3C = 0.0f;
            break;
        case 1:
            s->fB40 = 0.0f;
            s->fB30 = -50.0f;
            s->fB34 = 180.0f;
            s->fB3C = 0.0f;
            break;
        case 2:
            s->fB40 = 60.0f;
            s->fB30 = 0.0f;
            s->fB30 = 30.0f;
            s->fB3C = 0.0f;
            break;
        case 3:
            switch (s->wAEC) {
            case 2: s->fB40 = 120.0f; break;
            case 4: case 5: s->fB40 = 60.0f; break;
            default: s->fB40 = 0.0f; break;
            }
            break;
        case 4:
            switch (s->wAEC) {
            case 3: case 5: s->fB40 = 60.0f; break;
            default: s->fB40 = 0.0f; break;
            }
            break;
        case 5:
            switch (s->wAEC) {
            case 3: case 4: s->fB40 = 60.0f; break;
            default: s->fB40 = 0.0f; break;
            }
            break;
        case 6:
            s->fB40 = 0.0f;
            s->fB34 = 0.0f;
            break;
        case 7:
            s->fB40 = 0.0f;
            s->fB34 = 0.0f;
            break;
        case 8:
            s->fB40 = 0.0f;
            s->fB34 = 0.0f;
            s->fB48 = 0.0f;
            break;
        }
    }
}
