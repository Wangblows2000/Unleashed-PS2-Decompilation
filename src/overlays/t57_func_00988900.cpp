#include "common.h"
struct W { u8 b[0x10]; };
struct P8 { s32 a; s32 b; };
struct Cmd { s32 type; s32 u4; union { s8 c; s32 i; f32 f; P8 p; } u; };
struct U { u8 p[0xA0]; f32 wA0; };
struct S {
    u8 p0[0x994]; U* p994; u8 p998[0xA60 - 0x998]; u8 uA60[0x1100 - 0xA60];
    s32 w1100; Cmd* p1104; s32 w1108;
};
extern "C" void* func_00164120(void*);
extern "C" void func_00996930(W*, void*);
extern "C" s32 func_00996600(void*, s32);
extern "C" void func_009968C0(W*, s32);
extern "C" Cmd* func_00991B70(f32, s32);
extern s32 D_0099D130[]; extern s32 D_0099D018[];
extern "C" s32 func_009892E0(S*, s8);
extern "C" s32 func_00989420(S*, s8);
extern "C" s32 func_009895A0(S*, s32);
extern "C" s32 func_009897B0(S*, void*);
extern "C" s32 func_00989A10(S*, void*);
extern "C" s32 func_00989BA0(S*, s8);
extern "C" s32 func_00989BF0(S*, P8);
extern "C" s32 func_00989C60(S*, s8);
extern "C" s32 func_00989C70(S*, s8);
extern "C" s32 func_00989C80(S*, void*);
extern "C" s32 func_00989D50(S*, void*);
extern "C" s32 func_00989DA0(S*, f32);
extern "C" s32 func_00989E30(S*, s8);
extern "C" s32 func_00989E40(S*, s8);
extern "C" s32 func_00989E50(S*, s32);
extern "C" s32 func_0098A260(S*, P8);
extern "C" s32 func_0098A290(S*, void*);
extern "C" s32 func_0098A5B0(S*, void*);
extern "C" s32 func_0098A750(S*, void*);
extern "C" s32 func_0098A810(S*, s8);
extern "C" s32 func_0098A930(S*, s8);
extern "C" void func_00988900(S* s) {
    W w;
    func_00996930(&w, func_00164120(s->uA60));
    if (!func_00996600(&w, D_0099D130[0])) {
        func_009968C0(&w, -1);
        return;
    }
    f32 f = s->p994->wA0;
    if (s->w1108) s->p1104 = func_00991B70(f, s->w1100);
    if (!func_00996600(func_00164120(s->uA60), D_0099D018[0])) s->p1104 = 0;
    if (!s->p1104) {
        func_009968C0(&w, -1);
        return;
    }
    s->w1108 = 0;
    Cmd* c = s->p1104;
    switch (c->type) {
    case -1: s->w1108 = 1; break;
    case 0: s->w1108 = func_009892E0(s, c->u.c); break;
    case 1: s->w1108 = func_00989420(s, c->u.c); break;
    case 2: s->w1108 = func_009895A0(s, c->u.i); break;
    case 3: s->w1108 = func_009897B0(s, &c->u); break;
    case 4: s->w1108 = func_00989A10(s, &c->u); break;
    case 5: s->w1108 = func_00989BA0(s, c->u.c); break;
    case 6: s->w1108 = func_00989BF0(s, c->u.p); break;
    case 7: s->w1108 = func_00989C60(s, c->u.c); break;
    case 8: s->w1108 = func_00989C70(s, c->u.c); break;
    case 9: s->w1108 = func_00989C80(s, &c->u); break;
    case 10: s->w1108 = func_00989D50(s, &c->u); break;
    case 11: s->w1108 = func_00989DA0(s, c->u.f); break;
    case 12: s->w1108 = func_00989E30(s, c->u.c); break;
    case 13: s->w1108 = func_00989E40(s, c->u.c); break;
    case 14: s->w1108 = func_00989E50(s, c->u.i); break;
    case 15: s->w1108 = func_0098A260(s, c->u.p); break;
    case 16: s->w1108 = func_0098A290(s, &c->u); break;
    case 17: s->w1108 = func_0098A5B0(s, &c->u); break;
    case 18: s->w1108 = func_0098A750(s, &c->u); break;
    case 19: s->w1108 = func_0098A810(s, c->u.c); break;
    case 20: s->w1108 = func_0098A930(s, c->u.c); break;
    }
    func_009968C0(&w, -1);
}
