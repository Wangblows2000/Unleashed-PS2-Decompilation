#include "common.h"
struct F2 { f32 x, y, z, w; F2(const F2& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct F3 { f32 x, y, z, w; };
struct F4 { f32 x, y, z, w; };
struct P {
    char p0[0x40]; f32 x40, x44, x48; char p4C[4]; f32 x50, x54, x58; char p5C[0x70 - 0x5C];
    f32 x70, x74, x78, x7C; f32 x80, x84, x88, x8C; f32 x90, x94, x98; char p9C[4];
    f32 xA0, xA4, xA8; char pAC[0xC0 - 0xAC];
};
struct S {
    char p0[8]; s32 x8; char pC[0x20 - 0xC]; char o20[0x60 - 0x20]; u32 x60; f32* x64;
    char p68[0x84 - 0x68]; s32 x84; s32 x88; char p8C[4]; f32 x90, x94, x98, x9C;
    char pA0[0xC0 - 0xA0]; f32 xC0, xC4, xC8; char pCC[0x128 - 0xCC]; s32 n; P* arr;
};
extern "C" char D_0087F750[];
extern "C" void func_000FF060();
extern "C" F2 func_000FEC80();
extern "C" void func_000FEE90(P*);
extern "C" void func_000FEDA0(char*);
extern "C" void func_000FEE50(char*);
extern "C" void func_000FEFF0();
extern "C" void func_000FEED0(f32, f32, f32);
extern "C" void func_00101590(void*, F4*, s32, s32, s32*);
extern "C" void func_00101120(void*, s32, s32, F4*, F3*, s32, s32);
extern "C" void func_000FF050();
extern "C" void func_00101610(void* o, S* s, s32 a, s32 b) {
    for (int i = 0; i < s->n; i++) {
        s32 out;
        func_000FF060();
        F2 t = func_000FEC80();
        func_000FEE90(&s->arr[i]);
        func_000FEDA0(s->o20);
        func_000FEE50(D_0087F750);
        func_000FEFF0();
        func_000FEED0(t.x, t.y, 1.0f);
        f32 x, y;
        if (s->x60 & 1) x = s->arr[i].x50 + s->x64[0] * s->arr[i].x40;
        else x = s->arr[i].x54 + s->x64[1] * s->arr[i].x44;
        if (s->x60 & 2) y = s->arr[i].x50 + s->x64[0] * s->arr[i].x40;
        else y = s->arr[i].x58 + s->x64[2] * s->arr[i].x48;
        func_000FEED0(x, y, 1.0f);
        F4 c;
        c.x = s->arr[i].x80 + s->x90 * s->arr[i].x70;
        c.y = s->arr[i].x84 + s->x94 * s->arr[i].x74;
        c.z = s->arr[i].x88 + s->x98 * s->arr[i].x78;
        c.w = s->arr[i].x8C + s->x9C * s->arr[i].x7C;
        func_00101590(o, &c, s->x84, s->x88, &out);
        F3 d;
        d.x = s->arr[i].xA0 + s->xC0 * s->arr[i].x90;
        d.y = s->arr[i].xA4 + s->xC4 * s->arr[i].x94;
        d.z = s->arr[i].xA8 + s->xC8 * s->arr[i].x98;
        func_00101120(o, a, b, &c, &d, s->x8, out);
        func_000FF050();
    }
}
