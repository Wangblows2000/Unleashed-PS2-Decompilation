#include "common.h"
struct Prm { u8 pad[0x3C]; f32 a0, a1, a2; f32 b0, b1, b2; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
struct Obj { u8 pad[0x10]; f32 w; u8 pad2[0xC]; f32 v20[4]; f32 v30[4]; };
extern "C" void func_008D0DF0(u8* self) {
    Obj* o = *(Obj**)(self + 0xA70);
    if (o == 0) return;
    f32 z, zr, y, x;
    if (*(u8*)(self + 0xA17) != 0) {
        Prm* p = D_008732BC->prm;
        zr = 0.0f; x = p->b0; y = p->b1; z = p->b2;
    } else {
        Prm* p = D_008732BC->prm;
        zr = 0.0f; x = p->a0; y = p->a1; z = p->a2;
    }
    o->v20[0] = zr; o->v20[1] = x; o->v20[2] = zr; o->v20[3] = zr; o->v20[3] = o->w;
    o = *(Obj**)(self + 0xA70);
    o->v30[0] = zr; o->v30[1] = y; o->v30[2] = zr; o->v30[3] = zr; o->v30[3] = o->w;
    (*(Obj**)(self + 0xA70))->w = z;
}
