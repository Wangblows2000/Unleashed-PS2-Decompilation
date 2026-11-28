// Family template: if (i < 8) { e = &D_@A0@[i] (stride 0x84); e->f3C = x; e->f40 = y; e->f44 = z; }
// SYMBOL: func_@SELF@
#include "common.h"
struct W20Ent_@SELF@ { u8 pad[0x3C]; f32 x, y, z; u8 pad2[0x84 - 0x48]; };
extern "C" W20Ent_@SELF@ D_@A0@[8];
extern "C" void func_@SELF@(int i, f32 x, f32 y, f32 z) {
    if (i < 8) { W20Ent_@SELF@* e = &D_@A0@[i]; e->x = x; e->y = y; e->z = z; }
}
