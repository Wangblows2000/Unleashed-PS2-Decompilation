#include "common.h"
struct P { u8 p0[0x34]; f32 f34; u8 p38[0x40 - 0x38]; f32 f40; f32 f44; f32 f48; };
extern "C" P* func_002EFB60();
struct T {
    u8 p0[0xA08]; s32 unkA08;
    u8 pA0C[0xA50 - 0xA0C]; s32 unkA50;
    u8 pA54[0xC80 - 0xA54]; s32 unkC80;
    u8 pC84[0xCF8 - 0xC84]; u32 unkCF8;
    u8 pCFC[0xD08 - 0xCFC]; s32 unkD08;
};
static inline u32 need(T* s) {
    u32 n = 0;
    if (s->unkD08 == 2) {
        n = 1;
    } else {
        switch (s->unkA50) {
        case 0: n = 2; break;
        case 1: n = 3; break;
        case 2: n = 5; break;
        }
    }
    return n;
}
extern "C" f32 func_0098CE20(T* s) {
    f32 r = 0.0f;
    if (s->unkCF8 >= need(s)) {
        switch (s->unkA50) {
        case 0: r = 60.0f * func_002EFB60()->f34; break;
        case 1: r = 60.0f * func_002EFB60()->f34; break;
        case 2: r = 60.0f * func_002EFB60()->f34; break;
        }
    } else {
        switch (s->unkA50) {
        case 0: r = 60.0f * func_002EFB60()->f40; break;
        case 1: r = 60.0f * func_002EFB60()->f44; break;
        case 2: r = 60.0f * func_002EFB60()->f48; break;
        }
    }
    if (s->unkA08 != 1 || s->unkC80 == 1) {
        r = r * 5.0f;
    }
    return r;
}
