#include "common.h"
struct P { u8 u0[0x1098]; f32 u1098; };
struct O { P* u0; s32 w4; s32 w8; u8 pad[0x2C - 0xC]; f32 u2C; f32 u30; f32 u34; f32 u38; f32 u3C; u8 u40; u8 p1[3]; f32 u44; u8 p2[0x54 - 0x48]; s32 u54; s32 u58; s32 u5C; s32 u60; s32 u64; u8 u68; u8 u69; u8 u6A; };
extern "C" void* func_0067ECC8(void*, s32, s32);
extern "C" void func_0098A8C0(O* s, s32 a, s32 b, s32 c, P* p) {
    s->u0 = p;
    func_0067ECC8((u8*)s + 4, 0, 0x44);
    s->u44 = p->u1098;
    s->w4 = a;
    s->w8 = b;
    s->u40 = 0;
    s->u2C = 1.0f;
    s->u30 = 1.0f;
    s->u34 = 1.0f;
    s->u38 = 0.0f;
    s->u3C = 2.0f;
    func_0067ECC8((u8*)s + 0x48, 0, 8);
    s->u54 = 0;
    s->u58 = 0;
    s->u64 = c;
    s->u68 = 0;
    s->u69 = 0;
    s->u6A = 0;
    s->u60 = 0;
}
