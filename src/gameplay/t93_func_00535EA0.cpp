#include "common.h"
struct Sub {
    char p0[8];
    union {
        struct { u64 lo : 37; u64 f : 14; u64 hi : 13; } b;
        struct { u16 tbp : 14; u16 r : 2; } s;
    } u;
};
struct Obj {
    char p0[8];
    u16 w8;
    char p1[6];
    Sub s;
};
extern "C" void func_00535EA0(Obj* o, u32 tbp, u32 cbp) {
    Sub* q = &o->s;
    int n;
    switch (o->w8 & 0xFF00) {
    case 0x6600: case 0x6700: n = 1; break;
    case 0x6800: case 0x6900: n = 1; break;
    case 0x6A00: case 0x6B00: n = 2; break;
    case 0x6C00: case 0x6D00: n = 4; break;
    default: n = 0; break;
    }
    if (n != 0) {
        q->u.b.f = tbp >> 8;
        q->u.s.tbp = (tbp >> 8) + n;
    } else {
        q->u.s.tbp = tbp >> 8;
        if (cbp) q->u.b.f = cbp >> 8;
    }
}
