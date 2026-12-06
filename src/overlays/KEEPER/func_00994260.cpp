#include "common.h"
struct CVector_KEEPER { f32 x, y, z; CVector_KEEPER() {} virtual ~CVector_KEEPER() {} };
struct S { u8 p0[0xD50]; u8 uD50[0x10]; s32 wD60; f32 fD64; f32 fD68; u8 p1[0x1190 - 0xD6C]; u8 u1190[4]; };
extern u8 D_007C2DD0[];
extern "C" f32 func_00984AF0(S*);
extern "C" s32 func_00984B00(S*, void*, f32);
extern "C" CVector_KEEPER func_00984890(const void*, const void*);
extern "C" void func_00984210(S*, s32, s32, s32, f32);
extern "C" void func_00994260(S* s) {
    f32 d = func_00984AF0(s);
    s->wD60 = 0;
    if (func_00984B00(s, s->u1190, 150.0f) == 0) {
        func_00984890(s->uD50, D_007C2DD0);
        func_00984210(s, 8, 0, 1, 0.2f);
        return;
    }
    if (!(d <= 20.0f)) {
        func_00984210(s, 0x10, 1, 1, 0.2f);
        s->fD64 = 12.0f;
        s->fD68 = 0.1f;
    } else {
        func_00984210(s, 0x1D, 1, 1, 0.2f);
        s->fD64 = 4.0f;
        s->fD68 = 0.1f;
    }
}
