#include "common.h"
struct M { u8 p[0xB8]; f32 fB8; f32 fBC; };
struct S { u8 p0[0x994]; u32 w994; u8 pa[0x9A0 - 0x998]; s32 w9A0; s32 w9A4; u8 p1[0x9AC - 0x9A8]; f32 f9AC; u8 p2[0x9E0 - 0x9B0]; s32 w9E0; u8 p3[0xAB4 - 0x9E4]; s32 wAB4; u8 p4[0xAC4 - 0xAB8]; M* wAC4; u8 p5[0xB04 - 0xAC8]; s32 wB04; u8 p6[0xBA0 - 0xB08]; s32 wBA0; u8 p7[0xC10 - 0xBA4]; s32 wC10; u8 p8[0xC70 - 0xC14]; s32 wC70; u8 p9[0xC9C - 0xC74]; s32 wC9C; };
extern "C" s32 func_00680488();
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_00987200(S*);
extern "C" void func_00988280(S*);
extern "C" void func_00988CF0(S*);
extern "C" void func_009894B0(S*);
extern "C" void func_00989E10(S*);
extern "C" void func_0098A2C0(S*);
extern "C" void func_0098AA80(S* s) {
    switch (s->w994) {
    case 0:
        func_00987200(s);
        break;
    case 1:
        func_00988280(s);
        break;
    case 2:
        s->w9A0 = 0;
        s->w9A4 = func_00680488() % 2;
        s->wAB4 = 0;
        s->wBA0 = 0;
        if (s->wC10 != 1) {
            func_002C5C30(0x1720A9, 0, 0, 0);
            s->wC10 = 1;
        }
        s->wB04 = 0;
        if (s->wC70 == 0) {
            s->f9AC = 0.1f;
            s->w9E0 = 0;
            s->wAC4->fB8 = 8.0f;
            s->wAC4->fBC = 13.0f;
        } else {
            s->f9AC = 0.05f;
            s->w9E0 = 1;
        }
        break;
    case 3:
        s->w9A0 = 0;
        s->f9AC = 0.3f;
        s->wB04 = s->wC9C;
        if (s->wC70 == 0) {
            s->wAC4->fB8 = 2.0f;
            s->wAC4->fBC = 8.0f;
        }
        break;
    case 4:
        func_00988CF0(s);
        break;
    case 5:
        func_009894B0(s);
        break;
    case 6:
        func_00989E10(s);
        break;
    case 7:
        func_0098A2C0(s);
        break;
    }
}
