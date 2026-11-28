#include "common.h"
struct R { s32 w0; s32 w4; s32 w8; s32 wC; u8 b10; u8 p11[3]; u8 b14; u8 p15[3]; f32 f18; f32 f1C; };
struct T { u8 p[0x10]; R* p10; };
struct S { u8 p0[0x5F0]; s32 w5F0; u8 p1[4]; s32 w5F8; s32 w5FC; f32 f600; u8 p2[0x630 - 0x604]; u8 u630[0x28]; s32 w658; };
extern "C" void func_002F3760(R*, void*);
extern "C" s32 func_0099D150(S* s, T* t) {
    t->p10->w0 = s->w5FC;
    t->p10->w8 = (s32)s->f600;
    t->p10->w4 = s->w5F8;
    if (s->w5F0 != 0) {
        if (t->p10->w4 == 0) {
            t->p10->b14 = 1;
            t->p10->f18 = 25.0f;
            t->p10->f1C = 25.0f;
        } else {
            t->p10->b14 = 0;
            t->p10->f18 = 0.0f;
            t->p10->f1C = 0.0f;
        }
        func_002F3760(t->p10, s->u630);
    } else {
        t->p10->b14 = 0;
    }
    t->p10->wC = s->w658;
    t->p10->b10 = 0;
    return 1;
}
