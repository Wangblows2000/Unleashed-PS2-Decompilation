#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct P { s32 a; s32 b; u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; u8 b5:1; u8 b6:2; char pad[3]; f32 w; };
struct E { s32 a; s32 b; };
struct G { u8 on; char pad[3]; void* p; };
struct S { char pad[0x240]; E e[1]; };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_00327F90(void*, u32, s32, C_0084A2C0*, u32, u32, f32);
extern "C" P* func_006939A0();
extern "C" P* func_00693A20();
extern "C" P* func_00693AA0();
extern "C" P* func_00693B20();
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" void func_002C5000(void*, s32, s32, s32);
extern "C" G* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" u8 D_00874A00[];
extern "C" u8 D_00891080[];
static inline void play(S* s, P* p, C_0084A2C0* v) {
    if (p->b0) {
        func_00327F90(s->e, p->b3, p->a, v, p->b4, p->b5, p->w);
        if (!p->b2) return;
    } else {
        if (p->b1) {
            if (p->b2) func_00327F90(s->e, p->b3 + 4, p->b, v, p->b4, p->b5, p->w);
            else func_00327F90(s->e, p->b3 + 2, p->b, v, p->b4, p->b5, p->w);
            return;
        }
        if (!p->b2) return;
    }
    func_00327F90(s->e, p->b3 + 6, p->b, v, p->b4, p->b5, p->w);
}
static inline G* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00891080);
            D_00872C2C = 1;
        }
        D_00873264 = (G*)D_00874A00;
    }
    return D_00873264;
}
static inline E* find(S* s, s32 key) {
    for (s32 i = 0; i < 1; i++) {
        E* p = &s->e[i];
        if (key == p->a) return p;
    }
    return 0;
}
extern "C" void func_003C18C0(S* s, s32 k) {
    C_0084A2C0 v = func_001F9D00((char*)s + 0xC0);
    switch (k) {
    case 0: {
        E* e = find(s, s->e[0].a);
        if (e) {
            s32 id = e->b;
            if (id != -1) {
                G* g = inst();
                if (g && g->on && g->p) func_002C5000(g->p, id, -1, -1);
            }
            e->a = e->b = -1;
        }
        break;
    }
    case 1: { P* p = func_006939A0(); if (p) play(s, p, &v); break; }
    case 2: { P* p = func_00693A20(); if (p) play(s, p, &v); break; }
    case 3: { P* p = func_00693AA0(); if (p) play(s, p, &v); break; }
    case 4: { P* p = func_00693B20(); if (p) play(s, p, &v); break; }
    }
}
