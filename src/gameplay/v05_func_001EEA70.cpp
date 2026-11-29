#include "common.h"
struct A1 { s32 w[0x60]; };
struct A2 { s32 w[0x24]; };
struct A3 { s32 w[0x30]; };
struct A4 { s32 w[0x24]; };
struct SA { A1 a; A2 b; A3 c; A4 d; };
union A { SA s; s32 w[0xD8]; };

struct B14 { u8 c[0x14]; };
struct SB { u8 a[4]; u8 b[4]; u8 c[0x14]; };
union B { SB s; u8 w[0x1C]; };
struct C { u8 c[0x200]; };
struct D { s32 w[0x80]; };
struct P2 { s32 a, b; };
struct Self {
    char pad0[0x1A0]; char m[0x40];
    s32 x1E0, x1E4, x1E8, x1EC; s16 x1F0, x1F2;
    char pad1[0x274 - 0x1F4]; s16 x274, x276; char z278[0x30];
    A a; B b; C c; D d;
    A a2; B b2; C c2; D d2;
    char pad2[0x11B8 - 0x11A0]; char e[0x200];
};
struct X { f32 a, b; void clr() { a = 0; b = 0; } };
struct Y { s32 a, b; void clr() { a = 0; b = 0; } };
struct G { char pad[0x28]; f32 f28; char pad2[0x11A0 - 0x2C]; X x; Y y; s32 x11B0; f32 f11B4; };
struct H { char pad[0xC]; f32 fC; char pad2[0x30 - 0x10]; u16 h30; };
extern "C" void func_001FA490(void* d, void* s);
extern "C" char D_007C2DE0[];
extern "C" void func_0067ECC8(void* p, int v, int n);
extern "C" void* func_00420340();
extern "C" SA* func_00420540(void* p);
extern "C" SB* func_00420550(void* p);
extern "C" char D_0087F7B0[];
extern "C" H D_0087F838;
extern "C" G* D_00872F48;
extern "C" int func_0010D340(void* p);
extern "C" int func_0010D810(void* p);
extern "C" int func_0010D690(void* p);
extern "C" void func_001EEA70(Self* s) {
    func_001FA490(s->m, D_007C2DE0);
    s->x1E0 = 0; s->x1E4 = 0; s->x1E8 = 0; s->x1EC = 0;
    s->x1F0 = 0; s->x1F2 = 0;
    s->x274 = 0; s->x276 = 0;
    func_0067ECC8(s->z278, 0, 0x30);
    func_0067ECC8(&s->a, 0, 0x77C);
    SA* pa = func_00420540(func_00420340());
    s->a.s = *pa;
    SB* pb = func_00420550(func_00420340());
    s->b.s = *pb;
    s->a2 = s->a; s->b2 = s->b; s->c2 = s->c; s->d2 = s->d;
    func_0067ECC8(s->e, 0, 0x200);
    if (func_0010D340(D_0087F7B0)) {
        G* g = D_00872F48;
        H* h = &D_0087F838;
        int r0 = func_0010D810(D_0087F7B0);
        int r1 = func_0010D690(D_0087F7B0);
        Y* y = &g->y;
        X* x = &g->x;
        y->clr();
        x->clr();
        if (r0) y->b = h->h30;
        if (r1) { x->a = h->fC; x->b = h->fC; g->f11B4 = D_00872F48->f28; }
        g->x11B0 = r0 | r1;
    }
}
