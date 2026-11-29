#include "common.h"
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; SP(const SP&); };
struct CO_00992360_00994490 {
    char pad[0xC];
    CO_00992360_00994490(const char* s);
    ~CO_00992360_00994490();
};
struct O_0098B470 {
    char p0[0xAD8];
    char uAD8[0x10A8 - 0xAD8];
    s32 tbl[1][16];
    char p1[0x5A00 - 0x10E8];
    s32 u5A00;
    char p2[0x5A14 - 0x5A04];
    s32 u5A14;
    char p3[0x5A1C - 0x5A18];
    s32 u5A1C;
    s32 u5A20;
    s32 u5A24;
};
struct T { char p0[0x5C]; O_0098B470* o; f32 f60; };
extern "C" char D_0099D940[];
extern "C" char D_0099D960[];
extern "C" char D_0099D970[];
extern "C" char D_0099D978[];
extern "C" SP func_001620C0(void*, const CO_00992360_00994490&, f32);
extern "C" void func_0098B470(T* t) {
    O_0098B470* o = t->o;
    s32 r = *(volatile s32*)&o->u5A24;
    s32 rp = (r << 6) + (s32)o + 0x10A8;
    s32 c = *(volatile s32*)&o->u5A20 << 2;
    s32 cmd = *(s32*)(rp + c);
    switch (cmd) {
    case 99: {
        CO_00992360_00994490 c(D_0099D940);
        SP r = func_001620C0(t->o->uAD8, c, 0.0f);
        break;
    }
    case 1: {
        o->u5A1C = 0;
        CO_00992360_00994490 c(D_0099D960);
        SP r = func_001620C0(t->o->uAD8, c, 0.0f);
        break;
    }
    case 2: {
        o->u5A1C = 1;
        CO_00992360_00994490 c(D_0099D960);
        SP r = func_001620C0(t->o->uAD8, c, 0.0f);
        break;
    }
    case 3: {
        o->u5A1C = 2;
        CO_00992360_00994490 c(D_0099D960);
        SP r = func_001620C0(t->o->uAD8, c, 0.0f);
        break;
    }
    case 4: {
        o->u5A1C = 3;
        CO_00992360_00994490 c(D_0099D970);
        SP r = func_001620C0(t->o->uAD8, c, 0.0f);
        break;
    }
    case 5: {
        o->u5A1C = 4;
        CO_00992360_00994490 c(D_0099D978);
        SP r = func_001620C0(t->o->uAD8, c, 0.0f);
        break;
    }
    default:
        t->f60 = (f32)(cmd - 100) / 10.0f;
        t->o->u5A14 = 0;
        t->o->u5A00 = 1;
        break;
    }
    O_0098B470* p = t->o;
    p->u5A20++;
    if (p->tbl[p->u5A24][p->u5A20] == 0) p->u5A20 = 0;
}
