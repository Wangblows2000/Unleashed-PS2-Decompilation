#include "common.h"
struct V3 { f32 x, y, z; };
struct O {
    char p0[6]; u8 b6; u8 p7; u16 h8; u16 hA; char pC[4];
    int w10; int w14; int w18; int w1C; f32 f20; f32 f24; f32 f28; f32 f2C; int w30; int w34;
};
extern "C" int func_002C5590(O* o, int a, int unused, V3* p, f32 f) {
    o->w10 = a;
    o->w14 = (a >> 16) & 0xFF;
    o->w18 = *(u8*)&o->w10;
    o->b6 = 0;
    o->w30 = 0;
    o->w1C = 0;
    o->h8 = 0x10;
    o->hA = 0x7FFF;
    o->w34 = 1;
    if (p) {
        o->f20 = p->x;
        o->f24 = p->y;
        o->f28 = p->z;
        o->f2C = f;
        o->h8 |= 0x200;
        o->h8 |= 2;
    } else {
        o->f28 = 0;
        o->f24 = 0;
        o->f20 = 0;
    }
    return a;
}
