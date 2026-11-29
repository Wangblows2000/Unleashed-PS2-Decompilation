#include "common.h"
struct B180 { s32 w[0x60]; };
struct B90 { s32 w[0x24]; };
struct BC0 { s32 w[0x30]; };
struct C4 { u8 r, g, b, a; };
struct Hdr { C4 c0; C4 c1; };
struct Nm { char c[20]; };
struct Save { B180 a; B90 b; BC0 c; B90 d; };
struct Save2 { Hdr h; Nm n; };
struct Obj {
    char pad0[0x34];
    s32 enabled;
    s32 mode;
    u8 isMode1() { return mode == 1; }
    char pad3c[0x2A8 - 0x3C];
    B180 a;
    B90 b;
    BC0 c;
    B90 d;
    Hdr h;
    Nm n;
};
struct Entry { u32 need; s32 kind; s32 id; };
struct PairList {
    char pad[0x1F4];
    struct { u16 a, b; } p[0x20];
    u16 n;
    s32 has(s32 a, s32 b) {
        for (s32 j = 0; j < n; j++) {
            if (p[j].a == a && p[j].b == b) return 1;
        }
        return 0;
    }
    void add(s32 a, s32 b) {
        if (n < 0x20 && !has(a, b)) {
            p[n].a = a;
            p[n].b = b;
            n++;
        }
    }
};
extern "C" PairList* D_00872F48;
extern "C" char D_0087F7B0[];
extern "C" s32 func_0010D340(void* p);
extern "C" void* func_00420340();
extern "C" Save* func_00420540(void* p);
extern "C" Save2* func_00420550(void* p);
extern "C" s32 func_0041FB80(void* p);
extern "C" s32 func_0010CEE0(s32 id);
extern "C" void* func_00364F90();
extern "C" s32 func_0036CAC0(void* p, u16 id);
extern "C" void func_00369F60(void* p, u16 id);
extern "C" void func_001EE3F0(Obj* o) {
    if (!o->enabled) return;
    if (func_0010D340(D_0087F7B0)) {
        u8 m = o->isMode1();
        if (!m) return;
    }
    Save* s = func_00420540(func_00420340());
    s->a = o->a;
    s->b = o->b;
    s->c = o->c;
    s->d = o->d;
    Save2* s2 = func_00420550(func_00420340());
    s2->h = o->h;
    s2->n = o->n;
    void* x = func_00420540(func_00420340());
    Entry tab[5] = { {0x1E, 4, 0x17}, {0x3C, 4, 0x18}, {0x64, 4, 0x19}, {0x96, 4, 0x1A}, {0xD7, 4, 0x1B} };
    u16 v = func_0041FB80(x);
    for (u32 i = 0; i < 5; i++) {
        Entry* e = &tab[i];
        if (v < e->need) continue;
        if (e->kind != 4) continue;
        s32 id = func_0010CEE0(e->id);
        if (func_0036CAC0(func_00364F90(), id)) continue;
        func_00369F60(func_00364F90(), id);
        D_00872F48->add(e->kind, e->id);
    }
}
