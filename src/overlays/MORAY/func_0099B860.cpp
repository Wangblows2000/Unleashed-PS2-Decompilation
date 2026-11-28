#include "common.h"
struct S { u8 p0[0x220]; s32 w220; s32 w224; s32 w228; u8 p1[0x244 - 0x22C]; f32 f244; u8 p2[0x294 - 0x248]; s32 w294; };
extern f32 D_00870530;
extern "C" void func_0099C580(S*, s32, s32, s32);
extern "C" void func_0099B860(S* s, u8 st) {
    if (st == s->w224) return;
    switch (st) {
    case 0:
        s->f244 = 1.0f;
        s->w228 = s->w224;
        s->w224 = 0;
        s->w220 = 1;
        break;
    case 1:
        s->f244 = D_00870530;
        s->w228 = s->w224;
        s->w224 = 1;
        s->w220 = 1;
        break;
    case 2:
        s->f244 = 1.5f;
        s->w228 = s->w224;
        s->w224 = 2;
        s->w220 = 1;
        break;
    case 3:
        s->f244 = 1.5f;
        s->w228 = s->w224;
        s->w224 = 3;
        func_0099C580(s, 0x101FAE, 1, s->w294);
        s->w294 = -1;
        func_0099C580(s, 0x121FAE, 0, -1);
        s->w220 = 3;
        break;
    }
}
