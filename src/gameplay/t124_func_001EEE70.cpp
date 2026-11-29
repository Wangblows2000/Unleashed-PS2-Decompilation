#include "common.h"
struct B180 { s32 w[0x60]; };
struct B90 { s32 w[0x24]; };
struct BC0 { s32 w[0x30]; };
struct C4 { u8 b[4]; };
struct C20 { s8 b[20]; };
struct Pair { s32 a; s32 b; };
struct Sub { char pad0[0xC]; f32 fC; char pad10[0x20]; u16 f30; };
struct G {
    char pad0[0x28]; f32 f28;
    char pad2C[0x11A0 - 0x2C];
    Pair p11A0;
    Pair p11A8;
    s32 f11B0;
    f32 f11B4;
};
struct O {
    char pad0[0x180]; s32 f180;
    char pad184[0x1E4 - 0x184];
    s32 f1E4; s32 f1E8; s32 f1EC; s16 f1F0; s16 f1F2;
    char pad1F4[0x274 - 0x1F4];
    u16 f274; u16 f276;
    char pad278[0x2A4 - 0x278];
    f32 f2A4;
    B180 a2A8;
    B90 a428;
    BC0 a4B8;
    B90 a578;
    C4 a608; C4 a60C;
    C20 a610;
    u8 c624[0x200];
    f32 f824[0x40];
    char pad924[0xA24 - 0x924];
    B180 bA24;
    B90 bBA4;
    BC0 bC34;
    B90 bCF4;
    C4 bD84; C4 bD88;
    C20 bD8C;
    u8 cDA0[0x200];
    f32 fFA0[0x40];
    char pad10A0[0x11B8 - 0x10A0];
    char m11B8[0x200];
};
extern "C" {
void func_003A6E00(s32);
void func_0067EB10(void*, void*, s32);
s32 func_0010D340(void*);
s32 func_0010D810(void*);
s32 func_0010D690(void*);
extern char D_0087F7B0[];
extern s32 D_0087F840[];
extern Sub D_0087F838;
extern G* D_00872F48;
void func_001EEE70(O* o) {
    o->f1E4 = 0;
    o->f1E8 = 0;
    o->f1EC = 0;
    o->f1F0 = 0;
    o->f1F2 = 0;
    o->f274 = o->f276;
    if (o->f2A4 > 0.0f) {
        o->f2A4 = 0.0f;
        func_003A6E00(o->f180);
    }
    o->a2A8 = o->bA24;
    o->a428 = o->bBA4;
    o->a4B8 = o->bC34;
    o->a578 = o->bCF4;
    o->a608 = o->bD84;
    o->a60C = o->bD88;
    o->a610 = o->bD8C;
    for (int i = 0; i < 0x100; i++) o->c624[i] = o->cDA0[i];
    for (int i = 0; i < 0x40; i++) o->f824[i] = o->fFA0[i];
    func_0067EB10(o->m11B8, o->cDA0, 0x200);
    if (func_0010D340(D_0087F7B0)) {
        if (D_0087F840[0] == 1) {
            G* g = D_00872F48;
            Sub* s = &D_0087F838;
            s32 r = func_0010D810(D_0087F7B0);
            Pair* p = &g->p11A8;
            p->a = 0;
            p->b = 0;
            if (r) p->b = s->f30;
        } else {
            G* g = D_00872F48;
            Sub* s = &D_0087F838;
            s32 r1 = func_0010D810(D_0087F7B0);
            s32 r2 = func_0010D690(D_0087F7B0);
            Pair* p = &g->p11A8;
            p->a = 0;
            p->b = 0;
            Pair* q = &g->p11A0;
            q->a = 0;
            q->b = 0;
            if (r1) p->b = s->f30;
            if (r2) {
                *(f32*)&q->a = s->fC;
                *(f32*)&q->b = s->fC;
                g->f11B4 = D_00872F48->f28;
            }
            g->f11B0 = r1 | r2;
        }
    }
}
}
