#include "common.h"
struct Loc {
    u8 b[6];
    Loc() { clr(b, 6); }
    static void clr(void* d, u32 n) {
        u8* p = (u8*)d;
        u32 c = n;
        if (p) {
            do { *p++ = 0; } while (--c);
        }
    }
};
struct Ent { u8 b0; u8 b1; u8 pad[2]; f32 f4; };
struct S50 { char pad[0x26C]; f32 f26C; s32 m270; s32 m274; f32 f278; Ent* m27C; u8 b280; u8 pad2[5]; s8 b286; s8 b287; void* m288; void* m28C; };
extern "C" void func_0066EB90(void* a, void* b, Loc* l);
extern "C" void func_000D6700(void* p);
static inline void send(S50* s, s32 a, s32 b) {
    if (s->b286) {
        Loc l;
        l.b[0] = (u8)a >= 1;
        l.b[1] = b;
        s->b287 = a != 0 || b != 0;
        *(s32*)&s->f26C = 0;
        func_0066EB90(s->m288, s->m28C, &l);
    }
}
extern "C" void func_00502D90(S50* s, f32 dt) {
    s32 n = s->m274;
    if (n != 0) {
        Ent* e = &s->m27C[s->m270 - n];
        if (s->b280) {
            s->b280 = 0;
            send(s, e->b0, e->b1);
        }
        s->f278 += dt;
        if (s->f278 >= e->f4) {
            *(s32*)&s->f278 = 0;
            if (--s->m274 != 0) {
                send(s, e[1].b0, e[1].b1);
            } else {
                send(s, 0, 0);
                s->m270 = 0;
                s->m274 = 0;
                *(s32*)&s->f278 = 0;
                if (s->m27C) {
                    func_000D6700(s->m27C);
                    s->m27C = 0;
                }
            }
        }
    }
    if (s->b287) {
        s->f26C += dt;
        if (s->f26C >= 15.0f) send(s, 0, 0);
    }
}
