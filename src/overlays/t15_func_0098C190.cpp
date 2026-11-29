#include "common.h"
struct T { u8 p0[4]; u16 h4; };
struct S {
    u8 p0[0xA60]; s32 wA60; u8 pA64[0x14]; s32 wA78; s32 wA7C; u8 pA80[0xBE8 - 0xA80];
    s32 wBE8; s32 wBEC; s32 wBF0; u8 pBF4[0xCF0 - 0xBF4]; s32 wCF0; u8 pCF4[0x10]; T* pD04;
    u8 pD08[0xDB8 - 0xD08]; s32 wDB8; s32 wDBC; f32 fDC0; u8 pDC4[0x106C - 0xDC4];
    s32 w106C; s32 w1070; u8 p1074[0x10A0 - 0x1074]; s32 w10A0[6]; s32 w10B8; u8 p10BC[4]; s32 w10C0;
};
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A6440[];
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AFC50(void*, s32);
extern "C" s32 func_0098D780(S*, s32, s32, s32);
extern "C" f32 func_0098D430(S*);
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A6440);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
extern "C" void func_0098C190(S* s) {
    s->wBEC = 0;
    s->wBF0 = 0;
    s->wA60 = 0;
    s->wA78 = 0;
    s->wA7C = 0;
    s->wDB8 = 0;
    s->wDBC = 0;
    s->wBE8 = 0;
    s->wCF0 = 5;
    if (s->pD04) {
        s->pD04->h4 |= 1;
        s->pD04 = 0;
    }
    func_002AFC50(inst(), s->w106C);
    func_002AFC50(inst(), s->w1070);
    func_0098D780(s, 0x41FAE, 1, s->w10B8);
    s->w10B8 = -1;
    func_0098D780(s, 0xC1FAE, 1, s->w10C0);
    s->w10C0 = -1;
    for (u32 i = 0; i < 6; i++) {
        func_002AFC50(inst(), s->w10A0[i]);
    }
    if (func_0098D430(s) - s->fDC0 < 600.0f) {
        s->fDC0 = s->fDC0 - 600.0f;
    }
}
