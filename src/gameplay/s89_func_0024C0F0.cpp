#include "common.h"
struct H { s16 h0, h1; u16 h2, h3; };
struct T0 { s16 v; char p[6]; };
struct T1 { s16 v; char p[6]; };
struct T2 { u16 v; char p[6]; };
struct T3 { u16 v; char p[6]; };
struct S {
    char pad0[0x430]; H* p430; H e;
};
#define F(T, o) (*(T*)((char*)s + (o)))
extern "C" {
extern T0 D_0075D590[];
extern T1 D_0075D592[];
extern T2 D_0075D594[];
extern T3 D_0075D596[];
void func_0025FAE0(void*, int, int, int, int);
void* func_002F3630(void*, int);
void func_0024C230(void*, void*);
int func_0024C0F0(S* s, int id, int a2, int a3, int force) {
    if (id < 0xA9) {
        if (s->p430 && s->p430->h0 == id && !force) return 0;
        s->p430 = &s->e;
        s->e.h0 = D_0075D590[id].v;
        s->e.h1 = D_0075D592[id].v;
        s->e.h2 = D_0075D594[id].v;
        s->e.h3 = D_0075D596[id].v;
        func_0025FAE0((char*)s + 0x860, id, a2, a3, (s->p430->h2 & 1) != 0);
        F(int, 0x264C) = 0x10000;
    } else {
        s->p430 = 0;
    }
    F(int, 0x3B0) = 3;
    F(int, 0x3B4) = -1;
    F(u8, 0x383) = 0;
    F(u8, 0x384) = 0;
    F(int, 0x408) = 0;
    F(s8, 0x39B) = -1;
    F(int, 0x2658) = 0;
    F(int, 0x42C) = 0;
    if (F(void*, 0x564)) {
        func_0024C230(s, func_002F3630(F(void*, 0x564), id));
    } else {
        F(int, 0x428) = 0;
    }
    F(u8, 0xAA1) = 0;
    return 1;
}
}
