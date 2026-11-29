#include "common.h"
struct G { u8 p0[0x39F]; u8 b39F; };
extern "C" G* D_008730C4;
struct S {
    u8 p0[0x594]; void* w594; u8 p1[0xA04 - 0x598]; s32 wA04; u8 p2[0xA10 - 0xA08]; s32 wA10;
    u8 p3[0xA44 - 0xA14]; s32 wA44; u8 p4[0xA70 - 0xA48]; u32 wA70; u8 p5[0xA88 - 0xA74]; s32 wA88;
    u8 p6[0xB74 - 0xA8C]; u32 wB74; u8 p7[0xB80 - 0xB78]; f32 fB80[4]; u8 p8[0xBA0 - 0xB90]; f32 fBA0[4];
    u8 p9[0xBBC - 0xBB0]; u32 wBBC;
};
extern "C" s32 func_0039CC40(void*);
extern "C" s32 func_00988EE0(S* s) {
    s32 r = 0;
    if ((s->wA88 == 2 && s->wBBC >= 2) || s->wA88 == 3) {
        r = 13;
    } else if (func_0039CC40(s->w594) == 18) {
        r = 12;
    } else if (func_0039CC40(s->w594) == 17) {
        r = 11;
    } else {
        switch (s->wB74) {
        case 0:
        case 1:
        case 2: {
            s32 a = s->wA04;
            if ((u32)(a - 6) < 2) {
                r = 8;
            } else {
                if (D_008730C4->b39F) {
                    s->wA44 = 1;
                } else if (s->wA70 == s->wB74) {
                    if (a == 3 || s->wA88 == 0) r = 3;
                }
                if (s->wA44) r = 5;
            }
            break;
        }
        case 3:
        case 4:
        case 5:
            if (s->wA70 == s->wB74 - 3) {
                if (s->wA04 == 3 || s->wA88 == 0) r = 3;
            }
            s->wA44 = 0;
            break;
        default:
            s->wA44 = 0;
            if (s->wA04 == 15) r = 9;
            else if (s->wA04 == 6 || s->wA04 == 7 || s->wA04 == 12) r = 6;
            break;
        }
    }
    if (s->wA10 != r) {
        s->fBA0[0] = s->fB80[0];
        s->fBA0[1] = s->fB80[1];
        s->fBA0[2] = s->fB80[2];
        s->fBA0[3] = s->fB80[3];
    }
    return r;
}
