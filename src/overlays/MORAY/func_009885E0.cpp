#include "common.h"
struct T { u8 p0[0xCC]; f32 unkCC; u8 pA[0xA58 - 0xD0]; f32 unkA58; u8 p1[4]; s32 unkA60; u8 p2[8]; f32 unkA6C; u8 p3[8]; s32 unkA78; s32 unkA7C; u8 p4[4]; s32 unkA84; u8 p5[0xBE8 - 0xA88]; s32 unkBE8; s32 unkBEC; s32 unkBF0; u8 p6[0xCF0 - 0xBF4]; s32 unkCF0; u8 p7[0xDB8 - 0xCF4]; s32 unkDB8; s32 unkDBC; };
extern "C" void func_009885E0(T* s) {
    s->unkBEC = 0;
    s->unkA84 = 0;
    s->unkBF0 = 0;
    s->unkA60 = 1;
    s->unkA78 = 1;
    s->unkA7C = 1;
    s->unkDB8 = 0;
    s->unkDBC = 0;
    s->unkBE8 = 0;
    s->unkCF0 = 5;
    s->unkA58 = 0.5f;
    s->unkA6C = 2.0f;
    s->unkCC = 1.0f;
}
