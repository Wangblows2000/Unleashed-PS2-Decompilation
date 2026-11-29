#include "common.h"
struct V4 { f32 x, y, z, w; };
struct Src {
    u32 flags;
    char pad0[0x20C - 4];
    f32 f20C, f210, f214, f218;
    u32 u21C;
    f32 f220;
    s32 i224;
    f32 f228;
    s32 i22C, i230, i234;
    V4 a238[2];
    s32 i258;
    V4 a25C[2];
    f32 m27C[2][3];
    f32 m294[2][3];
    s32 i2AC;
    f32 m2B0[2][2];
    s32 i2C0, i2C4, i2C8, i2CC, i2D0, i2D4;
};
struct Dst {
    char pad0[0x250];
    s32 i250;
    f32 f254, f258, f25C, f260, f264, f268;
    s32 i26C, i270, i274, i278, i27C, i280;
    u32 u284;
    char pad1[0x290 - 0x288];
    V4 a290[2];
    s32 i2B0;
    char pad2[0x2C0 - 0x2B4];
    V4 a2C0[2];
    s32 m2E0[2][3];
    s32 m2F8[2][3];
    s32 i310;
    f32 m314[2][2];
    s32 i324, i328, i32C, i330, i334, i338;
};
static inline void cvt23(s32 (*o)[3], f32 (*in)[3]) {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++)
            o[i][j] = (s32)in[i][j];
}
static inline void cp22(f32 (*o)[2], f32 (*in)[2]) {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            o[i][j] = in[i][j];
}
extern "C" void func_00106090(void* self, Dst* d, Src* s) {
    int i;
    d->i250 = 1;
    d->f254 = s->f20C;
    d->f258 = s->f214;
    d->f25C = s->f210;
    d->f260 = s->f218;
    d->f264 = (f32)s->u21C;
    d->f268 = s->f220;
    d->i26C = s->i224;
    d->i270 = (s32)s->f228;
    d->i274 = s->i22C;
    d->i278 = s->i230;
    d->i27C = s->i234;
    d->i280 = (s->flags >> 21) & 3;
    d->u284 = 0;
    if (s->flags & 0x40000000) d->u284 |= 0x10;
    if (s->flags & 0x04000000) d->u284 |= 1;
    if (s->flags & 0x02000000) d->u284 |= 2;
    if (s->flags & 0x01000000) d->u284 |= 4;
    if (s->flags & 0x00800000) d->u284 |= 8;
    for (i = 0; i < 2; i++) {
        d->a290[i].x = s->a238[i].x;
        d->a290[i].y = s->a238[i].y;
        d->a290[i].z = s->a238[i].z;
        d->a290[i].w = s->a238[i].w;
    }
    d->i2B0 = s->i258;
    for (i = 0; i < 2; i++) {
        d->a2C0[i].x = s->a25C[i].x;
        d->a2C0[i].y = s->a25C[i].y;
        d->a2C0[i].z = s->a25C[i].z;
        d->a2C0[i].w = s->a25C[i].w;
    }
    cvt23(d->m2E0, s->m27C);
    cvt23(d->m2F8, s->m294);
    d->i310 = s->i2AC;
    cp22(d->m314, s->m2B0);
    d->i324 = s->i2C0;
    d->i328 = s->i2C4;
    d->i32C = s->i2C8;
    d->i330 = s->i2CC;
    d->i334 = s->i2D0;
    d->i338 = s->i2D4;
}
