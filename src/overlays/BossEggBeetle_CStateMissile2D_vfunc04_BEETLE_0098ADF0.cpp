#include "common.h"
struct E { u8 p0[4]; u16 u4; u8 p1[0x820 - 6]; s32 u820; };
struct O {
    u8 p0[0x994]; s32 u994; u8 p1[0xA4C - 0x998]; E* uA4C[14];
    u8 p2[0xD64 - 0xA84]; s32 uD64; u8 p3[0xD78 - 0xD68]; f32 uD78; s32 uD7C; f32 uD80;
    u8 p4[0xDA8 - 0xD84]; s32 uDA8;
};
struct T { u8 p0[0x5C]; O* u5C; s32 u60; s32 u64; void* u68; };
struct E12 { s32 a, b, c; };
extern "C" E12 D_00997530[][2];
extern "C" O* func_00164070();
extern "C" s32 func_00680488();
extern "C" void BossEggBeetle_CStateMissile2D_vfunc04_BEETLE(T* s) {
    s->u5C = func_00164070();
    s->u64 = s->u5C->u994;
    O* o = s->u5C;
    for (s32 i = 0; i < 14; i++) {
        E* e = o->uA4C[i];
        if (e && e->u820) {
            e->u4 |= 1;
            o->uA4C[i] = 0;
        }
    }
    s->u60 = 3;
    s->u5C->uD64 = 0;
    s->u5C->uD7C = 0;
    s->u5C->uD80 = -0.02f;
    s->u5C->uD78 = -20.0f;
    s32* p = &s->u5C->uDA8;
    if (*p < 1) *p = 1;
    else if (*p > 2) *p = 2;
    s32 tbl[2][3] = { { 7, 3, 0 }, { 2, 4, 4 } };
    s32 r = func_00680488() % 10;
    s32 n = s->u5C->uDA8;
    s32 k;
    if (r < tbl[n - 1][0]) k = 0;
    else if (r < tbl[n - 1][0] + tbl[n - 1][1]) k = 1;
    else if (r < tbl[n - 1][0] + tbl[n - 1][1] + tbl[n - 1][2]) k = 2;
    else k = 0;
    s32 j = func_00680488() % 2; s->u68 = &D_00997530[k][j];
}
