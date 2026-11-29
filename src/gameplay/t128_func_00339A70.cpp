#include "common.h"
struct G { int a; int b; char pad[0x88 - 8]; u16 c; };
struct W11 { int w[11]; };
struct R { u8 a; W11 b; };
struct Obj { char pad[0x4C]; u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 bad : 1; u8 f4 : 4; char pad2[0x60 - 0x4D]; int idx; int lvl; char pad3[0x88 - 0x68]; u8 ra; W11 rb; };
extern "C" G D_0087F7B0;
extern u8 D_00871AC0;
extern u8 D_00871AC4;
extern int D_00872F48;
extern "C" u16 func_0010CF30(u16);
extern "C" u16 func_0010CF00(u16);
extern "C" int func_00364F90();
extern "C" u16 func_0036A160(int, u16);
extern "C" u16 func_0036A100(int, int);
extern "C" int func_0010D330(G*);
extern "C" int func_0010D340(G*);
extern "C" void func_0010D300(G*);
extern "C" void func_0010D350(G*);
extern "C" void func_001ED7D0(int, int, int);
extern "C" int func_00420340();
extern "C" R func_00420460(int, u8, u8);
static inline void look(Obj* o) {
    int tab[8] = { 0, 7, 1, 2, 3, 4, 5, 6 };
    for (u32 i = 0; i < 8; i++) {
        if (D_0087F7B0.b == tab[i]) {
            if (D_0087F7B0.a == 10) o->idx = 1;
            else o->idx = i;
            break;
        }
    }
}
extern "C" void func_00339A70(Obj* o) {
    o->idx = -1;
    look(o);
    o->lvl = -1;
    u32 v = D_0087F7B0.c;
    if (D_00871AC0) {
        if (D_00871AC4) v = func_0010CF30(v);
        else v = func_0010CF00(v);
    }
    o->lvl = func_0036A160(func_00364F90(), v);
    if (o->idx < 0) {
        o->bad = 1;
        return;
    }
    if (o->idx >= 8) {
        o->idx = 7;
        o->bad = 1;
    }
    u32 n = func_0036A100(func_00364F90(), o->idx);
    if (o->lvl < 0) {
        o->bad = 1;
        return;
    }
    if (o->lvl >= 30) {
        o->lvl = 29;
        o->bad = 1;
    }
    if (D_0087F7B0.a == 0x58 || D_0087F7B0.a == 0x2E) {
        if ((u32)o->lvl >= n) o->lvl = n - 1;
    }
    if (func_0010D330(&D_0087F7B0)) o->bad = 1;
    u32 t = o->lvl;
    if (!func_0010D340(&D_0087F7B0)) func_0010D300(&D_0087F7B0);
    func_0010D350(&D_0087F7B0);
    if (t >= n) {
        o->bad = 1;
        func_001ED7D0(D_00872F48, 0, 0);
    }
    const R& r = func_00420460(func_00420340(), o->idx, o->lvl);
    o->ra = r.a;
    o->rb = r.b;
}
