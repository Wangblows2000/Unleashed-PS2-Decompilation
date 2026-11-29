#include "common.h"
struct Ev { f32 t; s32 type; s32 a; s32 b; };
struct M { char pad[0x110]; f32 f110; };
struct O {
    char pad0[0x594]; M* m594;
    char pad1[0xA10 - 0x598]; u8 bA10;
    char pad2[0xA14 - 0xA11]; u8 bA14;
    char pad3[0xA74 - 0xA15]; Ev* eA74;
    char pad4[0xC02 - 0xA78]; s16 hC02; u16 hC04; u16 hC06;
    char sC08[0xD88 - 0xC08];
    s32 iD88;
};
extern "C" s32 func_008D2A10(O* o);
extern "C" void func_008D1D70(O* o, s32 id, s32 f);
extern "C" s32 func_0039CC40(M* m);
extern "C" void func_0029BE40(f32 t, void* p, s32 id);
extern "C" void func_008D1940(O* o, s32 a, s32 b);
extern "C" void func_008D19B0(O* o, s32 a, s32 b);
extern "C" void func_008D19F0(O* o, s32 a, s32 b);
extern "C" void func_008D1A00(O* o, s32 a, s32 b);
extern "C" void func_008D1790(O* o) {
    if (func_008D2A10(o)) {
        s32 b1 = (o->hC04 & 1) != 0;
        if (!b1 && o->hC02 >= 0) {
            s32 b2 = (o->hC04 & 0x10) != 0;
            if (b2) {
                if (o->bA10 == 1) func_008D1D70(o, o->hC02, 0);
            } else {
                func_008D1D70(o, o->hC02, 0);
            }
        }
    }
    M* m = o->m594;
    if (m) func_0029BE40(m->f110, o->sC08, func_0039CC40(m));
    Ev* e = o->eA74;
    if (e != 0) {
        f32 lim = o->m594->f110;
        lim /= 30.0f;
        do {
            if (!(e->t <= lim)) return;
            switch (e->type) {
            case 0: func_008D1940(o, e->a, e->b); break;
            case 8: func_008D19B0(o, e->a, e->b); break;
            case 3: func_008D19F0(o, e->a, e->b); break;
            case 1: o->bA14 = 1; break;
            case 4: func_008D1A00(o, e->a, e->b); break;
            }
            e = o->eA74 + 1;
            o->eA74 = e;
            bool c = !(e->t < 0.0f);
            if (!c) break;
        } while (1);
        o->eA74 = 0;
    } else {
        o->iD88 = 0;
    }
}
